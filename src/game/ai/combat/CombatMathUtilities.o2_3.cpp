// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x14099c190
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_AABB_6

// @f4 0x14099c1a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Box_6

// @f4 0x14099c1b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Capsule_6

// @f4 0x14099c1c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Cone_6

// @f4 0x14099c1d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_HalfSpace_6

// @f4 0x14099c1e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_SweptShape_Point_6();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_6(void)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_6

// @f4 0x14099c1f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Point_Sphere_6

// @f4 0x14099c200
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c200_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c200_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c200_Vec3 pos;
};

struct _14099c200_InnerB {
    uint32_t u00;
    uint8_t pad04[0x10];
    _14099c200_Vec3 pos;
};

struct _14099c200_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c200_InnerA inner;
};

struct _14099c200_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c200_InnerB inner;
};

struct _14099c200_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c200_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere_2(_14099c200_Query* q, const _14099c200_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_2(const _14099c200_ShapeA* a, const _14099c200_ShapeB* b);

inline bool IsPairFlagSet_14099c200(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c200(const _14099c200_ShapeA* a, const _14099c200_ShapeB* b) {
    if (IsPairFlagSet_14099c200(a->flags) && IsPairFlagSet_14099c200(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c200_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c200_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_4

// @f4 0x14099c2c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c2c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c2c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c2c0_Vec3 pos;
};

struct _14099c2c0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _14099c2c0_Vec3 pos;
};

struct _14099c2c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c2c0_InnerA inner;
};

struct _14099c2c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c2c0_InnerB inner;
};

struct _14099c2c0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c2c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_5(_14099c2c0_Query* q, const _14099c2c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB(const _14099c2c0_ShapeA* a, const _14099c2c0_ShapeB* b);

inline bool IsPairFlagSet_14099c2c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c2c0(const _14099c2c0_ShapeA* a, const _14099c2c0_ShapeB* b) {
    if (IsPairFlagSet_14099c2c0(a->flags) && IsPairFlagSet_14099c2c0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c2c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c2c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_5(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_4

// @f4 0x14099c380
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c380_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c380_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c380_Vec3 pos;
};

struct _14099c380_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _14099c380_Vec3 pos;
};

struct _14099c380_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c380_InnerA inner;
};

struct _14099c380_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099c380_InnerB inner;
};

struct _14099c380_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c380_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_5(_14099c380_Query* q, const _14099c380_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box(const _14099c380_ShapeA* a, const _14099c380_ShapeB* b);

inline bool IsPairFlagSet_14099c380(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c380(const _14099c380_ShapeA* a, const _14099c380_ShapeB* b) {
    if (IsPairFlagSet_14099c380(a->flags) && IsPairFlagSet_14099c380(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c380_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c380_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_4

// @f4 0x14099c440
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c440_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c440_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c440_Vec3 pos;
};

struct _14099c440_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099c440_Vec3 pos;
};

struct _14099c440_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c440_InnerA inner;
};

struct _14099c440_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c440_InnerB inner;
};

struct _14099c440_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c440_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_5(_14099c440_Query* q, const _14099c440_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule(const _14099c440_ShapeA* a, const _14099c440_ShapeB* b);

inline bool IsPairFlagSet_14099c440(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c440(const _14099c440_ShapeA* a, const _14099c440_ShapeB* b) {
    if (IsPairFlagSet_14099c440(a->flags) && IsPairFlagSet_14099c440(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c440_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c440_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_5(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_4

// @f4 0x14099c500
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c500_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c500_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c500_Vec3 pos;
};

struct _14099c500_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099c500_Vec3 pos;
};

struct _14099c500_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c500_InnerA inner;
};

struct _14099c500_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c500_InnerB inner;
};

struct _14099c500_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c500_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_5(_14099c500_Query* q, const _14099c500_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone(const _14099c500_ShapeA* a, const _14099c500_ShapeB* b);

inline bool IsPairFlagSet_14099c500(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c500(const _14099c500_ShapeA* a, const _14099c500_ShapeB* b) {
    if (IsPairFlagSet_14099c500(a->flags) && IsPairFlagSet_14099c500(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c500_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c500_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_5(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_4

// @f4 0x14099c5c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c5c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c5c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c5c0_Vec3 pos;
};

struct _14099c5c0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099c5c0_Vec3 pos;
};

struct _14099c5c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c5c0_InnerA inner;
};

struct _14099c5c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c5c0_InnerB inner;
};

struct _14099c5c0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c5c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_5(_14099c5c0_Query* q, const _14099c5c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace(const _14099c5c0_ShapeA* a, const _14099c5c0_ShapeB* b);

inline bool IsPairFlagSet_14099c5c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c5c0(const _14099c5c0_ShapeA* a, const _14099c5c0_ShapeB* b) {
    if (IsPairFlagSet_14099c5c0(a->flags) && IsPairFlagSet_14099c5c0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c5c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c5c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_5(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_4

// @f4 0x14099c680
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c680_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c680_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c680_Vec3 pos;
};

struct _14099c680_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099c680_Vec3 pos;
};

struct _14099c680_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c680_InnerA inner;
};

struct _14099c680_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c680_InnerB inner;
};

struct _14099c680_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c680_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_5(_14099c680_Query* q, const _14099c680_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point(const _14099c680_ShapeA* a, const _14099c680_ShapeB* b);

inline bool IsPairFlagSet_14099c680(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c680(const _14099c680_ShapeA* a, const _14099c680_ShapeB* b) {
    if (IsPairFlagSet_14099c680(a->flags) && IsPairFlagSet_14099c680(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c680_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c680_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_5(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_4

// @f4 0x14099c740
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099c740_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c740_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c740_Vec3 pos;
};

struct _14099c740_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099c740_Vec3 pos;
};

struct _14099c740_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c740_InnerA inner;
};

struct _14099c740_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c740_InnerB inner;
};

struct _14099c740_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c740_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_4(_14099c740_Query* q, const _14099c740_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_3(const _14099c740_ShapeA* a, const _14099c740_ShapeB* b);

inline bool IsPairFlagSet_14099c740(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c740(const _14099c740_ShapeA* a, const _14099c740_ShapeB* b) {
    if (IsPairFlagSet_14099c740(a->flags) && IsPairFlagSet_14099c740(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c740_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c740_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_4(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_3(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_5

// @f4 0x14099c800
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_5 {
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
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {

class Shape {
public:
    unsigned short type;
    unsigned char category;
    signed char flags;
    Shape() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
    bool HasFlag(unsigned index) const { return ((unsigned(flags) >> index) & 1) != 0; }
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere : public Shape {
public:
  NiPoint3 center;
  float radius;
};
class Capsule : public Shape {
public:
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape : public Shape {
public:
  T baseShape;
  NiPoint3 sweep;
  SweptShape(const SweptShape& original, const NiPoint3& displacement)
      : Shape(original), baseShape(original.baseShape), sweep(displacement) {}
};
class AABB : public Shape {
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape&, const Shape&);
};
typedef SweptShape<Sphere> SweptSphere;
typedef SweptShape<AABB> SweptAABB;
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_2(const SweptSphere&, const SweptAABB&);
extern float CombatMathUtilities_CalculateDistance_Capsule_AABB(const Capsule&, const AABB&);

template<>
// src: PC_PDB_2019 0x14099c800
float CalculateDistanceDispatcher<SweptSphere, SweptAABB>::CalculateDistance(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptSphere& first = static_cast<const SweptSphere&>(arShape1);
    const SweptAABB& second = static_cast<const SweptAABB&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptSphere relative(first, first.sweep - second.sweep);
        Capsule capsule(relative.baseShape, relative.sweep);
        return CombatMathUtilities_CalculateDistance_Capsule_AABB(capsule, second.baseShape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_2(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_5

// @f4 0x14099c920
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_5 {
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

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// A bounding sphere: centre and radius.
struct NiBound
{
	NiPoint3 m_center;
	float m_radius;

	NiBound(const NiBound& a_other) : m_center(a_other.m_center), m_radius(a_other.m_radius) {}
};

// A capsule query shape: flag bits at +3 (bit 1: active), start at +8, radius at +0x14, end at +0x18.
struct CapsuleQuery
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	NiBound m_bound;         // 08
	NiPoint3 m_end;          // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CalculateDistance_Capsule_Box(CapsuleShape* a_capsule, QueryTarget70Part* a_target);
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_2(CapsuleQuery* a_shape, QueryTarget70* a_target);

// When both are active, queries a capsule from the shape's start to its end placed relative to the target (header
// kind 0, flag from the global setting); otherwise falls back to CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_2.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_5(CapsuleQuery* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		NiBound bound = a_shape->m_bound;
		CapsuleShape capsule(bound.m_center, bound.m_center + (a_shape->m_end - a_target->m_position), bound.m_radius);
		CombatMathUtilities_CalculateDistance_Capsule_Box(&capsule, &a_target->m_part);
	}
	else
	{
		CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_5

// @f4 0x14099ca40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct _14099ca40_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ca40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099ca40_Vec3 pos;
};

struct _14099ca40_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099ca40_Vec3 pos;
};

struct _14099ca40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ca40_InnerA inner;
};

struct _14099ca40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ca40_InnerB inner;
};

struct _14099ca40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099ca40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3(_14099ca40_Query* q, const _14099ca40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_2(const _14099ca40_ShapeA* a, const _14099ca40_ShapeB* b);

inline bool IsPairFlagSet_14099ca40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099ca40(const _14099ca40_ShapeA* a, const _14099ca40_ShapeB* b) {
    if (IsPairFlagSet_14099ca40(a->flags) && IsPairFlagSet_14099ca40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099ca40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ca40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_5

// @f4 0x14099cb00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_5 {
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
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {

class Shape {
public:
    unsigned short type;
    unsigned char category;
    signed char flags;
    Shape() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
    bool HasFlag(unsigned index) const { return ((unsigned(flags) >> index) & 1) != 0; }
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere : public Shape {
public:
  NiPoint3 center;
  float radius;
};
class Capsule : public Shape {
public:
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape : public Shape {
public:
  T baseShape;
  NiPoint3 sweep;
  SweptShape(const SweptShape& original, const NiPoint3& displacement)
      : Shape(original), baseShape(original.baseShape), sweep(displacement) {}
};
class Cone : public Shape {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
};
template<class A, class B> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape&, const Shape&);
};
typedef SweptShape<Sphere> SweptSphere;
typedef SweptShape<Cone> SweptCone;
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_2(const SweptSphere&, const SweptCone&);
extern float CombatMathUtilities_CalculateDistance_Capsule_Cone(const Capsule&, const Cone&);

template<>
// src: PC_PDB_2019 0x14099cb00
float CalculateDistanceDispatcher<SweptSphere, SweptCone>::CalculateDistance(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptSphere& first = static_cast<const SweptSphere&>(arShape1);
    const SweptCone& second = static_cast<const SweptCone&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptSphere relative(first, first.sweep - second.sweep);
        Capsule capsule(relative.baseShape, relative.sweep);
        return CombatMathUtilities_CalculateDistance_Capsule_Cone(capsule, second.baseShape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_2(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_5

// @f4 0x14099cc20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_5 {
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
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {

class Shape {
public:
    unsigned short type;
    unsigned char category;
    signed char flags;
    Shape() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
    bool HasFlag(unsigned index) const { return ((unsigned(flags) >> index) & 1) != 0; }
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere : public Shape {
public:
  NiPoint3 center;
  float radius;
};
class Capsule : public Shape {
public:
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape : public Shape {
public:
  T baseShape;
  NiPoint3 sweep;
  SweptShape(const SweptShape& original, const NiPoint3& displacement)
      : Shape(original), baseShape(original.baseShape), sweep(displacement) {}
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace : public Shape {
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape&, const Shape&);
};
typedef SweptShape<Sphere> SweptSphere;
typedef SweptShape<HalfSpace> SweptHalfSpace;
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_2(const SweptSphere&, const SweptHalfSpace&);
extern float CombatMathUtilities_CalculateDistance_Capsule_HalfSpace(const Capsule&, const HalfSpace&);

template<>
// src: PC_PDB_2019 0x14099cc20
float CalculateDistanceDispatcher<SweptSphere, SweptHalfSpace>::CalculateDistance(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptSphere& first = static_cast<const SweptSphere&>(arShape1);
    const SweptHalfSpace& second = static_cast<const SweptHalfSpace&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptSphere relative(first, first.sweep - second.sweep);
        Capsule capsule(relative.baseShape, relative.sweep);
        return CombatMathUtilities_CalculateDistance_Capsule_HalfSpace(capsule, second.baseShape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_2(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_5

// @f4 0x14099cd40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;

struct _14099cd40_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099cd40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099cd40_Vec3 pos;
};

struct _14099cd40_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _14099cd40_Vec3 pos;
};

struct _14099cd40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099cd40_InnerA inner;
};

struct _14099cd40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099cd40_InnerB inner;
};

struct _14099cd40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099cd40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_3(_14099cd40_Query* q, const _14099cd40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_2(const _14099cd40_ShapeA* a, const _14099cd40_ShapeB* b);

inline bool IsPairFlagSet_14099cd40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099cd40(const _14099cd40_ShapeA* a, const _14099cd40_ShapeB* b) {
    if (IsPairFlagSet_14099cd40(a->flags) && IsPairFlagSet_14099cd40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099cd40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099cd40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_3(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_5

// @f4 0x14099ce00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_AABB_6

// @f4 0x14099ce10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Box_6

// @f4 0x14099ce20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Capsule_6

// @f4 0x14099ce30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Cone_6

// @f4 0x14099ce40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_HalfSpace_6

// @f4 0x14099ce50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_3();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_Point_6

// @f4 0x14099ce60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_6(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_SweptShape_Sphere_6

// @f4 0x14099cea0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape

// @f4 0x14099ceb0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Box(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Box

// @f4 0x14099cec0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Capsule

// @f4 0x14099ced0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Cone(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Cone

// @f4 0x14099cee0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_HalfSpace

// @f4 0x14099cef0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Point(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Point

// @f4 0x14099cf00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Sphere(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Sphere

// @f4 0x14099cf10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_2(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_2

// @f4 0x14099cf20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Box_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Box_2(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Box_2

// @f4 0x14099cf30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Capsule_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Capsule_2

// @f4 0x14099cf40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Cone_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Cone_2

// @f4 0x14099cf50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_HalfSpace_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_HalfSpace_2

// @f4 0x14099cf60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_SweptShape_Point_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Point_2(void)
{
    CombatMathUtilities_CalculateDistance_AABB_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Point_2

// @f4 0x14099cf70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_SweptShape_Sphere_2

// @f4 0x14099cf80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Box(void)
{
    CombatMathUtilities_CalculateDistance_AABB_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Box

// @f4 0x14099cf90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_AABB_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Capsule

// @f4 0x14099cfa0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Cone(void)
{
    CombatMathUtilities_CalculateDistance_AABB_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Cone

// @f4 0x14099cfb0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_AABB_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_AABB_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_HalfSpace

// @f4 0x14099d030
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box(void)
{
    CombatMathUtilities_CalculateDistance_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box

// @f4 0x14099d040
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_AABB(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_AABB

// @f4 0x14099d050
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape

// @f4 0x14099d060
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Capsule

// @f4 0x14099d070
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Cone(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Cone

// @f4 0x14099d080
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_HalfSpace

// @f4 0x14099d090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Point(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Point

// @f4 0x14099d0a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Sphere(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Sphere

// @f4 0x14099d0b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_AABB_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_AABB_2

// @f4 0x14099d0c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_2(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_2

// @f4 0x14099d0d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_Capsule_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Capsule_2

// @f4 0x14099d0e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_Cone_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Cone_2

// @f4 0x14099d0f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_HalfSpace_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_HalfSpace_2

// @f4 0x14099d100
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_SweptShape_Point_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Point_2(void)
{
    CombatMathUtilities_CalculateDistance_Box_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Point_2

// @f4 0x14099d110
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Box_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Box_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_SweptShape_Sphere_2

// @f4 0x14099d120
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_AABB(void)
{
    CombatMathUtilities_CalculateDistance_Box_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_AABB

// @f4 0x14099d130
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_Box_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Capsule

// @f4 0x14099d140
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Cone(void)
{
    CombatMathUtilities_CalculateDistance_Box_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Cone

// @f4 0x14099d150
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Box_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_Box_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_HalfSpace

// @f4 0x14099d230
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_AABB(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_AABB

// @f4 0x14099d240
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Box(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Box

// @f4 0x14099d250
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape

// @f4 0x14099d260
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Cone(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Cone

// @f4 0x14099d270
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_HalfSpace

// @f4 0x14099d280
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Point(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Point

// @f4 0x14099d290
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Sphere(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Sphere

// @f4 0x14099d2a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_AABB_2

// @f4 0x14099d2b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Box_2(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Box_2

// @f4 0x14099d2c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_2 {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CalculateDistance_SweptShape_Capsule(void*, void*);

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_2(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CalculateDistance_SweptShape_Capsule(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_2

// @f4 0x14099d2d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Cone_2

// @f4 0x14099d2e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_HalfSpace_2

// @f4 0x14099d2f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Point_2(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Point_2

// @f4 0x14099d300
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_SweptShape_Sphere_2

// @f4 0x14099d310
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_AABB(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_AABB

// @f4 0x14099d320
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Box(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Box

// @f4 0x14099d330
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Cone(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Cone

// @f4 0x14099d340
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Capsule_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_Capsule_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_HalfSpace

// @f4 0x14099d3f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone(void)
{
    CombatMathUtilities_CalculateDistance_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone

// @f4 0x14099d400
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_AABB(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_AABB

// @f4 0x14099d410
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Box(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Box

// @f4 0x14099d420
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Capsule

// @f4 0x14099d430
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape

// @f4 0x14099d440
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_HalfSpace

// @f4 0x14099d450
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Point(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Point

// @f4 0x14099d460
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Sphere(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Sphere

// @f4 0x14099d470
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_AABB_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_AABB_2

// @f4 0x14099d480
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_Box_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Box_2(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Box_2

// @f4 0x14099d490
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_Capsule_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Capsule_2

// @f4 0x14099d4a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_2(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_2

// @f4 0x14099d4b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_HalfSpace_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_HalfSpace_2

// @f4 0x14099d4c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_SweptShape_Point_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Point_2(void)
{
    CombatMathUtilities_CalculateDistance_Cone_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Point_2

// @f4 0x14099d4d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Cone_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Cone_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_SweptShape_Sphere_2

// @f4 0x14099d4e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_AABB(void)
{
    CombatMathUtilities_CalculateDistance_Cone_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_AABB

// @f4 0x14099d4f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Box(void)
{
    CombatMathUtilities_CalculateDistance_Cone_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Box

// @f4 0x14099d500
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_Cone_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Capsule

// @f4 0x14099d510
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Cone_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_Cone_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_HalfSpace

// @f4 0x14099d590
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace

// @f4 0x14099d5a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_AABB(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_AABB

// @f4 0x14099d5b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Box(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Box

// @f4 0x14099d5c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Capsule

// @f4 0x14099d5d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Cone(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Cone

// @f4 0x14099d5e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape

// @f4 0x14099d5f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Point(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Point

// @f4 0x14099d600
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Sphere(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Sphere

// @f4 0x14099d610
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_AABB_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_AABB_2

// @f4 0x14099d620
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Box_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Box_2(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Box_2

// @f4 0x14099d630
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Capsule_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Capsule_2

// @f4 0x14099d640
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Cone_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Cone_2

// @f4 0x14099d650
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_2(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_2

// @f4 0x14099d660
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Point_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Point_2(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Point_2

// @f4 0x14099d670
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_HalfSpace_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_HalfSpace_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_SweptShape_Sphere_2

// @f4 0x14099d680
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_AABB(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_AABB

// @f4 0x14099d690
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Box(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Box

// @f4 0x14099d6a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Capsule

// @f4 0x14099d6b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_HalfSpace_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Cone(void)
{
    CombatMathUtilities_CalculateDistance_HalfSpace_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Cone

// @f4 0x14099d6c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Point {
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
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<HalfSpace, Point>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float distance = halfSpace.normal.Dot(point.position) - halfSpace.distance;
    return distance > 0.0f ? distance : 0.0f;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Point

// @f4 0x14099d750
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point(void)
{
    CombatMathUtilities_CalculateDistance_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point

// @f4 0x14099d760
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_AABB(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_AABB

// @f4 0x14099d770
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Box(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Box

// @f4 0x14099d780
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Capsule(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Capsule

// @f4 0x14099d790
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Cone(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Cone

// @f4 0x14099d7a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_HalfSpace

// @f4 0x14099d7b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape

// @f4 0x14099d7c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_Sphere();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Sphere(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Sphere

// @f4 0x14099d7d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_AABB_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_AABB_2

// @f4 0x14099d7e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_Box_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Box_2(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Box_2

// @f4 0x14099d7f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_Capsule_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Capsule_2

// @f4 0x14099d800
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_Cone_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Cone_2

// @f4 0x14099d810
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_HalfSpace_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_HalfSpace_2

// @f4 0x14099d820
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_Point_SweptShape_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_2(void)
{
    CombatMathUtilities_CalculateDistance_Point_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_2

// @f4 0x14099d830
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_SweptShape_Sphere_2

// @f4 0x14099d910
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_HalfSpace {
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
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Point, HalfSpace>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeB);
    const float distance = halfSpace.normal.Dot(point.position) - halfSpace.distance;
    return distance > 0.0f ? distance : 0.0f;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_HalfSpace

// @f4 0x14099da00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_AABB(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_AABB

// @f4 0x14099da10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Box(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Box

// @f4 0x14099da20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Capsule(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Capsule

// @f4 0x14099da30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Cone(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Cone

// @f4 0x14099da40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_HalfSpace

// @f4 0x14099da50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Point(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Point

// @f4 0x14099da60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape

// @f4 0x14099da70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_AABB_2

// @f4 0x14099da80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Box_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Box_2

// @f4 0x14099da90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Capsule_2

// @f4 0x14099daa0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Cone_2

// @f4 0x14099dab0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_HalfSpace_2

// @f4 0x14099dac0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Point_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_Point_2

// @f4 0x14099dad0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_2();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_2(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_SweptShape_2

// @f4 0x14099e140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t pad0;
    uint8_t type;
    uint8_t pad3;

    explicit Shape(uint8_t aType) : pad0(0), type(aType), pad3(0) {}
};

template <typename T>
class ShapeT : public Shape {
public:
    explicit ShapeT(uint8_t aType) : Shape(aType) {}
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

template <typename T>
class SweptShape : public ShapeT<SweptShape<T>> {
public:
    T mShape;
    NiPoint3 Translation;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
    LineSegment(const NiPoint3& start, const NiPoint3& end) : Start(start), Vector(end - start) {
        fSquaredLength = Vector.y * Vector.y + Vector.x * Vector.x + Vector.z * Vector.z;
    }
};
class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
    Capsule(const Sphere& sphere, const NiPoint3& translation)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(sphere.Center, sphere.Center + translation), fRadius(sphere.fRadius) {}
};

template <typename T1, typename T2>
bool CheckIntersection(const T1& arShape1, const T2& arShape2);

template <typename T1, typename T2>
struct CheckIntersectionDispatcher2 {
    static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
};

// src: PC_PDB_2019 0x14099e140
template <>
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<AABB>>, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<AABB>>& arShape1,
    const Sphere& arShape2) {
    const NiPoint3 negTrans(-arShape1.Translation.x, -arShape1.Translation.y, -arShape1.Translation.z);
    Capsule capsule(arShape2, negTrans);
    return CombatMathUtilities::CheckIntersection<SweptShape<AABB>, Capsule>(arShape1.mShape, capsule);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere

// @f4 0x14099e360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<SweptShape<Box>, Capsule>(const SweptShape<Box> &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099e360
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<Box> >, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<Box> > &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere

// @f4 0x14099e820
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<SweptShape<Cone>, Capsule>(const SweptShape<Cone> &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099e820
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<Cone> >, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<Cone> > &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere

// @f4 0x14099ea40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<SweptShape<HalfSpace>, Capsule>(const SweptShape<HalfSpace> &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099ea40
bool CheckIntersectionDispatcher2<SweptShape<SweptShape<HalfSpace> >, Sphere>::CheckIntersection(
    const SweptShape<SweptShape<HalfSpace> > &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere

// @f4 0x14099ec60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere {
// addr: 0x14099ec60
// src: public PC_PDB_2019 0x14099ec60 CombatMathUtilities::CheckIntersectionDispatcher2<SweptShape<SweptShape<Point> >,Sphere>::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3 operator+(const NiPoint3& a) const { return NiPoint3(x + a.x, y + a.y, z + a.z); }
    NiPoint3 operator-(const NiPoint3& a) const { return NiPoint3(x - a.x, y - a.y, z - a.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment(const NiPoint3& aStart, const NiPoint3& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class LocalSphere
{
public:
    uint32_t uiHeader;
    NiPoint3 Center;
    float fRadius;
};

class SweptPoint
{
public:
    uint32_t uiHeader;
    NiPoint3 mShape;
    uint32_t uiPad;
    NiPoint3 Translation;
};

class SweptSweptPoint
{
public:
    uint32_t uiHeader;
    SweptPoint mShape;
    NiPoint3 Translation;
};

class LocalCapsule : public Shape
{
public:
    LineSegment Segment;
    float fRadius;
    LocalCapsule(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection(SweptShape<Point> const&, Capsule const&)
extern bool CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6(const SweptPoint& arShape1, const LocalCapsule& arShape2);

class LocalCheckIntersectionDispatcher2
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere(const SweptSweptPoint& arShape1, const LocalSphere& arShape2);
};

bool LocalCheckIntersectionDispatcher2::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere(const SweptSweptPoint& arShape1, const LocalSphere& arShape2)
{
    // the outer sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6(arShape1.mShape, LocalCapsule(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere

// @f4 0x14099f140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<AABB, Capsule>(const AABB &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099f140
bool CheckIntersectionDispatcher2<SweptShape<AABB>, Sphere>::CheckIntersection(
    const SweptShape<AABB> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere_2

// @f4 0x14099f360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Box, Capsule>(const Box &arShape1, const Capsule &arShape2);

template <>
// src: PC_PDB_2019 0x14099f360
bool CheckIntersectionDispatcher2<SweptShape<Box>, Sphere>::CheckIntersection(
    const SweptShape<Box> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere_2

// @f4 0x14099f580
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere_2 {
// addr: 0x14099f580
// src: public PC_PDB_2019 0x14099f580 CombatMathUtilities::CheckIntersectionDispatcher2<SweptShape<Capsule>,Sphere>::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3 operator+(const NiPoint3& a) const { return NiPoint3(x + a.x, y + a.y, z + a.z); }
    NiPoint3 operator-(const NiPoint3& a) const { return NiPoint3(x - a.x, y - a.y, z - a.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LocalLineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Direction;
    float fLengthSquared;
    LocalLineSegment(const NiPoint3& aStart, const NiPoint3& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class LocalSphere
{
public:
    uint32_t uiHeader;
    NiPoint3 Center;
    float fRadius;
};

class LocalCapsule : public Shape
{
public:
    LocalLineSegment Segment;
    float fRadius;
    LocalCapsule(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

class SweptCapsule
{
public:
    uint32_t uiHeader;
    LocalCapsule mShape;
    NiPoint3 Translation;
};

// SegmentDistanceSquared(LineSegment const&, LineSegment const&)
extern float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const LocalLineSegment& arSeg1, const LocalLineSegment& arSeg2);

// capsule against capsule: segment distance compared with the summed radii
inline bool LocalCheckIntersection(const LocalCapsule& arShape1, const LocalCapsule& arShape2)
{
    float fRadius = arShape1.fRadius + arShape2.fRadius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment(arShape1.Segment, arShape2.Segment) <= fRadius * fRadius;
}

class LocalCheckIntersectionDispatcher2
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere_2(const SweptCapsule& arShape1, const LocalSphere& arShape2);
};

bool LocalCheckIntersectionDispatcher2::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere_2(const SweptCapsule& arShape1, const LocalSphere& arShape2)
{
    // the sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return LocalCheckIntersection(arShape1.mShape, LocalCapsule(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere_2

// @f4 0x14099f7b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arStart, arEnd), fRadius(afRadius) {}
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <>
bool CheckIntersection<Cone, Capsule>(const Cone &arShape1, const Capsule &arShape2);

template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
// src: PC_PDB_2019 0x14099f7b0
bool CheckIntersectionDispatcher2<SweptShape<Cone>, Sphere>::CheckIntersection(
    const SweptShape<Cone> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(
      arShape1.mShape,
      Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere_2

// @f4 0x14099f9d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2 {
// addr: 0x14099ec60
// src: public PC_PDB_2019 0x14099ec60 CombatMathUtilities::CheckIntersectionDispatcher2<SweptShape<SweptShape<Point> >,Sphere>::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3 operator+(const NiPoint3& a) const { return NiPoint3(x + a.x, y + a.y, z + a.z); }
    NiPoint3 operator-(const NiPoint3& a) const { return NiPoint3(x - a.x, y - a.y, z - a.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment(const NiPoint3& aStart, const NiPoint3& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class LocalSphere
{
public:
    uint32_t uiHeader;
    NiPoint3 Center;
    float fRadius;
};

class SweptPoint
{
public:
    uint32_t uiHeader;
    NiPoint3 mShape;
    uint32_t uiPad;
    NiPoint3 Translation;
};

class SweptSweptPoint
{
public:
    uint32_t uiHeader;
    SweptPoint mShape;
    NiPoint3 Translation;
};

class LocalCapsule : public Shape
{
public:
    LineSegment Segment;
    float fRadius;
    LocalCapsule(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection(SweptShape<Point> const&, Capsule const&)
extern bool CombatMathUtilities_CheckIntersection_HalfSpace_Capsule(const SweptPoint& arShape1, const LocalCapsule& arShape2);

class LocalCheckIntersectionDispatcher2
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2(const SweptSweptPoint& arShape1, const LocalSphere& arShape2);
};

bool LocalCheckIntersectionDispatcher2::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2(const SweptSweptPoint& arShape1, const LocalSphere& arShape2)
{
    // the outer sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return CombatMathUtilities_CheckIntersection_HalfSpace_Capsule(arShape1.mShape, LocalCapsule(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2

// @f4 0x14099fbf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Point &arPoint, const Capsule &arCapsule) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}

template <>
// src: PC_PDB_2019 0x14099fbf0
bool CheckIntersectionDispatcher2<SweptShape<Point>, Sphere>::CheckIntersection(
    const SweptShape<Point> &arShape1, const Sphere &arShape2) {
  return CombatMathUtilities::CheckIntersection(arShape1.mShape, Capsule(arShape2, -arShape1.Translation));
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere_2

// @f4 0x14099fe10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere_2 {
// src: PC_PDB_2019 0x14099fe10 (Game/AI/Combat/CombatMathUtilities.cpp)
// CheckIntersectionDispatcher2<SweptShape<Sphere>, Sphere>::CheckIntersection: sweeps the static sphere backwards
// along the moving sphere's translation (a capsule) and tests the moving sphere's centre against it.

// src: modding community (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

namespace CombatMathUtilities
{
    // The shape kind of each shape class, set up at start-up.  Reasoned name.
    extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;   // ShapeT<Capsule> kind

    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>: the 4-byte shape header)
    template <class T>
    class ShapeT
    {
    public:
        ShapeT(unsigned char aucKind) : usFlags(0), ucKind(aucKind), ucPad(0) {}

        unsigned short usFlags;   // 00
        unsigned char ucKind;     // 02
        unsigned char ucPad;      // 03
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment)
    class LineSegment
    {
    public:
        LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd)
            : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength())
        {
        }

        NiPoint3 Start;          // 00
        NiPoint3 Direction;      // 0c
        float fLengthSquared;    // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Capsule)
    class Capsule : public ShapeT<Capsule>
    {
    public:
        template <class T>
        Capsule(const T& arShape, const NiPoint3& arTranslation)
            : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arShape.Center, arShape.Center + arTranslation), fRadius(arShape.fRadius)
        {
        }

        LineSegment Segment;   // 04
        float fRadius;         // 20
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Sphere)
    class Sphere
    {
    public:
        unsigned int uiHeader;   // 00 (ShapeT<Sphere>)
        NiPoint3 Center;         // 04
        float fRadius;           // 10
    };

    // src: PC_PDB_2019 (CombatMathUtilities::SweptShape<T>)
    template <class T>
    class SweptShape
    {
    public:
        unsigned int uiHeader;   // 00 (ShapeT<SweptShape<T> >)
        T mShape;                // 04
        NiPoint3 Translation;    // 18
    };

    float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

    // src: PC_PDB_2019 (CombatMathUtilities::CheckIntersectionDispatcher2<T1, T2>)
    template <class T1, class T2>
    struct CheckIntersectionDispatcher2
    {
        static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
    };

    // src: PC_PDB_2019 0x14099fe10
    template <>
    bool CheckIntersectionDispatcher2<SweptShape<Sphere>, Sphere>::CheckIntersection(const SweptShape<Sphere>& arShape1,
        const Sphere& arShape2)
    {
        Capsule kCapsule(arShape2, -arShape1.Translation);
        float fRadius = kCapsule.fRadius + arShape1.mShape.fRadius;
        return CalculateDistanceSquared(kCapsule.Segment, arShape1.mShape.Center) <= fRadius * fRadius;
    }
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere_2

// @f4 0x1409a00b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_AABB_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_AABB_Sphere(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_AABB_Sphere

// @f4 0x1409a0220
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Box_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Box_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Box_Sphere

// @f4 0x1409a0250
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule

// @f4 0x1409a03b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule_Point {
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

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule_Point(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule_Point

// @f4 0x1409a03e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule_Sphere {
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

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Capsule_Sphere

// @f4 0x1409a0560
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Cone_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Cone_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Cone_Sphere

// @f4 0x1409a0870
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Point_Capsule {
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

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Point_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Point_Capsule

// @f4 0x1409a0990
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, SweptShape<AABB> >(const Capsule &arShape1, const SweptShape<AABB> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0990
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<AABB> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<AABB> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB

// @f4 0x1409a0a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, SweptShape<Box> >(const Capsule &arShape1, const SweptShape<Box> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0a70
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<Box> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<Box> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box

// @f4 0x1409a0cb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, SweptShape<Cone> >(const Capsule &arShape1, const SweptShape<Cone> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0cb0
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<Cone> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<Cone> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone

// @f4 0x1409a0d90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace {
// addr: 0x1409a0d90
// src: public PC_PDB_2019 0x1409a0d90 CombatMathUtilities::CheckIntersectionDispatcher2<Sphere,SweptShape<SweptShape<HalfSpace> > >::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3 operator+(const NiPoint3& a) const { return NiPoint3(x + a.x, y + a.y, z + a.z); }
    NiPoint3 operator-(const NiPoint3& a) const { return NiPoint3(x - a.x, y - a.y, z - a.z); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment(const NiPoint3& aStart, const NiPoint3& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class LocalSphere
{
public:
    uint32_t uiHeader;
    NiPoint3 Center;
    float fRadius;
};

class LocalHalfSpace
{
public:
    uint32_t uiHeader;
    NiPoint3 Normal;
    float fDistance;
    char pad14[0x0c];
};

class SweptHalfSpace
{
public:
    uint32_t uiHeader;
    LocalHalfSpace mShape;
    NiPoint3 Translation;
};

class SweptSweptHalfSpace
{
public:
    uint32_t uiHeader;
    SweptHalfSpace mShape;
    NiPoint3 Translation;
};

class LocalCapsule : public Shape
{
public:
    LineSegment Segment;
    float fRadius;
    LocalCapsule(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection<Capsule,SweptShape<HalfSpace> >
extern bool CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace_2(const LocalCapsule& arShape1, const SweptHalfSpace& arShape2);

class LocalCheckIntersectionDispatcher2
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace(const LocalSphere& arShape1, const SweptSweptHalfSpace& arShape2);
};

bool LocalCheckIntersectionDispatcher2::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace(const LocalSphere& arShape1, const SweptSweptHalfSpace& arShape2)
{
    // the moving sphere is tested as a capsule swept along the reversed translation
    LocalCapsule capsule(arShape1.Center, -arShape2.Translation, arShape1.fRadius);
    return CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace_2(capsule, arShape2.mShape);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace

// @f4 0x1409a0e70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, SweptShape<Point> >(const Capsule &arShape1, const SweptShape<Point> &arShape2);

template <>
// src: PC_PDB_2019 0x1409a0e70
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<Point> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<Point> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point

// @f4 0x1409a10d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, AABB>(const Capsule &arShape1, const AABB &arShape2);

template <>
// src: PC_PDB_2019 0x1409a10d0
bool CheckIntersectionDispatcher2<Sphere, SweptShape<AABB> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<AABB> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB_2

// @f4 0x1409a11b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, Box>(const Capsule &arShape1, const Box &arShape2);

template <>
// src: PC_PDB_2019 0x1409a11b0
bool CheckIntersectionDispatcher2<Sphere, SweptShape<Box> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<Box> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box_2

// @f4 0x1409a1290
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Capsule_2 {
class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
	NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

extern bool CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

namespace CombatMathUtilities
{
	template <class T> class ShapeT
	{
	public:
		ShapeT() : usFlags(0), bDebugDraw(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), bDrawn(false) {}

		unsigned short usFlags;
		bool bDebugDraw;
		bool bDrawn;
	};

	class LineSegment
	{
	public:
		LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd) :
			Start(arStart), Direction(arEnd - arStart)
		{
			fLengthSquared = Direction.SqrLength();
		}

		NiPoint3 Start;
		NiPoint3 Direction;
		float fLengthSquared;
	};

	float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);

	class Sphere : public ShapeT<Sphere>
	{
	public:
		NiPoint3 Center;
		float fRadius;
	};

	class Capsule : public ShapeT<Capsule>
	{
	public:
		Capsule(const Sphere& arSphere, const NiPoint3& arTranslation) :
			Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius)
		{
		}

		LineSegment Segment;
		float fRadius;
	};

	template <class T> class SweptShape : public ShapeT<SweptShape<T> >
	{
	public:
		T mShape;
		NiPoint3 Translation;
	};

	template <class T1, class T2> struct CheckIntersectionDispatcher2
	{
		static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
	};

	// src: PC_PDB_2019 0x1409a1290
	template <>
	bool CheckIntersectionDispatcher2<Sphere, SweptShape<Capsule> >::CheckIntersection(const Sphere& arShape1, const SweptShape<Capsule>& arShape2)
	{
		Capsule sweptSphere(arShape1, -arShape2.Translation);
		float fRadius = sweptSphere.fRadius + arShape2.mShape.fRadius;
		return CalculateDistanceSquared(sweptSphere.Segment, arShape2.mShape.Segment) <= fRadius * fRadius;
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Capsule_2

// @f4 0x1409a1380
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, Cone>(const Capsule &arShape1, const Cone &arShape2);

template <>
// src: PC_PDB_2019 0x1409a1380
bool CheckIntersectionDispatcher2<Sphere, SweptShape<Cone> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<Cone> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone_2

// @f4 0x1409a1460
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
bool CheckIntersection<Capsule, HalfSpace>(const Capsule &arShape1, const HalfSpace &arShape2);

template <>
// src: PC_PDB_2019 0x1409a1460
bool CheckIntersectionDispatcher2<Sphere, SweptShape<HalfSpace> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<HalfSpace> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace_2

// @f4 0x1409a1540
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}

template <>
// src: PC_PDB_2019 0x1409a1540
bool CheckIntersectionDispatcher2<Sphere, SweptShape<Point> >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<Point> &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point_2

// @f4 0x1409a1620
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_2 {
// addr: 0x1409a1620
// src: public PC_PDB_2019 0x1409a1620 CombatMathUtilities::CheckIntersectionDispatcher2<Sphere,SweptShape<Sphere> >::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

class LocalNiPoint3
{
public:
    float x, y, z;
    LocalNiPoint3() {}
    LocalNiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    LocalNiPoint3(const LocalNiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
    LocalNiPoint3 operator+(const LocalNiPoint3& a) const { return LocalNiPoint3(x + a.x, y + a.y, z + a.z); }
    LocalNiPoint3 operator-(const LocalNiPoint3& a) const { return LocalNiPoint3(x - a.x, y - a.y, z - a.z); }
    LocalNiPoint3 operator-() const { return LocalNiPoint3(-x, -y, -z); }
    float Dot(const LocalNiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
};

// common shape header: flags, shape type, padding
class Shape
{
public:
    uint16_t usFlags;
    uint8_t ucType;
    uint8_t ucPad;
    Shape(uint8_t aType) : usFlags(0), ucType(aType), ucPad(0) {}
};

class LocalLineSegment
{
public:
    LocalNiPoint3 Start;
    LocalNiPoint3 Direction;
    float fLengthSquared;
    LocalLineSegment(const LocalNiPoint3& aStart, const LocalNiPoint3& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class LocalSphere
{
public:
    uint32_t uiHeader;
    LocalNiPoint3 Center;
    float fRadius;
};

class SweptSphere
{
public:
    uint32_t uiHeader;
    LocalSphere mShape;
    LocalNiPoint3 Translation;
};

class Capsule : public Shape
{
public:
    LocalLineSegment Segment;
    float fRadius;
    Capsule(const LocalNiPoint3& aStart, const LocalNiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CalculateDistanceSquared(LineSegment const&, NiPoint3 const&)
extern float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const LocalLineSegment& arSegment, const LocalNiPoint3& arPoint);

class LocalCheckIntersectionDispatcher2
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_2(const LocalSphere& arShape1, const SweptSphere& arShape2);
};

bool LocalCheckIntersectionDispatcher2::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_2(const LocalSphere& arShape1, const SweptSphere& arShape2)
{
    // the moving sphere is tested as a capsule swept along the reversed translation
    Capsule capsule(arShape1.Center, -arShape2.Translation, arShape1.fRadius);
    const float fRadius = capsule.fRadius + arShape2.mShape.fRadius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule.Segment, arShape2.mShape.Center) <= fRadius * fRadius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_2

// @f4 0x1409a1710
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_AABB {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_AABB(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_AABB

// @f4 0x1409a1750
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Box {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_Box(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Box(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_Box(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Box

// @f4 0x1409a1780
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Capsule {
// The records touched by this routine: a bounded point and a capsule whose
// segment is an origin, an axis and the length of that axis.
struct RangePoint {
    uint32_t kind;
    float x;
    float y;
    float z;
    float radius;
};

struct RangeCapsule {
    uint32_t kind;
    float x;
    float y;
    float z;
    float axisX;
    float axisY;
    float axisZ;
    float axisLength;
    float radius;
};

// Squared distance from a point to a capsule; both arguments start at the
// first coordinate of the corresponding geometry block.
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* capsule, const float* point);

// No published symbol name is known at this address.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Capsule(const RangePoint* point, const RangeCapsule* capsule) {
    float reach = capsule->radius + point->radius;
    float distanceSq = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(&capsule->x, &point->x);
    return distanceSq <= reach * reach;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Capsule

// @f4 0x1409a17c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Cone {
struct Point
{
    float x, y, z;
};

struct Target;

float CombatMathUtilities_CalculateDistanceSquared_Cone(Target* target, const Point* point); // squared distance

struct Sphere
{
    bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Cone(Target* target);

    uint32_t        unk00;
    Point center; // 0x04
    float           radius; // 0x10
};

// True when the target lies within the radius of the center.
bool Sphere::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Cone(Target* target)
{
    float distance = CombatMathUtilities_CalculateDistanceSquared_Cone(target, &center);
    return radius * radius >= distance;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_Cone

// @f4 0x1409a1950
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_3(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere

// @f4 0x1409a1b30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_3(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere

// @f4 0x1409a1d10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Capsule_Sphere {
extern bool CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

// src: modding community
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 result = { x - other.x, y - other.y, z - other.z };
        return result;
    }

    float SqrLength() const { return x * x + y * y + z * z; }
};

struct SweepInput {
    uint8_t unk00[0x8];
    NiPoint3 start;
    float radius;
    NiPoint3 offset;
};

struct SweepQuery {
    uint16_t flags;
    bool useGlobalSetting;
    bool flag3;
    NiPoint3 start;
    NiPoint3 delta;
    float lengthSquared;
    float radius;
};

struct World;
bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_4(World* world, SweepQuery* query);

// Sweeps a sphere from the input's start along its offset.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Capsule_Sphere(World* world, const SweepInput* input)
{
    SweepQuery query;
    query.flags = 0;
    query.useGlobalSetting = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    query.flag3 = false;
    query.start = input->start;
    NiPoint3 end = query.start + input->offset;
    query.delta = end - query.start;
    query.lengthSquared = query.delta.SqrLength();
    query.radius = input->radius;
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_4(world, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Capsule_Sphere

// @f4 0x1409a1ef0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere {
struct Point
{
    float x, y, z;

    Point operator+(const Point& other) const
    {
        Point sum = { x + other.x, y + other.y, z + other.z };
        return sum;
    }

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct SearchInput
{
    uintptr_t unknown00;
    Point origin;
    float radius;
    Point offset;
};

struct SearchQuery
{
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    Point origin;
    Point direction;
    float distanceSquared;
    float radius;
};

struct SearchContext;
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_3(SearchContext* context, const SearchQuery* query);

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere(SearchContext* context, const SearchInput* input)
{
    const Point origin = input->origin;
    SearchQuery query;
    query.reserved = 0;
    query.flags = 0;
    query.mode = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    const Point end = origin + input->offset;
    query.direction = end - origin;
    query.origin = origin;
    query.distanceSquared = query.direction.LengthSquared();
    query.radius = input->radius;
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_3(context, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere

// @f4 0x1409a20d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere {

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_3(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere

// @f4 0x1409a22b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere {
struct Point
{
    float x, y, z;

    Point operator+(const Point& other) const
    {
        Point sum = { x + other.x, y + other.y, z + other.z };
        return sum;
    }

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct SearchInput
{
    uintptr_t searchDescriptor;
    Point origin;
    float radius;
    Point offset;
};

struct SearchQuery
{
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    Point origin;
    Point direction;
    float distanceSquared;
    float radius;
};

struct SearchContext;
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
bool CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_3(SearchContext* context, const SearchQuery* query);

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere(SearchContext* context, const SearchInput* input)
{
    const Point origin = input->origin;
    SearchQuery query;
    query.reserved = 0;
    query.flags = 0;
    query.mode = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    const Point end = origin + input->offset;
    query.direction = end - origin;
    query.origin = origin;
    query.distanceSquared = query.direction.LengthSquared();
    query.radius = input->radius;
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_3(context, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere

// @f4 0x1409a2490
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere {

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_3(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_3(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere

// @f4 0x1409a2670
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere_2 {
struct Point
{
    float x, y, z;

    Point operator+(const Point& other) const
    {
        Point sum = { x + other.x, y + other.y, z + other.z };
        return sum;
    }

    Point operator-(const Point& other) const
    {
        Point difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }

    float LengthSquared() const { return x * x + y * y + z * z; }
};

struct SearchInput
{
    uintptr_t unknown00;
    Point origin;
    float radius;
    Point offset;
};

struct SearchQuery
{
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    Point origin;
    Point direction;
    float distanceSquared;
    float radius;
};

struct SearchContext;
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
bool CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_6(SearchContext* context, const SearchQuery* query);

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere_2(SearchContext* context, const SearchInput* input)
{
    const Point origin = input->origin;
    SearchQuery query;
    query.reserved = 0;
    query.flags = 0;
    query.mode = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    const Point end = origin + input->offset;
    query.direction = end - origin;
    query.origin = origin;
    query.distanceSquared = query.direction.LengthSquared();
    query.radius = input->radius;
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_6(context, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere_2

// @f4 0x1409a2850
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere_2 {

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere_2(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_6(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere_2

// @f4 0x1409a2ca0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere_2 {
struct QueryResult {
    uint16_t unk00;
    uint8_t flag;
    uint8_t unk03;
    float x;
    float y;
    float z;
    float dx;
    float dy;
    float dz;
    float distSq;
    float extra;
};

struct QueryInput {
    uint32_t unk00;
    uint32_t unk04;
    float x;
    float y;
    float z;
    float extra;
    float ex;
    float ey;
    float ez;
};

extern "C" uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" void CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_6(void* self, QueryResult* result);

void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere_2(void* self, const QueryInput* in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;
    float dx = (x + in->ex) - x;
    float dy = (y + in->ey) - y;
    float dz = (z + in->ez) - z;
    float distSq = dy * dy + dx * dx + dz * dz;
    float extra = in->extra;
    QueryResult r = {0, CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, 0, x, y, z, dx, dy, dz, distSq, extra};
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_6(self, &r);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere_2

// @f4 0x1409a2e80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere_2 {

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere_2(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_6(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere_2

// @f4 0x1409a3060
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere_2 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere_2(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere_2

// @f4 0x1409a32d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB

// @f4 0x1409a3380
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box

// @f4 0x1409a3430
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule

// @f4 0x1409a34e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone

// @f4 0x1409a3590
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace

// @f4 0x1409a3640
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point

// @f4 0x1409a36f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_3 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Sphere(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_2(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Sphere(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_3

// @f4 0x1409a37a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_2 {
// A three-component vector used by the pathing code.
struct Vector3 {
    float x;
    float y;
    float z;
};

// The path query handed to the path builder: a start point, the segment
// direction and its squared length, plus the radius of the search.
struct PathingLocation {
    uint16_t flags;
    uint8_t layer;
    uint8_t kind;
    Vector3 start;
    Vector3 end;
    float lengthSq;
    float radius;
};

// A source location: where the search starts, how far it reaches and which
// way it faces.
struct PathingSource {
    uint32_t unk00;
    uint32_t unk04;
    Vector3 position;
    float radius;
    Vector3 direction;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB_2(PathingLocation* location, void* target);

// CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_2: builds the path query for a source location and starts the
// path request.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_2(const PathingSource* source, void* target) {
    PathingLocation location;
    location.kind = 0;
    location.flags = 0;
    location.layer = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    location.start = source->position;
    Vector3 end;
    end.x = location.start.x + source->direction.x;
    end.y = location.start.y + source->direction.y;
    end.z = location.start.z + source->direction.z;
    location.end.x = end.x - location.start.x;
    location.end.y = end.y - location.start.y;
    location.end.z = end.z - location.start.z;
    location.lengthSq = location.end.x * location.end.x + location.end.y * location.end.y +
                        location.end.z * location.end.z;
    location.radius = source->radius;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB_2(&location, target);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_2

// @f4 0x1409a3850
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_2 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_2(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_2

// @f4 0x1409a3a40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_2 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_2(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_2

// @f4 0x1409a3af0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_2 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_2(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_2

// @f4 0x1409a3ba0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point_2 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point_2(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point_2(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point_2(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point_2

// @f4 0x1409a3c50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_3 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_AABB(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_3(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_AABB(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_3

// @f4 0x1409a3d00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_3 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_Box(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_3(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_Box(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_3

// @f4 0x1409a3db0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule_3 {
struct LineSegment {
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

float SegmentDistanceSquared(const LineSegment& a, const LineSegment& b);

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;     // capsule shape type

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    uint16_t usID;
    uint8_t ucType;
    uint8_t ucFlags;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
};

template <class A, class B>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const A& arShape1, const B& arShape2);
};

// Sweeps the sphere into a capsule and tests it against the capsule.
// src: PC_PDB_2019 0x1409a3db0
template <>
bool CheckIntersectionDispatcher3<SweptShape<Sphere>, Capsule>::CheckIntersection(const SweptShape<Sphere>& arShape1, const Capsule& arShape2)
{
    const NiPoint3& start = arShape1.mShape.Center;
    const NiPoint3& offset = arShape1.Translation;
    Capsule capsule;
    capsule.usID = 0;
    capsule.ucType = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    capsule.ucFlags = 0;
    NiPoint3 end;
    end.x = start.x + offset.x;
    end.y = start.y + offset.y;
    end.z = start.z + offset.z;
    capsule.Segment.Vector.x = end.x - start.x;
    capsule.Segment.Vector.y = end.y - start.y;
    capsule.Segment.Start = start;
    capsule.Segment.Vector.z = end.z - start.z;
    capsule.Segment.fSquaredLength = capsule.Segment.Vector.x * capsule.Segment.Vector.x
        + capsule.Segment.Vector.y * capsule.Segment.Vector.y
        + capsule.Segment.Vector.z * capsule.Segment.Vector.z;
    capsule.fRadius = arShape1.mShape.fRadius;
    float fRadiusSum = capsule.fRadius + arShape2.fRadius;
    return SegmentDistanceSquared(capsule.Segment, arShape2.Segment) <= fRadiusSum * fRadiusSum;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule_3

// @f4 0x1409a3e80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_3 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_Cone(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_3(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_Cone(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_3

// @f4 0x1409a3f30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_3 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
void CombatMathUtilities_CheckIntersection_Capsule_HalfSpace(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_3(SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    CombatMathUtilities_CheckIntersection_Capsule_HalfSpace(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_3

// @f4 0x1409a3fe0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point_3 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint);
inline bool CheckIntersection(const Capsule &arCapsule, const Point &arPoint) {
  float fRadius = arCapsule.fRadius;
  return CalculateDistanceSquared(arCapsule.Segment, arPoint.m_Point) <= fRadius * fRadius;
}
template <class A, class B> struct CheckIntersectionDispatcher3 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
// src: PC_PDB_2019 0x1409a3fe0
bool CheckIntersectionDispatcher3<SweptShape<Sphere>, Point>::CheckIntersection(
    const SweptShape<Sphere> &arShape1, const Point &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1.mShape, arShape1.Translation), arShape2);
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point_3

// @f4 0x1409a41c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_SweptShape {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_AABB_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_SweptShape(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_AABB_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_SweptShape

// @f4 0x1409a42f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_Sphere(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_Sphere

// @f4 0x1409a4400
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_SweptShape {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_Box_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_SweptShape(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_Box_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_SweptShape

// @f4 0x1409a4500
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_Sphere

// @f4 0x1409a4530
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule

// @f4 0x1409a4750
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_Point {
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

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_Point(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_Point

// @f4 0x1409a4780
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_Sphere {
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

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_Sphere

// @f4 0x1409a48a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_SweptShape {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_Cone_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_SweptShape(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_Cone_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_SweptShape

// @f4 0x1409a49a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_Sphere

// @f4 0x1409a4ab0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_HalfSpace_SweptShape {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
uint64_t CombatMathUtilities_CheckIntersection_HalfSpace_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_HalfSpace_SweptShape(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return CombatMathUtilities_CheckIntersection_HalfSpace_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_HalfSpace_SweptShape

// @f4 0x1409a4cf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Point_SweptShape {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

namespace CombatMathUtilities
{

class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template <class T>
class ShapeT
{
public:
    uint32_t header;    // 0x00
};

class Point : public ShapeT<Point>
{
public:
    NiPoint3 m_Point;   // 0x04
};

class Sphere : public ShapeT<Sphere>
{
public:
    NiPoint3 Center;    // 0x04
    float fRadius;      // 0x10
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> >
{
public:
    T mShape;           // 0x04
    NiPoint3 Translation;
};

struct Capsule
{
    uint16_t usID;
    uint8_t ucType;
    uint8_t Flags;
    LineSegment Segment;
    float fRadius;
};

template <class A, class B> struct CheckIntersectionDispatcher3
{
    static bool CheckIntersection(const A& arShape1, const B& arShape2);
};

// src: PC_PDB_2019 0x1409a4cf0
template <>
bool CheckIntersectionDispatcher3<Point, SweptShape<Sphere> >::CheckIntersection(const Point& arShape1, const SweptShape<Sphere>& arShape2)
{
    const Sphere& sphere = arShape2.mShape;
    Capsule capsule;
    capsule.usID = 0;
    capsule.ucType = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    capsule.Flags = 0;
    NiPoint3 end;
    end.x = sphere.Center.x + arShape2.Translation.x;
    end.y = sphere.Center.y + arShape2.Translation.y;
    end.z = sphere.Center.z + arShape2.Translation.z;
    capsule.Segment.Vector.x = end.x - sphere.Center.x;
    capsule.Segment.Vector.y = end.y - sphere.Center.y;
    capsule.Segment.Start = sphere.Center;
    capsule.Segment.Vector.z = end.z - sphere.Center.z;
    capsule.Segment.fSquaredLength = capsule.Segment.Vector.x * capsule.Segment.Vector.x
        + capsule.Segment.Vector.y * capsule.Segment.Vector.y
        + capsule.Segment.Vector.z * capsule.Segment.Vector.z;
    float radius = sphere.fRadius;
    capsule.fRadius = radius;
    float distance = CalculateDistanceSquared(capsule.Segment, arShape1.m_Point);
    return distance <= radius * radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Point_SweptShape

// @f4 0x1409a4e00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Point_Capsule {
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

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Point_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Point_Capsule

// @f4 0x1409a4f20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_AABB {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_AABB(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_AABB

// @f4 0x1409a4f60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Box {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_Box(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Box(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_Box(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Box

// @f4 0x1409a4f90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Capsule {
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

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Capsule

// @f4 0x1409a4fd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Cone {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_Cone(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Cone(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_Cone(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Sphere_Cone

// @f4 0x1409a5090
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB

// @f4 0x1409a5190
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box

// @f4 0x1409a5290
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule

// @f4 0x1409a5390
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone

// @f4 0x1409a5490
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace

// @f4 0x1409a5590
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point

// @f4 0x1409a5690
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere

// @f4 0x1409a5790
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_2

// @f4 0x1409a5890
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_2 {
// A shape's placement: a header, a 3x3 rotation and a translation.
struct ShapeTransform
{
    uint16_t unk00;
    uint8_t unk02;
    int8_t flags;
    uint32_t unk04;
    uint32_t unk08;
    float rotate[9];
    NiPoint3 translate;

    bool IsTransformed() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

struct ShapeOrigin;

struct ShapeOwner
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    int8_t flags;

    bool IsTransformed() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
    const ShapeOrigin* GetOrigin() const
    {
        return reinterpret_cast<const ShapeOrigin*>(reinterpret_cast<const uint8_t*>(this) + 0x10);
    }
};

inline const NiPoint3& GetOriginCenter(const ShapeOrigin* origin)
{
    return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(origin) + 0x60);
}

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_2(const ShapeTransform* shape, const ShapeOwner* owner);
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_3(const ShapeTransform* shape, const ShapeOrigin* origin);

// When both are transformed, runs the query with the shape moved into the owner's origin space.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_2(const ShapeTransform* shape, const ShapeOwner* owner)
{
    if (shape->IsTransformed() && owner->IsTransformed())
    {
        const ShapeOrigin* origin = owner->GetOrigin();
        const NiPoint3& center = GetOriginCenter(origin);
        float x = shape->translate.x - center.x;
        float y = shape->translate.y - center.y;
        float z = shape->translate.z - center.z;
        ShapeTransform local;
        local.unk00 = 0;
        local.unk02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        local.flags = 0;
        local.unk04 = shape->unk04;
        local.unk08 = shape->unk08;
        for (int i = 0; i < 9; ++i)
            local.rotate[i] = shape->rotate[i];
        local.translate.x = x;
        local.translate.y = y;
        local.translate.z = z;
        CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_3(&local, origin);
    }
    else
    {
        CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_2(shape, owner);
    }
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_2

// @f4 0x1409a5990
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_2

// @f4 0x1409a5a90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_2

// @f4 0x1409a5b90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_2

// @f4 0x1409a5c90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_2

// @f4 0x1409a5d90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_2

// @f4 0x1409a5e90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_3

// @f4 0x1409a5ea0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_3

// @f4 0x1409a5eb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_3

// @f4 0x1409a5ec0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_3

// @f4 0x1409a5ed0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_3

// @f4 0x1409a5ee0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_3

// @f4 0x1409a5ef0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_3(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_3

// @f4 0x1409a5f00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
};

struct NiMatrix3 {
    __m128 rows[3];
    NiMatrix3(const NiMatrix3& m) {
        rows[0] = m.rows[0];
        rows[1] = m.rows[1];
        rows[2] = m.rows[2];
    }
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

namespace CombatMathUtilities {
struct ShapeFlags {
    unsigned char flag0 : 1;
    unsigned char moving : 1;
    unsigned char remaining : 6;

    ShapeFlags() : flag0(0), moving(0), remaining(0) {}
};
static_assert(sizeof(ShapeFlags) == 1, "Shape flags occupy one byte");

class Shape {
public:
    unsigned short index;
    unsigned char type;
    ShapeFlags flags;

    Shape(unsigned char shapeType) : index(0), type(shapeType), flags() {}
    bool HasFlag(unsigned bit) const {
        const char packed = *reinterpret_cast<const char*>(&flags);
        return ((static_cast<unsigned>(packed) >> bit) & 1) != 0;
    }
    void SetMoving(bool enabled) { flags.moving = enabled; }
};

class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};

template<class T> class SweptShape : public Shape {
public:
    T shape;
    NiPoint3 sweep;
    SweptShape(const T& shape, const NiPoint3& sweep, bool abMoving = false);
};

template<>
inline SweptShape<SweptShape<Box> >::SweptShape(
    const SweptShape<Box>& baseShape, const NiPoint3& translation, bool abMoving)
    : Shape(CombatMathUtilities_ShapeT_uiShapeType_Box), shape(baseShape), sweep(translation)
{
    SetMoving(abMoving);
}

template<class S1, class S2> class CalculateDistanceDispatcher {
public:
    static float CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box(const Shape& arShape1, const Shape& arShape2);
};
typedef SweptShape<SweptShape<Box> > SweptBox2;
}

extern float CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_2(const CombatMathUtilities::Shape&, const CombatMathUtilities::Shape&);
extern float CombatMathUtilities_CheckIntersection_SweptShape_Box(const CombatMathUtilities::SweptBox2&, const CombatMathUtilities::SweptBox2&);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409a5f00
float CalculateDistanceDispatcher<SweptBox2, SweptBox2>::CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box(const Shape& arShape1, const Shape& arShape2)
{
    const SweptBox2& first = static_cast<const SweptBox2&>(arShape1);
    const SweptBox2& second = static_cast<const SweptBox2&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptBox2 relative(first.shape, first.sweep - second.sweep);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_2(relative, second.shape);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Box(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box

// @f4 0x1409a6050
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget30Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x30.
struct QueryTarget30
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget30Part m_part;  // 04
	NiPoint3 m_position;     // 30

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_2(QueryShape90* a_shape, QueryTarget30Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB(QueryShape90* a_shape, QueryTarget30* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB(QueryShape90* a_shape, QueryTarget30* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_2(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB

// @f4 0x1409a61a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget38Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x38.
struct QueryTarget38
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget38Part m_part;  // 04
	NiPoint3 m_position;     // 38

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_2(QueryShape90* a_shape, QueryTarget38Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule(QueryShape90* a_shape, QueryTarget38* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule(QueryShape90* a_shape, QueryTarget38* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_2(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule

// @f4 0x1409a62f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget3CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
	int m_unk34;  // 38 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x3C.
struct QueryTarget3C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget3CPart m_part;  // 04
	NiPoint3 m_position;     // 3C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_2(QueryShape90* a_shape, QueryTarget3CPart* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone(QueryShape90* a_shape, QueryTarget3C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone(QueryShape90* a_shape, QueryTarget3C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_2(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone

// @f4 0x1409a6440
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget34Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x34.
struct QueryTarget34
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget34Part m_part;  // 04
	NiPoint3 m_position;     // 34

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_2(QueryShape90* a_shape, QueryTarget34Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace(QueryShape90* a_shape, QueryTarget34* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace(QueryShape90* a_shape, QueryTarget34* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_2(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace

// @f4 0x1409a6590
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_2(QueryShape90* a_shape, QueryTarget24Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point(QueryShape90* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Point.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point(QueryShape90* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_2(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Point(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point

// @f4 0x1409a66e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_2(QueryShape90* a_shape, QueryTarget28Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Sphere(QueryShape90* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Sphere.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere(QueryShape90* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_2(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Sphere(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere

// @f4 0x1409a6830
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_2 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget20Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x20.
struct QueryTarget20
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget20Part m_part;  // 04
	NiPoint3 m_position;     // 20

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_3(QueryShape90* a_shape, QueryTarget20Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_2(QueryShape90* a_shape, QueryTarget20* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_2(QueryShape90* a_shape, QueryTarget20* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_3(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_2

// @f4 0x1409a6980
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_2 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_3(QueryShape90* a_shape, QueryTarget70Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_2(QueryShape90* a_shape, QueryTarget70* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_2(QueryShape90* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_3(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_2

// @f4 0x1409a6ad0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_2 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_3(QueryShape90* a_shape, QueryTarget28Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_2(QueryShape90* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_2(QueryShape90* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_3(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_2

// @f4 0x1409a6c20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_2 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget2CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x2C.
struct QueryTarget2C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget2CPart m_part;  // 04
	NiPoint3 m_position;     // 2C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_3(QueryShape90* a_shape, QueryTarget2CPart* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_2(QueryShape90* a_shape, QueryTarget2C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_2(QueryShape90* a_shape, QueryTarget2C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_3(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_2

// @f4 0x1409a6d70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_2 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_3(QueryShape90* a_shape, QueryTarget24Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_2(QueryShape90* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_2(QueryShape90* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_3(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_2

// @f4 0x1409a6ec0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_2 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget14Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x14.
struct QueryTarget14
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget14Part m_part;  // 04
	NiPoint3 m_position;     // 14

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_3(QueryShape90* a_shape, QueryTarget14Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_2(QueryShape90* a_shape, QueryTarget14* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_2(QueryShape90* a_shape, QueryTarget14* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_3(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_2

// @f4 0x1409a7010
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_2 {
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

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget18Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x18.
struct QueryTarget18
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget18Part m_part;  // 04
	NiPoint3 m_position;     // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere(QueryShape90* a_shape, QueryTarget18Part* a_target, QueryShape90* a_source);
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere(QueryShape90* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_2(QueryShape90* a_shape, QueryTarget18* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_2

// @f4 0x1409a7160
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_3

// @f4 0x1409a7170
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_3

// @f4 0x1409a7180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_3

// @f4 0x1409a7190
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_3

// @f4 0x1409a71a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_3

// @f4 0x1409a71b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_3

// @f4 0x1409a71c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_3(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_3

// @f4 0x1409a71d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[13];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule

// @f4 0x1409a72e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[11];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB

// @f4 0x1409a73f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box

// @f4 0x1409a7510
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[14];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone

// @f4 0x1409a7620
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[12];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace

// @f4 0x1409a7730
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point

// @f4 0x1409a7840
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Sphere(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere

// @f4 0x1409a7950
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[7];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_2

// @f4 0x1409a7a60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float head[3];
    float body[24];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_2

// @f4 0x1409a7b70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_3(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_4(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_4(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_3(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_2

// @f4 0x1409a7c80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[10];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_2

// @f4 0x1409a7d90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_2

// @f4 0x1409a7ea0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[4];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_2

// @f4 0x1409a7fb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[5];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[11];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Capsule_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Capsule_Sphere(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_2

// @f4 0x1409a80c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_3

// @f4 0x1409a80d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_3

// @f4 0x1409a80e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_4();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_4();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_3

// @f4 0x1409a80f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_3

// @f4 0x1409a8100
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_3

// @f4 0x1409a8110
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_3

// @f4 0x1409a8120
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_3(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_3

// @f4 0x1409a8130
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[14];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone

// @f4 0x1409a8250
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[11];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB

// @f4 0x1409a8370
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box

// @f4 0x1409a8490
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule {
struct ShapeHeader
{
    uint16_t tag;
    uint8_t format;
    int8_t flags;

    bool HasLocalOrigin() const
    {
        return (static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 1) & 1) ? true : false;
    }
};

struct Point3
{
    float x;
    float y;
    float z;

    Point3 operator-(const Point3& other) const
    {
        Point3 difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }
};

struct ShapePayload
{
    uint32_t group;
    uint32_t material;
    Point3 lower;
    Point3 upper;
    Point3 orientation;
    Point3 extent;
    Point3 origin;
};

struct PlacedShape
{
    ShapeHeader header;
    ShapePayload payload;
};

struct TargetPayload
{
    uint32_t geometryTag;
    Point3 lower;
    Point3 upper;
    Point3 orientation;
    Point3 extent;
    Point3 origin;
};

struct TargetShape
{
    ShapeHeader header;
    TargetPayload payload;
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;
bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule(const PlacedShape* first, const TargetShape* second);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_2(const PlacedShape* first, const TargetPayload* second);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule(const PlacedShape* first, const TargetShape* second)
{
    if (first->header.HasLocalOrigin() && second->header.HasLocalOrigin())
    {
        const TargetPayload& relativeTo = second->payload;
        const ShapePayload& source = first->payload;
        const Point3 relativeOrigin = source.origin - relativeTo.origin;
        PlacedShape local =
        {
            { 0, CombatMathUtilities_ShapeT_uiShapeType_Cone_2, 0 },
            {
                source.group, source.material,
                { source.lower.x, source.lower.y, source.lower.z },
                { source.upper.x, source.upper.y, source.upper.z },
                { source.orientation.x, source.orientation.y, source.orientation.z },
                { source.extent.x, source.extent.y, source.extent.z },
                { relativeOrigin.x, relativeOrigin.y, relativeOrigin.z }
            }
        };
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_2(&local, &relativeTo);
    }

    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule(first, second);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule

// @f4 0x1409a85b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[12];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace

// @f4 0x1409a86d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point

// @f4 0x1409a87f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Sphere(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere

// @f4 0x1409a8910
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[7];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_2

// @f4 0x1409a8a30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_2 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
float CalculateDistance(const S1& arShape1, const S2& arShape2);

template <class S1, class S2>
struct CalculateDistanceDispatcher {
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409a8a30
template <>
bool CheckIntersectionDispatcher<SweptShape<SweptShape<Cone> >, SweptShape<Box> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<SweptShape<Cone> >& s1 = static_cast<const SweptShape<SweptShape<Cone> >&>(arShape1);
    const SweptShape<Box>& s2 = static_cast<const SweptShape<Box>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<SweptShape<Cone> > rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, Box>(rel, s2.mShape);
    }
    return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, SweptShape<Box> >(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_2

// @f4 0x1409a8b50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_2

// @f4 0x1409a8c70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_2 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
float CalculateDistance(const S1& arShape1, const S2& arShape2);

template <class S1, class S2>
struct CalculateDistanceDispatcher {
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409a8c70
template <>
bool CheckIntersectionDispatcher<SweptShape<SweptShape<Cone> >, SweptShape<Cone> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<SweptShape<Cone> >& s1 = static_cast<const SweptShape<SweptShape<Cone> >&>(arShape1);
    const SweptShape<Cone>& s2 = static_cast<const SweptShape<Cone>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<SweptShape<Cone> > rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, Cone>(rel, s2.mShape);
    }
    return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, SweptShape<Cone> >(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_2

// @f4 0x1409a8d90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_2

// @f4 0x1409a8eb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[4];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_2(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_3(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_3(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_2(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_2

// @f4 0x1409a8fd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_Cone_2) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[5];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_2(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_2

// @f4 0x1409a90f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_3

// @f4 0x1409a9100
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_3

// @f4 0x1409a9110
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_3

// @f4 0x1409a9120
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_3

// @f4 0x1409a9130
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_3

// @f4 0x1409a9140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_3

// @f4 0x1409a9150
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_3(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_3

// @f4 0x1409a9160
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace

// @f4 0x1409a9260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB

// @f4 0x1409a9360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[10];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_2(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_2(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box

// @f4 0x1409a9470
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule

// @f4 0x1409a9570
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone

// @f4 0x1409a9670
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point

// @f4 0x1409a9770
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere

// @f4 0x1409a9870
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_2

// @f4 0x1409a9970
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_2

// @f4 0x1409a9a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_2

// @f4 0x1409a9b70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_2 {
struct Vec3 {
    float x;
    float y;
    float z;
};

// Transform block handed to the trail emitter: a signed flag byte at +3,
// two dwords, ten floats and a position vector at +0x34.
struct Xform {
    unsigned short m00;        // +0x00
    unsigned char m02;         // +0x02
    signed char m03;           // +0x03
    unsigned int m04;          // +0x04
    unsigned int m08;          // +0x08
    float f0c;                 // +0x0C
    float f10;                 // +0x10
    float f14;                 // +0x14
    float f18;                 // +0x18
    float f1c;                 // +0x1C
    float f20;                 // +0x20
    float f24;                 // +0x24
    float f28;                 // +0x28
    float f2c;                 // +0x2C
    float f30;                 // +0x30
    Vec3 pos;                  // +0x34

    bool IsBlended() const { return (((unsigned int)m03 >> 1) & 1) != 0; }
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_3(Xform* xform, void* other);
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_2(Xform* self, void* other);

// Steps one trail segment between two transforms: the scratch transform takes
// the header default, copies the ten floats and offsets its position by the
// parameter triple.  Non-blended inputs go straight to the plain emitter.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_2(Xform* self, float* other)
{
    if (self->IsBlended() && ((const Xform*)other)->IsBlended()) {
        ++other;
        Vec3 delta;
        delta.x = self->pos.x - other[10];
        delta.y = self->pos.y - other[11];
        delta.z = self->pos.z - other[12];

        Xform x;
        x.m00 = 0;
        x.m02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        x.m03 = 0;
        x.m04 = self->m04;
        x.m08 = self->m08;
        x.f0c = self->f0c;
        x.f10 = self->f10;
        x.f14 = self->f14;
        x.f18 = self->f18;
        x.f1c = self->f1c;
        x.f20 = self->f20;
        x.f24 = self->f24;
        x.f28 = self->f28;
        x.f2c = self->f2c;
        x.f30 = self->f30;
        x.pos = delta;

        CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_3(&x, other);
    } else {
        CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_2(self, other);
    }
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_2

// @f4 0x1409a9c70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_2

// @f4 0x1409a9d70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_2

// @f4 0x1409a9e70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2_address;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_2

// @f4 0x1409a9f70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_3

// @f4 0x1409a9f80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_3

// @f4 0x1409a9f90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_3

// @f4 0x1409a9fa0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_3

// @f4 0x1409a9fb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_3

// @f4 0x1409a9fc0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_3

// @f4 0x1409a9fd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_3(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_3

// @f4 0x1409a9fe0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point

// @f4 0x1409aa0c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB

// @f4 0x1409aa1a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Box(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Box(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box

// @f4 0x1409aa280
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule

// @f4 0x1409aa360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone

// @f4 0x1409aa440
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace

// @f4 0x1409aa520
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere

// @f4 0x1409aa600
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_2

// @f4 0x1409aa6e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_2 {
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x;
    float y;
    float z;
};

// A 48-byte location record; bit 1 of the flags byte marks a location given relative to a parent space.
struct PathLocation
{
    bool IsRelative() const { return ((uint32_t)flags >> 1) & 1; }

    uint16_t type;       // +0x00
    uint8_t space;       // +0x02
    int8_t flags;        // +0x03
    uint32_t cellID;     // +0x04
    uint32_t worldID;    // +0x08
    float data[6];       // +0x0c
    NiPoint3 position;   // +0x24
};

// The parent space a relative location is measured from.
struct PathSpace
{
    char m_pad[0x60];
    NiPoint3 origin;     // +0x60
};

struct PathSpaceOwner
{
    char m_pad[0x3];
    int8_t flags;        // +0x03
    char m_pad2[0xc];
    PathSpace space;     // +0x10

    bool IsRelative() const { return ((uint32_t)flags >> 1) & 1; }
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_3(const PathLocation* location, const PathSpace* space);
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_2(const PathLocation* location, const PathSpaceOwner* owner);

// src: reasoned name. When both sides are relative, re-expresses the location against the owner's space
// before handing it on; otherwise passes it through unchanged.
void ConvertPathLocation(const PathLocation* location, const PathSpaceOwner* owner)
{
    if (location->IsRelative() && owner->IsRelative())
    {
        NiPoint3 offset = location->position - owner->space.origin;
        PathLocation local;
        local.type = 0;
        local.space = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        local.flags = 0;
        local.cellID = location->cellID;
        local.worldID = location->worldID;
        local.data[0] = location->data[0];
        local.data[1] = location->data[1];
        local.data[2] = location->data[2];
        local.data[3] = location->data[3];
        local.data[4] = location->data[4];
        local.data[5] = location->data[5];
        local.position = offset;
        CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_3(&local, &owner->space);
    }
    else
    {
        CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_2(location, owner);
    }
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_2

// @f4 0x1409aa7c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_2

// @f4 0x1409aa8a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_2

// @f4 0x1409aa980
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_2

// @f4 0x1409aaa60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_2

// @f4 0x1409aab40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Point_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_2

// @f4 0x1409aac20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_3

// @f4 0x1409aac30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_3

// @f4 0x1409aac40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_3

// @f4 0x1409aac50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_3

// @f4 0x1409aac60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_3

// @f4 0x1409aac70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_3

// @f4 0x1409aac80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_3(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_3

// @f4 0x1409aac90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere

// @f4 0x1409aad70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB {
struct ShapeHeader {
    uint16_t kind;
    uint8_t filter;
    int8_t flags;

    bool HasLocalOrigin() const
    {
        return (static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 1) & 1) ? true : false;
    }
};

struct Point3 {
    float x, y, z;

    Point3 operator-(const Point3& other) const
    {
        Point3 difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }
};

struct SourcePayload {
    uint32_t shapeId;
    uint32_t materialId;
    float radius;
    Point3 axis;
    Point3 extent;
    Point3 origin;
};

struct SourceShape {
    ShapeHeader header;
    SourcePayload payload;
};

struct TargetPayload {
    uint32_t geometryTag;
    Point3 lower;
    Point3 upper;
    Point3 orientation;
    float extentX;
    Point3 origin;
};

struct TargetShape {
    ShapeHeader header;
    TargetPayload payload;
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
bool CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB(const SourceShape*, const TargetShape*);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_2(const SourceShape*, const TargetPayload*);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB(const SourceShape* first, const TargetShape* second)
{
    if (first->header.HasLocalOrigin() && second->header.HasLocalOrigin()) {
        const TargetPayload& relativeTo = second->payload;
        const SourcePayload& source = first->payload;
        const Point3 relativeOrigin = source.origin - relativeTo.origin;
        SourceShape local = {
            { 0, CombatMathUtilities_ShapeT_uiShapeType_Sphere_2, 0 },
            {
                source.shapeId, source.materialId, source.radius,
                { source.axis.x, source.axis.y, source.axis.z },
                { source.extent.x, source.extent.y, source.extent.z },
                { relativeOrigin.x, relativeOrigin.y, relativeOrigin.z }
            }
        };
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_2(&local, &relativeTo);
    }

    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB(first, second);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB

// @f4 0x1409aae50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box

// @f4 0x1409aaf40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule

// @f4 0x1409ab020
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone

// @f4 0x1409ab100
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace

// @f4 0x1409ab1e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point

// @f4 0x1409ab2c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_2

// @f4 0x1409ab3a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_2

// @f4 0x1409ab480
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_2

// @f4 0x1409ab560
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_2 {
struct ShapeHeader {
    uint16_t kind;
    uint8_t filter;
    int8_t flags;

    bool HasLocalOrigin() const
    {
        return (static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 1) & 1) ? true : false;
    }
};

struct Point3 {
    float x, y, z;

    Point3 operator-(const Point3& other) const
    {
        Point3 difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }
};

struct SourcePayload {
    uint32_t shapeId;
    uint32_t materialId;
    float radius;
    Point3 axis;
    Point3 extent;
    Point3 origin;
};

struct SourceShape {
    ShapeHeader header;
    SourcePayload payload;
};

struct TargetPayload {
    uint32_t geometryTag;
    Point3 lower;
    Point3 upper;
    Point3 orientation;
    Point3 origin;
};

struct TargetShape {
    ShapeHeader header;
    TargetPayload payload;
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
bool CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone_2(const SourceShape*, const TargetShape*);
bool CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone_3(const SourceShape*, const TargetPayload*);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_2(const SourceShape* first, const TargetShape* second)
{
    if (first->header.HasLocalOrigin() && second->header.HasLocalOrigin()) {
        const TargetPayload& relativeTo = second->payload;
        const SourcePayload& source = first->payload;
        const Point3 relativeOrigin = source.origin - relativeTo.origin;
        SourceShape local = {
            { 0, CombatMathUtilities_ShapeT_uiShapeType_Sphere_2, 0 },
            {
                source.shapeId, source.materialId, source.radius,
                { source.axis.x, source.axis.y, source.axis.z },
                { source.extent.x, source.extent.y, source.extent.z },
                { relativeOrigin.x, relativeOrigin.y, relativeOrigin.z }
            }
        };
        return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone_3(&local, &relativeTo);
    }

    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone_2(first, second);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_2

// @f4 0x1409ab640
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_2

// @f4 0x1409ab720
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point_3(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point_3(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_2

// @f4 0x1409ab800
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_2 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_2

// @f4 0x1409ab8e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Sphere_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_3

// @f4 0x1409ab8f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_3

// @f4 0x1409ab900
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Capsule_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_3

// @f4 0x1409ab910
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_3

// @f4 0x1409ab920
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Sphere_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_3

// @f4 0x1409ab930
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_3(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Sphere_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_3

// @f4 0x1409ab940
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_3 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_3(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_3

// @f4 0x1409ab950
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_4

// @f4 0x1409aba20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_4(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_5

// @f4 0x1409abaf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_4

// @f4 0x1409abbd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_4

// @f4 0x1409abca0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_4

// @f4 0x1409abd70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_4

// @f4 0x1409abe40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_4

// @f4 0x1409abf10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_4

// @f4 0x1409abfe0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_5

// @f4 0x1409ac0b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_5

// @f4 0x1409ac180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_5

// @f4 0x1409ac250
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_5

// @f4 0x1409ac320
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_5

// @f4 0x1409ac3f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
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
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_AABB;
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
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_AABB_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_5

// @f4 0x1409ac4c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_6

// @f4 0x1409ac4d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Box_6

// @f4 0x1409ac4e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Capsule_6

// @f4 0x1409ac4f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Cone_6

// @f4 0x1409ac500
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_HalfSpace_6

// @f4 0x1409ac510
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Point_6
