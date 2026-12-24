// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <type_traits>
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409974c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_147 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_7();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_147(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_7();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_147

// @f4 0x1409974d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_148 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409974d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409974d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409974d0_Vec3 pos;
};

struct _1409974d0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409974d0_Vec3 pos;
};

struct _1409974d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409974d0_InnerA inner;
};

struct _1409974d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409974d0_InnerB inner;
};

struct _1409974d0_Query {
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
    _1409974d0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_148(_1409974d0_Query* q, const _1409974d0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_135(const _1409974d0_ShapeA* a, const _1409974d0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409974d0_ShapeA* a, const _1409974d0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409974d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409974d0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_148(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_135(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_148

// @f4 0x1409975a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_149 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409975a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409975a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409975a0_Vec3 pos;
};

struct _1409975a0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409975a0_Vec3 pos;
};

struct _1409975a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409975a0_InnerA inner;
};

struct _1409975a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409975a0_InnerB inner;
};

struct _1409975a0_Query {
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
    _1409975a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_148(_1409975a0_Query* q, const _1409975a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_136(const _1409975a0_ShapeA* a, const _1409975a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409975a0_ShapeA* a, const _1409975a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409975a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409975a0_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_148(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_136(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_149

// @f4 0x140997670
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_150 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997670_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997670_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997670_Vec3 pos;
};

struct _140997670_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _140997670_Vec3 pos;
};

struct _140997670_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997670_InnerA inner;
};

struct _140997670_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140997670_InnerB inner;
};

struct _140997670_Query {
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
    _140997670_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_156(_140997670_Query* q, const _140997670_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_137(const _140997670_ShapeA* a, const _140997670_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997670_ShapeA* a, const _140997670_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997670_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997670_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_156(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_137(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_150

// @f4 0x140997750
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_151 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997750_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997750_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997750_Vec3 pos;
};

struct _140997750_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _140997750_Vec3 pos;
};

struct _140997750_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997750_InnerA inner;
};

struct _140997750_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997750_InnerB inner;
};

struct _140997750_Query {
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
    _140997750_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_157(_140997750_Query* q, const _140997750_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_138(const _140997750_ShapeA* a, const _140997750_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997750_ShapeA* a, const _140997750_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997750_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997750_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_157(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_138(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_151

// @f4 0x140997820
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_152 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997820_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997820_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997820_Vec3 pos;
};

struct _140997820_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _140997820_Vec3 pos;
};

struct _140997820_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997820_InnerA inner;
};

struct _140997820_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997820_InnerB inner;
};

struct _140997820_Query {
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
    _140997820_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_158(_140997820_Query* q, const _140997820_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_139(const _140997820_ShapeA* a, const _140997820_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997820_ShapeA* a, const _140997820_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997820_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997820_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_158(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_139(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_152

// @f4 0x1409978f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_153 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
};

struct SweptAabbShape
{
    uint16_t unk00;    // 00
    uint8_t shapeType; // 02
    int8_t flags;      // 03
    uint32_t unk04;    // 04
    float unk08;       // 08
    float unk0C;       // 0C
    float unk10;       // 10
    float unk14;       // 14
    float unk18;       // 18
    float unk1C;       // 1C
    NiPoint3 center;   // 20

    // Copies the box of another shape with a new center; the copy gets a fresh header.
    SweptAabbShape(const SweptAabbShape& source, const NiPoint3& newCenter)
        : unk00(0), shapeType(CombatMathUtilities_ShapeT_uiShapeType_7), flags(0), unk04(source.unk04), unk08(source.unk08), unk0C(source.unk0C),
          unk10(source.unk10), unk14(source.unk14), unk18(source.unk18), unk1C(source.unk1C), center(newCenter)
    {
    }

    bool IsSwept() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

struct SweptShape
{
    uint16_t unk00;        // 00
    uint8_t shapeType;     // 02
    int8_t flags;          // 03
    SweptAabbShape inner;  // 04
    NiPoint3 offset;       // 30
};

struct DualSweptShape
{
    uint16_t unk00;     // 00
    uint8_t shapeType;  // 02
    int8_t flags;       // 03
    SweptShape inner;   // 04

    bool IsSwept() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_159(const SweptAabbShape* shape, const SweptShape* swept);
float CombatMathUtilities_CalculateDistance_CombatMathUtilities_140(const SweptAabbShape* shape, const DualSweptShape* swept);

// When both shapes are swept, moves the box by the inner sweep offset and tests it against the inner swept shape;
// otherwise runs the general solver.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_153(const SweptAabbShape* shape, const DualSweptShape* swept)
{
    if (shape->IsSwept() && swept->IsSwept())
    {
        SweptAabbShape moved(*shape, shape->center - swept->inner.offset);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_159(&moved, &swept->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_140(shape, swept);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_153

// @f4 0x1409979c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_154 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
};

// Default option byte for newly built query shapes.
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

// Common header of every query shape.
struct ShapeHeader {
    uint16_t kind;    // 00
    uint8_t options;  // 02
    int8_t flags;     // 03

    bool HasLocalTransform() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

// Box-like query shape: id, axis, extents and centre.
struct ShapeQuery {
    ShapeHeader header;  // 00
    uint32_t id;         // 04
    float axisX;         // 08
    float axisY;         // 0C
    float axisZ;         // 10
    float extentX;       // 14
    float extentY;       // 18
    float extentZ;       // 1C
    NiPoint3 position;   // 20

    ShapeQuery() {}

    // Copies the shape's id, axis and extents with a new centre and a fresh header.
    ShapeQuery(const ShapeQuery& source, const NiPoint3& centre)
    {
        header.flags = 0;
        header.kind = 0;
        header.options = CombatMathUtilities_ShapeT_uiShapeType_7;
        id = source.id;
        axisX = source.axisX;
        axisY = source.axisY;
        axisZ = source.axisZ;
        extentX = source.extentX;
        extentY = source.extentY;
        extentZ = source.extentZ;
        position = centre;
    }
};

// Shape that carries its own local query shape.
struct TransformedShape {
    ShapeHeader header;     // 00
    ShapeQuery localShape;  // 04
};

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_160(const ShapeQuery* shape, const ShapeQuery* other);
bool CombatMathUtilities_CalculateDistance_CombatMathUtilities_141(const ShapeQuery* shape, const TransformedShape* other);

// Moves the shape into the other shape's local frame before testing them.
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_154(const ShapeQuery* shape, const TransformedShape* other)
{
    if (shape->header.HasLocalTransform() && other->header.HasLocalTransform()) {
        const ShapeQuery& local = other->localShape;
        ShapeQuery relative(*shape, shape->position - local.position);
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_160(&relative, &local);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_141(shape, other);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_154

// @f4 0x140997a90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_155 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997a90_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997a90_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997a90_Vec3 pos;
};

struct _140997a90_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140997a90_Vec3 pos;
};

struct _140997a90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997a90_InnerA inner;
};

struct _140997a90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997a90_InnerB inner;
};

struct _140997a90_Query {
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
    _140997a90_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_161(_140997a90_Query* q, const _140997a90_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_142(const _140997a90_ShapeA* a, const _140997a90_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997a90_ShapeA* a, const _140997a90_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997a90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997a90_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_161(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_142(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_155

// @f4 0x140997b60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_156 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997b60_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997b60_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997b60_Vec3 pos;
};

struct _140997b60_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _140997b60_Vec3 pos;
};

struct _140997b60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997b60_InnerA inner;
};

struct _140997b60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140997b60_InnerB inner;
};

struct _140997b60_Query {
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
    _140997b60_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_149(_140997b60_Query* q, const _140997b60_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_143(const _140997b60_ShapeA* a, const _140997b60_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997b60_ShapeA* a, const _140997b60_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997b60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997b60_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_149(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_143(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_156

// @f4 0x140997c30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_157 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997c30_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997c30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997c30_Vec3 pos;
};

struct _140997c30_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140997c30_Vec3 pos;
};

struct _140997c30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997c30_InnerA inner;
};

struct _140997c30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997c30_InnerB inner;
};

struct _140997c30_Query {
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
    _140997c30_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_150(_140997c30_Query* q, const _140997c30_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_144(const _140997c30_ShapeA* a, const _140997c30_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997c30_ShapeA* a, const _140997c30_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997c30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997c30_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_150(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_144(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_157

// @f4 0x140997d00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_158 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997d00_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997d00_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997d00_Vec3 pos;
};

struct _140997d00_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140997d00_Vec3 pos;
};

struct _140997d00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997d00_InnerA inner;
};

struct _140997d00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997d00_InnerB inner;
};

struct _140997d00_Query {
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
    _140997d00_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_151(_140997d00_Query* q, const _140997d00_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_145(const _140997d00_ShapeA* a, const _140997d00_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997d00_ShapeA* a, const _140997d00_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997d00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997d00_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_151(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_145(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_158

// @f4 0x140997dd0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_159 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997dd0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997dd0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997dd0_Vec3 pos;
};

struct _140997dd0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140997dd0_Vec3 pos;
};

struct _140997dd0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997dd0_InnerA inner;
};

struct _140997dd0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997dd0_InnerB inner;
};

struct _140997dd0_Query {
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
    _140997dd0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_152(_140997dd0_Query* q, const _140997dd0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_146(const _140997dd0_ShapeA* a, const _140997dd0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997dd0_ShapeA* a, const _140997dd0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997dd0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997dd0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_152(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_146(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_159

// @f4 0x140997ea0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_160 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997ea0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997ea0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997ea0_Vec3 pos;
};

struct _140997ea0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _140997ea0_Vec3 pos;
};

struct _140997ea0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997ea0_InnerA inner;
};

struct _140997ea0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997ea0_InnerB inner;
};

struct _140997ea0_Query {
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
    _140997ea0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_153(_140997ea0_Query* q, const _140997ea0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_147(const _140997ea0_ShapeA* a, const _140997ea0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997ea0_ShapeA* a, const _140997ea0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997ea0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997ea0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_153(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_147(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_160

// @f4 0x140997f70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_161 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _140997f70_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997f70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997f70_Vec3 pos;
};

struct _140997f70_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _140997f70_Vec3 pos;
};

struct _140997f70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997f70_InnerA inner;
};

struct _140997f70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997f70_InnerB inner;
};

struct _140997f70_Query {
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
    _140997f70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_8(_140997f70_Query* q, const _140997f70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_8(const _140997f70_ShapeA* a, const _140997f70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140997f70_ShapeA* a, const _140997f70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997f70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997f70_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_8(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_8(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_161

// @f4 0x140999000
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_190 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999000_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999000_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999000_Vec3 pos;
};

struct _140999000_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140999000_Vec3 pos;
};

struct _140999000_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999000_InnerA inner;
};

struct _140999000_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999000_InnerB inner;
};

struct _140999000_Query {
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
    _140999000_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities(_140999000_Query* q, const _140999000_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_172(const _140999000_ShapeA* a, const _140999000_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999000_ShapeA* a, const _140999000_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999000_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999000_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_172(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_190

// @f4 0x1409990f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_191 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _1409990f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409990f0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409990f0_Vec3 pos;
};

struct _1409990f0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409990f0_Vec3 pos;
};

struct _1409990f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409990f0_InnerA inner;
};

struct _1409990f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409990f0_InnerB inner;
};

struct _1409990f0_Query {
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
    _1409990f0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_198(_1409990f0_Query* q, const _1409990f0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_173(const _1409990f0_ShapeA* a, const _1409990f0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409990f0_ShapeA* a, const _1409990f0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409990f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409990f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_198(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_173(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_191

// @f4 0x1409991e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_192 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _1409991e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409991e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409991e0_Vec3 pos;
};

struct _1409991e0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409991e0_Vec3 pos;
};

struct _1409991e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409991e0_InnerA inner;
};

struct _1409991e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409991e0_InnerB inner;
};

struct _1409991e0_Query {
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
    _1409991e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_199(_1409991e0_Query* q, const _1409991e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_174(const _1409991e0_ShapeA* a, const _1409991e0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409991e0_ShapeA* a, const _1409991e0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409991e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409991e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_199(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_174(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_192

// @f4 0x1409992d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_193 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _1409992d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409992d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409992d0_Vec3 pos;
};

struct _1409992d0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409992d0_Vec3 pos;
};

struct _1409992d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409992d0_InnerA inner;
};

struct _1409992d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409992d0_InnerB inner;
};

struct _1409992d0_Query {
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
    _1409992d0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_190(_1409992d0_Query* q, const _1409992d0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_175(const _1409992d0_ShapeA* a, const _1409992d0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409992d0_ShapeA* a, const _1409992d0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409992d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409992d0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_190(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_175(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_193

// @f4 0x1409993c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_194 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _1409993c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409993c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409993c0_Vec3 pos;
};

struct _1409993c0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409993c0_Vec3 pos;
};

struct _1409993c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409993c0_InnerA inner;
};

struct _1409993c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409993c0_InnerB inner;
};

struct _1409993c0_Query {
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
    _1409993c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_200(_1409993c0_Query* q, const _1409993c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_176(const _1409993c0_ShapeA* a, const _1409993c0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409993c0_ShapeA* a, const _1409993c0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409993c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409993c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_200(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_176(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_194

// @f4 0x1409994b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_195 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _1409994b0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409994b0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409994b0_Vec3 pos;
};

struct _1409994b0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409994b0_Vec3 pos;
};

struct _1409994b0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409994b0_InnerA inner;
};

struct _1409994b0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409994b0_InnerB inner;
};

struct _1409994b0_Query {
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
    _1409994b0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_201(_1409994b0_Query* q, const _1409994b0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_177(const _1409994b0_ShapeA* a, const _1409994b0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409994b0_ShapeA* a, const _1409994b0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409994b0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409994b0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_201(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_177(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_195

// @f4 0x1409995a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_196 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _1409995a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409995a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409995a0_Vec3 pos;
};

struct _1409995a0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409995a0_Vec3 pos;
};

struct _1409995a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409995a0_InnerA inner;
};

struct _1409995a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409995a0_InnerB inner;
};

struct _1409995a0_Query {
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
    _1409995a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_202(_1409995a0_Query* q, const _1409995a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_178(const _1409995a0_ShapeA* a, const _1409995a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409995a0_ShapeA* a, const _1409995a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409995a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409995a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_202(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_178(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_196

// @f4 0x140999690
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_197 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999690_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999690_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999690_Vec3 pos;
};

struct _140999690_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140999690_Vec3 pos;
};

struct _140999690_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999690_InnerA inner;
};

struct _140999690_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999690_InnerB inner;
};

struct _140999690_Query {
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
    _140999690_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_203(_140999690_Query* q, const _140999690_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_179(const _140999690_ShapeA* a, const _140999690_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999690_ShapeA* a, const _140999690_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999690_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999690_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_203(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_179(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_197

// @f4 0x140999780
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_198 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999780_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999780_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999780_Vec3 pos;
};

struct _140999780_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _140999780_Vec3 pos;
};

struct _140999780_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999780_InnerA inner;
};

struct _140999780_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999780_InnerB inner;
};

struct _140999780_Query {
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
    _140999780_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_185(_140999780_Query* q, const _140999780_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_180(const _140999780_ShapeA* a, const _140999780_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999780_ShapeA* a, const _140999780_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999780_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999780_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_185(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_180(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_198

// @f4 0x140999870
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_199 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999870_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999870_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999870_Vec3 pos;
};

struct _140999870_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _140999870_Vec3 pos;
};

struct _140999870_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999870_InnerA inner;
};

struct _140999870_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140999870_InnerB inner;
};

struct _140999870_Query {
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
    _140999870_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_186(_140999870_Query* q, const _140999870_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_181(const _140999870_ShapeA* a, const _140999870_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999870_ShapeA* a, const _140999870_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999870_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999870_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_186(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_181(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_199

// @f4 0x140999960
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_200 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999960_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999960_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999960_Vec3 pos;
};

struct _140999960_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140999960_Vec3 pos;
};

struct _140999960_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999960_InnerA inner;
};

struct _140999960_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999960_InnerB inner;
};

struct _140999960_Query {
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
    _140999960_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_187(_140999960_Query* q, const _140999960_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_182(const _140999960_ShapeA* a, const _140999960_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999960_ShapeA* a, const _140999960_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999960_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999960_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_187(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_182(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_200

// @f4 0x140999a50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_201 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999a50_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999a50_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999a50_Vec3 pos;
};

struct _140999a50_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140999a50_Vec3 pos;
};

struct _140999a50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999a50_InnerA inner;
};

struct _140999a50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999a50_InnerB inner;
};

struct _140999a50_Query {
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
    _140999a50_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_188(_140999a50_Query* q, const _140999a50_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_183(const _140999a50_ShapeA* a, const _140999a50_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999a50_ShapeA* a, const _140999a50_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999a50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999a50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_188(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_183(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_201

// @f4 0x140999b40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_202 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999b40_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999b40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999b40_Vec3 pos;
};

struct _140999b40_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _140999b40_Vec3 pos;
};

struct _140999b40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999b40_InnerA inner;
};

struct _140999b40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999b40_InnerB inner;
};

struct _140999b40_Query {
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
    _140999b40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_189(_140999b40_Query* q, const _140999b40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_184(const _140999b40_ShapeA* a, const _140999b40_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999b40_ShapeA* a, const _140999b40_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999b40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999b40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_189(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_184(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_202

// @f4 0x140999c30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_203 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct _140999c30_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999c30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999c30_Vec3 pos;
};

struct _140999c30_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _140999c30_Vec3 pos;
};

struct _140999c30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999c30_InnerA inner;
};

struct _140999c30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999c30_InnerB inner;
};

struct _140999c30_Query {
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
    _140999c30_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_10(_140999c30_Query* q, const _140999c30_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_10(const _140999c30_ShapeA* a, const _140999c30_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999c30_ShapeA* a, const _140999c30_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999c30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999c30_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_5;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_10(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_10(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_203

// @f4 0x140999d20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_204 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_185();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_204(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_185();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_204

// @f4 0x140999d30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_205 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_186();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_205(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_186();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_205

// @f4 0x140999d40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_206 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_206(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_206

// @f4 0x140999d50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_207 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_187();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_207(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_187();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_207

// @f4 0x140999d60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_208 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_188();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_208(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_188();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_208

// @f4 0x140999d70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_209 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_189();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_209(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_189();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_209

// @f4 0x140999d80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_210 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_10();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_210(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_10();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_210

// @f4 0x140999d90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_211 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _140999d90_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999d90_InnerA {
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
    _140999d90_Vec3 pos;
};

struct _140999d90_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140999d90_Vec3 pos;
};

struct _140999d90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999d90_InnerA inner;
};

struct _140999d90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999d90_InnerB inner;
};

struct _140999d90_Query {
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
    _140999d90_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_206(_140999d90_Query* q, const _140999d90_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_190(const _140999d90_ShapeA* a, const _140999d90_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999d90_ShapeA* a, const _140999d90_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999d90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999d90_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_206(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_190(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_211

// @f4 0x140999e80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_212 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _140999e80_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999e80_InnerA {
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
    _140999e80_Vec3 pos;
};

struct _140999e80_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _140999e80_Vec3 pos;
};

struct _140999e80_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999e80_InnerA inner;
};

struct _140999e80_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999e80_InnerB inner;
};

struct _140999e80_Query {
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
    _140999e80_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_219(_140999e80_Query* q, const _140999e80_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_191(const _140999e80_ShapeA* a, const _140999e80_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999e80_ShapeA* a, const _140999e80_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999e80_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999e80_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_219(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_191(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_212

// @f4 0x140999f70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_213 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _140999f70_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999f70_InnerA {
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
    _140999f70_Vec3 pos;
};

struct _140999f70_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _140999f70_Vec3 pos;
};

struct _140999f70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999f70_InnerA inner;
};

struct _140999f70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140999f70_InnerB inner;
};

struct _140999f70_Query {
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
    _140999f70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_220(_140999f70_Query* q, const _140999f70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_192(const _140999f70_ShapeA* a, const _140999f70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _140999f70_ShapeA* a, const _140999f70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999f70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999f70_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_220(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_192(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_213

// @f4 0x14099a070
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_214 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a070_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a070_InnerA {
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
    _14099a070_Vec3 pos;
};

struct _14099a070_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099a070_Vec3 pos;
};

struct _14099a070_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a070_InnerA inner;
};

struct _14099a070_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a070_InnerB inner;
};

struct _14099a070_Query {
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
    _14099a070_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_221(_14099a070_Query* q, const _14099a070_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_193(const _14099a070_ShapeA* a, const _14099a070_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a070_ShapeA* a, const _14099a070_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a070_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a070_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_221(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_193(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_214

// @f4 0x14099a160
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_215 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a160_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a160_InnerA {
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
    _14099a160_Vec3 pos;
};

struct _14099a160_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099a160_Vec3 pos;
};

struct _14099a160_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a160_InnerA inner;
};

struct _14099a160_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a160_InnerB inner;
};

struct _14099a160_Query {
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
    _14099a160_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_211(_14099a160_Query* q, const _14099a160_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_194(const _14099a160_ShapeA* a, const _14099a160_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a160_ShapeA* a, const _14099a160_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a160_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a160_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_211(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_194(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_215

// @f4 0x14099a250
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_216 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a250_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a250_InnerA {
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
    _14099a250_Vec3 pos;
};

struct _14099a250_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099a250_Vec3 pos;
};

struct _14099a250_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a250_InnerA inner;
};

struct _14099a250_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a250_InnerB inner;
};

struct _14099a250_Query {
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
    _14099a250_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_222(_14099a250_Query* q, const _14099a250_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_195(const _14099a250_ShapeA* a, const _14099a250_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a250_ShapeA* a, const _14099a250_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a250_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a250_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_222(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_195(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_216

// @f4 0x14099a340
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_217 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a340_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a340_InnerA {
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
    _14099a340_Vec3 pos;
};

struct _14099a340_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099a340_Vec3 pos;
};

struct _14099a340_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a340_InnerA inner;
};

struct _14099a340_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a340_InnerB inner;
};

struct _14099a340_Query {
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
    _14099a340_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_223(_14099a340_Query* q, const _14099a340_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_196(const _14099a340_ShapeA* a, const _14099a340_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a340_ShapeA* a, const _14099a340_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a340_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a340_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_223(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_196(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_217

// @f4 0x14099a430
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_218 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a430_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a430_InnerA {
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
    _14099a430_Vec3 pos;
};

struct _14099a430_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099a430_Vec3 pos;
};

struct _14099a430_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a430_InnerA inner;
};

struct _14099a430_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a430_InnerB inner;
};

struct _14099a430_Query {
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
    _14099a430_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_224(_14099a430_Query* q, const _14099a430_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_197(const _14099a430_ShapeA* a, const _14099a430_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a430_ShapeA* a, const _14099a430_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a430_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a430_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_224(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_197(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_218

// @f4 0x14099a520
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_219 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a520_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a520_InnerA {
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
    _14099a520_Vec3 pos;
};

struct _14099a520_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _14099a520_Vec3 pos;
};

struct _14099a520_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a520_InnerA inner;
};

struct _14099a520_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a520_InnerB inner;
};

struct _14099a520_Query {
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
    _14099a520_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_203(_14099a520_Query* q, const _14099a520_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_198(const _14099a520_ShapeA* a, const _14099a520_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a520_ShapeA* a, const _14099a520_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a520_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a520_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_203(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_198(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_219

// @f4 0x14099a610
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_220 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a610_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a610_InnerA {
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
    _14099a610_Vec3 pos;
};

struct _14099a610_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _14099a610_Vec3 pos;
};

struct _14099a610_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a610_InnerA inner;
};

struct _14099a610_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099a610_InnerB inner;
};

struct _14099a610_Query {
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
    _14099a610_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_204(_14099a610_Query* q, const _14099a610_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_199(const _14099a610_ShapeA* a, const _14099a610_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a610_ShapeA* a, const _14099a610_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a610_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a610_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_204(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_199(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_220

// @f4 0x14099a700
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_221 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a700_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a700_InnerA {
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
    _14099a700_Vec3 pos;
};

struct _14099a700_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099a700_Vec3 pos;
};

struct _14099a700_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a700_InnerA inner;
};

struct _14099a700_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a700_InnerB inner;
};

struct _14099a700_Query {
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
    _14099a700_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_205(_14099a700_Query* q, const _14099a700_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_200(const _14099a700_ShapeA* a, const _14099a700_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a700_ShapeA* a, const _14099a700_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a700_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a700_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_205(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_200(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_221

// @f4 0x14099a7f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_222 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a7f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a7f0_InnerA {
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
    _14099a7f0_Vec3 pos;
};

struct _14099a7f0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099a7f0_Vec3 pos;
};

struct _14099a7f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a7f0_InnerA inner;
};

struct _14099a7f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a7f0_InnerB inner;
};

struct _14099a7f0_Query {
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
    _14099a7f0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_207(_14099a7f0_Query* q, const _14099a7f0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_201(const _14099a7f0_ShapeA* a, const _14099a7f0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a7f0_ShapeA* a, const _14099a7f0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a7f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a7f0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_207(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_201(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_222

// @f4 0x14099a8e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_223 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _14099a8e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a8e0_InnerA {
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
    _14099a8e0_Vec3 pos;
};

struct _14099a8e0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _14099a8e0_Vec3 pos;
};

struct _14099a8e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a8e0_InnerA inner;
};

struct _14099a8e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a8e0_InnerB inner;
};

struct _14099a8e0_Query {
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
    _14099a8e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_208(_14099a8e0_Query* q, const _14099a8e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_202(const _14099a8e0_ShapeA* a, const _14099a8e0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099a8e0_ShapeA* a, const _14099a8e0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a8e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a8e0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_208(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_202(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_223

// @f4 0x14099a9d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_224 {
// A collision primitive: a 4-byte header (the type byte comes from a per-class static) and the shape data.
struct PrimitiveHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    char flags;      // 03 (bit 1: oriented)

    bool IsOriented() const { return (((uint32_t)flags >> 1) & 1) != 0; }
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;  // type byte of this primitive class

struct OrientedBoxPrimitive {
    PrimitiveHeader header;  // 00
    uint32_t data;           // 04
    float rotation[9];       // 08
    NiPoint3 center;         // 2C
};

struct OtherPrimitiveShape {
    char unk00[0x14];
    NiPoint3 center;  // 14
};

struct OtherPrimitive {
    PrimitiveHeader header;     // 00
    OtherPrimitiveShape shape;  // 04
};

bool CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_11(const OrientedBoxPrimitive* box, const OtherPrimitiveShape* shape);
bool CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_11(const OrientedBoxPrimitive* box, const OtherPrimitive* other);

// src: reasoned; no name is known, so the placeholder stays.
// When both primitives are oriented, tests them with the box moved into the other one's frame (centre relative to it).
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_224(const OrientedBoxPrimitive* box, const OtherPrimitive* other)
{
    if (box->header.IsOriented() && other->header.IsOriented()) {
        NiPoint3 offset;
        offset.x = box->center.x - other->shape.center.x;
        offset.y = box->center.y - other->shape.center.y;
        offset.z = box->center.z - other->shape.center.z;
        OrientedBoxPrimitive local;
        local.header.flags = 0;
        local.header.unk00 = 0;
        local.header.type = CombatMathUtilities_ShapeT_uiShapeType_2;
        local.data = box->data;
        local.rotation[0] = box->rotation[0];
        local.rotation[1] = box->rotation[1];
        local.rotation[2] = box->rotation[2];
        local.rotation[3] = box->rotation[3];
        local.rotation[4] = box->rotation[4];
        local.rotation[5] = box->rotation[5];
        local.rotation[6] = box->rotation[6];
        local.rotation[7] = box->rotation[7];
        local.rotation[8] = box->rotation[8];
        local.center.x = offset.x;
        local.center.y = offset.y;
        local.center.z = offset.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_11(&local, &other->shape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_11(box, other);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_224

// @f4 0x14099aac0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_225 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_203();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_225(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_203();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_225

// @f4 0x14099aad0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_226 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_204();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_226(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_204();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_226

// @f4 0x14099aae0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_227 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_205();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_227(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_205();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_227

// @f4 0x14099aaf0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_228 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_206();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_228(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_206();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_228

// @f4 0x14099ab00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_229 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_207();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_229(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_207();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_229

// @f4 0x14099ab10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_230 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_208();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_230(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_208();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_230

// @f4 0x14099ab20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_231 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_11();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_231(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_11();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_231

// @f4 0x14099ab30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_232 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099ab30_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ab30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099ab30_Vec3 pos;
};

struct _14099ab30_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099ab30_Vec3 pos;
};

struct _14099ab30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ab30_InnerA inner;
};

struct _14099ab30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ab30_InnerB inner;
};

struct _14099ab30_Query {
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
    _14099ab30_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_226(_14099ab30_Query* q, const _14099ab30_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_209(const _14099ab30_ShapeA* a, const _14099ab30_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099ab30_ShapeA* a, const _14099ab30_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099ab30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ab30_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_226(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_209(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_232

// @f4 0x14099ac10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_233 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099ac10_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ac10_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099ac10_Vec3 pos;
};

struct _14099ac10_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _14099ac10_Vec3 pos;
};

struct _14099ac10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ac10_InnerA inner;
};

struct _14099ac10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ac10_InnerB inner;
};

struct _14099ac10_Query {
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
    _14099ac10_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_240(_14099ac10_Query* q, const _14099ac10_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_210(const _14099ac10_ShapeA* a, const _14099ac10_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099ac10_ShapeA* a, const _14099ac10_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099ac10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ac10_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_240(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_210(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_233

// @f4 0x14099acf0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_234 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099acf0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099acf0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099acf0_Vec3 pos;
};

struct _14099acf0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _14099acf0_Vec3 pos;
};

struct _14099acf0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099acf0_InnerA inner;
};

struct _14099acf0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099acf0_InnerB inner;
};

struct _14099acf0_Query {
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
    _14099acf0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_241(_14099acf0_Query* q, const _14099acf0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_211(const _14099acf0_ShapeA* a, const _14099acf0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099acf0_ShapeA* a, const _14099acf0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099acf0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099acf0_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_241(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_211(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_234

// @f4 0x14099add0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_235 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099add0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099add0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099add0_Vec3 pos;
};

struct _14099add0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099add0_Vec3 pos;
};

struct _14099add0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099add0_InnerA inner;
};

struct _14099add0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099add0_InnerB inner;
};

struct _14099add0_Query {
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
    _14099add0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_242(_14099add0_Query* q, const _14099add0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_212(const _14099add0_ShapeA* a, const _14099add0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099add0_ShapeA* a, const _14099add0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099add0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099add0_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_242(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_212(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_235

// @f4 0x14099aeb0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_236 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099aeb0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099aeb0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099aeb0_Vec3 pos;
};

struct _14099aeb0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099aeb0_Vec3 pos;
};

struct _14099aeb0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099aeb0_InnerA inner;
};

struct _14099aeb0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099aeb0_InnerB inner;
};

struct _14099aeb0_Query {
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
    _14099aeb0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_243(_14099aeb0_Query* q, const _14099aeb0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_213(const _14099aeb0_ShapeA* a, const _14099aeb0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099aeb0_ShapeA* a, const _14099aeb0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099aeb0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099aeb0_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_243(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_213(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_236

// @f4 0x14099af90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_237 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099af90_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099af90_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099af90_Vec3 pos;
};

struct _14099af90_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099af90_Vec3 pos;
};

struct _14099af90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099af90_InnerA inner;
};

struct _14099af90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099af90_InnerB inner;
};

struct _14099af90_Query {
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
    _14099af90_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_232(_14099af90_Query* q, const _14099af90_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_214(const _14099af90_ShapeA* a, const _14099af90_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099af90_ShapeA* a, const _14099af90_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099af90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099af90_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_232(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_214(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_237

// @f4 0x14099b070
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_238 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b070_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b070_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b070_Vec3 pos;
};

struct _14099b070_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099b070_Vec3 pos;
};

struct _14099b070_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b070_InnerA inner;
};

struct _14099b070_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b070_InnerB inner;
};

struct _14099b070_Query {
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
    _14099b070_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_244(_14099b070_Query* q, const _14099b070_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_215(const _14099b070_ShapeA* a, const _14099b070_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b070_ShapeA* a, const _14099b070_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b070_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b070_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_244(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_215(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_238

// @f4 0x14099b150
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_239 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b150_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b150_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b150_Vec3 pos;
};

struct _14099b150_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099b150_Vec3 pos;
};

struct _14099b150_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b150_InnerA inner;
};

struct _14099b150_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b150_InnerB inner;
};

struct _14099b150_Query {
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
    _14099b150_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_245(_14099b150_Query* q, const _14099b150_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_216(const _14099b150_ShapeA* a, const _14099b150_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b150_ShapeA* a, const _14099b150_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b150_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b150_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_245(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_216(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_239

// @f4 0x14099b230
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_240 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b230_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b230_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b230_Vec3 pos;
};

struct _14099b230_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _14099b230_Vec3 pos;
};

struct _14099b230_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b230_InnerA inner;
};

struct _14099b230_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b230_InnerB inner;
};

struct _14099b230_Query {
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
    _14099b230_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_222(_14099b230_Query* q, const _14099b230_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_217(const _14099b230_ShapeA* a, const _14099b230_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b230_ShapeA* a, const _14099b230_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b230_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b230_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_222(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_217(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_240

// @f4 0x14099b310
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_241 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b310_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b310_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b310_Vec3 pos;
};

struct _14099b310_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _14099b310_Vec3 pos;
};

struct _14099b310_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b310_InnerA inner;
};

struct _14099b310_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099b310_InnerB inner;
};

struct _14099b310_Query {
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
    _14099b310_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_223(_14099b310_Query* q, const _14099b310_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_218(const _14099b310_ShapeA* a, const _14099b310_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b310_ShapeA* a, const _14099b310_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b310_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b310_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_223(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_218(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_241

// @f4 0x14099b3f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_242 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b3f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b3f0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b3f0_Vec3 pos;
};

struct _14099b3f0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099b3f0_Vec3 pos;
};

struct _14099b3f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b3f0_InnerA inner;
};

struct _14099b3f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b3f0_InnerB inner;
};

struct _14099b3f0_Query {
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
    _14099b3f0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_224(_14099b3f0_Query* q, const _14099b3f0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_219(const _14099b3f0_ShapeA* a, const _14099b3f0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b3f0_ShapeA* a, const _14099b3f0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b3f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b3f0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_224(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_219(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_242

// @f4 0x14099b4d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_243 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b4d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b4d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b4d0_Vec3 pos;
};

struct _14099b4d0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _14099b4d0_Vec3 pos;
};

struct _14099b4d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b4d0_InnerA inner;
};

struct _14099b4d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b4d0_InnerB inner;
};

struct _14099b4d0_Query {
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
    _14099b4d0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_225(_14099b4d0_Query* q, const _14099b4d0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_220(const _14099b4d0_ShapeA* a, const _14099b4d0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b4d0_ShapeA* a, const _14099b4d0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b4d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b4d0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_225(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_220(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_243

// @f4 0x14099b5b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_244 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b5b0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b5b0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b5b0_Vec3 pos;
};

struct _14099b5b0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _14099b5b0_Vec3 pos;
};

struct _14099b5b0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b5b0_InnerA inner;
};

struct _14099b5b0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b5b0_InnerB inner;
};

struct _14099b5b0_Query {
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
    _14099b5b0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_227(_14099b5b0_Query* q, const _14099b5b0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_221(const _14099b5b0_ShapeA* a, const _14099b5b0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b5b0_ShapeA* a, const _14099b5b0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b5b0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b5b0_Query q;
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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_227(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_221(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_244

// @f4 0x14099b690
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_245 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _14099b690_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b690_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b690_Vec3 pos;
};

struct _14099b690_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _14099b690_Vec3 pos;
};

struct _14099b690_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b690_InnerA inner;
};

struct _14099b690_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b690_InnerB inner;
};

struct _14099b690_Query {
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
    _14099b690_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_12(_14099b690_Query* q, const _14099b690_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_12(const _14099b690_ShapeA* a, const _14099b690_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b690_ShapeA* a, const _14099b690_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b690_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b690_Query q;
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
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_12(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_12(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_245

// @f4 0x14099b770
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_246 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_222();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_246(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_222();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_246

// @f4 0x14099b780
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_247 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_223();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_247(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_223();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_247

// @f4 0x14099b790
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_248 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_224();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_248(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_224();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_248

// @f4 0x14099b7a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_249 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_225();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_249(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_225();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_249

// @f4 0x14099b7b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_250 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_226();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_250(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_226();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_250

// @f4 0x14099b7c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_251 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_227();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_251(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_227();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_251

// @f4 0x14099b7d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_252 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_12();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_252(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_12();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_252

// @f4 0x14099b7e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_253 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099b7e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b7e0_Inner {
    uint32_t u04;
    _14099b7e0_Vec3 v08;
    _14099b7e0_Vec3 pos;
};

struct _14099b7e0_Shape {
    uint8_t pad00[3];
    int8_t flags;
    _14099b7e0_Inner inner;
};

struct _14099b7e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099b7e0_Vec3 v08;
    _14099b7e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_246(_14099b7e0_Query* q, const _14099b7e0_Inner* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_228(const _14099b7e0_Shape* a, const _14099b7e0_Shape* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b7e0_Shape* a, const _14099b7e0_Shape* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099b7e0_Vec3 v08 = a->inner.v08;
        _14099b7e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b7e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_246(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_228(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_253

// @f4 0x14099b890
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_254 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099b890_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b890_InnerA {
    uint32_t u04;
    _14099b890_Vec3 v08;
    _14099b890_Vec3 pos;
};

struct _14099b890_InnerB;

struct _14099b890_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b890_InnerA inner;
};

struct _14099b890_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _14099b890_Vec3 pos;
};

struct _14099b890_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b890_InnerB inner;
};

struct _14099b890_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099b890_Vec3 v08;
    _14099b890_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_261(_14099b890_Query* q, const _14099b890_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_229(const _14099b890_ShapeA* a, const _14099b890_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099b890_ShapeA* a, const _14099b890_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099b890_Vec3 v08 = a->inner.v08;
        _14099b890_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b890_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_261(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_229(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_254

// @f4 0x14099b940
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_255 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct ExtentVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    uint32_t geometry;
    Point3 extents;
    Point3 position;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

struct QueryShape
{
    std::aligned_storage<0x80, 4>::type bounds;
    Point3 position;
};

struct QueryVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    Point3 origin;
    QueryShape shape;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;
bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_262(const ExtentVolume* volume, const QueryShape* shape);
bool CombatMathUtilities_CalculateDistance_CombatMathUtilities_230(const ExtentVolume* volume, const QueryVolume* query);

bool CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_255(const ExtentVolume* volume, const QueryVolume* query)
{
    if (volume->IsLocal() && query->IsLocal())
    {
        Point3 position = {
            volume->position.x - query->shape.position.x,
            volume->position.y - query->shape.position.y,
            volume->position.z - query->shape.position.z
        };
        ExtentVolume relative = {
            0, CombatMathUtilities_ShapeT_uiShapeType_6, 0, volume->geometry, volume->extents, position
        };
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_262(&relative, &query->shape);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_230(volume, query);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_255

// @f4 0x14099ba00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_256 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099ba00_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ba00_InnerA {
    uint32_t u04;
    _14099ba00_Vec3 v08;
    _14099ba00_Vec3 pos;
};

struct _14099ba00_InnerB;

struct _14099ba00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ba00_InnerA inner;
};

struct _14099ba00_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099ba00_Vec3 pos;
};

struct _14099ba00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ba00_InnerB inner;
};

struct _14099ba00_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099ba00_Vec3 v08;
    _14099ba00_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_263(_14099ba00_Query* q, const _14099ba00_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_231(const _14099ba00_ShapeA* a, const _14099ba00_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099ba00_ShapeA* a, const _14099ba00_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099ba00_Vec3 v08 = a->inner.v08;
        _14099ba00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ba00_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_263(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_231(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_256

// @f4 0x14099bab0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_257 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099bab0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bab0_InnerA {
    uint32_t u04;
    _14099bab0_Vec3 v08;
    _14099bab0_Vec3 pos;
};

struct _14099bab0_InnerB;

struct _14099bab0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bab0_InnerA inner;
};

struct _14099bab0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099bab0_Vec3 pos;
};

struct _14099bab0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bab0_InnerB inner;
};

struct _14099bab0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bab0_Vec3 v08;
    _14099bab0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_264(_14099bab0_Query* q, const _14099bab0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_232(const _14099bab0_ShapeA* a, const _14099bab0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099bab0_ShapeA* a, const _14099bab0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099bab0_Vec3 v08 = a->inner.v08;
        _14099bab0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bab0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_264(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_232(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_257

// @f4 0x14099bb60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_258 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099bb60_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bb60_InnerA {
    uint32_t u04;
    _14099bb60_Vec3 v08;
    _14099bb60_Vec3 pos;
};

struct _14099bb60_InnerB;

struct _14099bb60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bb60_InnerA inner;
};

struct _14099bb60_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099bb60_Vec3 pos;
};

struct _14099bb60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bb60_InnerB inner;
};

struct _14099bb60_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bb60_Vec3 v08;
    _14099bb60_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_265(_14099bb60_Query* q, const _14099bb60_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_233(const _14099bb60_ShapeA* a, const _14099bb60_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099bb60_ShapeA* a, const _14099bb60_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099bb60_Vec3 v08 = a->inner.v08;
        _14099bb60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bb60_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_265(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_233(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_258

// @f4 0x14099bc10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_259 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099bc10_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bc10_InnerA {
    uint32_t u04;
    _14099bc10_Vec3 v08;
    _14099bc10_Vec3 pos;
};

struct _14099bc10_InnerB;

struct _14099bc10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bc10_InnerA inner;
};

struct _14099bc10_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099bc10_Vec3 pos;
};

struct _14099bc10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bc10_InnerB inner;
};

struct _14099bc10_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bc10_Vec3 v08;
    _14099bc10_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_253(_14099bc10_Query* q, const _14099bc10_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_234(const _14099bc10_ShapeA* a, const _14099bc10_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099bc10_ShapeA* a, const _14099bc10_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099bc10_Vec3 v08 = a->inner.v08;
        _14099bc10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bc10_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_253(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_234(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_259

// @f4 0x14099bcc0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_260 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099bcc0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bcc0_InnerA {
    uint32_t u04;
    _14099bcc0_Vec3 v08;
    _14099bcc0_Vec3 pos;
};

struct _14099bcc0_InnerB;

struct _14099bcc0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bcc0_InnerA inner;
};

struct _14099bcc0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099bcc0_Vec3 pos;
};

struct _14099bcc0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bcc0_InnerB inner;
};

struct _14099bcc0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bcc0_Vec3 v08;
    _14099bcc0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_266(_14099bcc0_Query* q, const _14099bcc0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_235(const _14099bcc0_ShapeA* a, const _14099bcc0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099bcc0_ShapeA* a, const _14099bcc0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099bcc0_Vec3 v08 = a->inner.v08;
        _14099bcc0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bcc0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_266(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_235(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_260

// @f4 0x14099bd70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_261 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099bd70_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bd70_InnerA {
    uint32_t u04;
    _14099bd70_Vec3 v08;
    _14099bd70_Vec3 pos;
};

struct _14099bd70_InnerB;

struct _14099bd70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bd70_InnerA inner;
};

struct _14099bd70_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _14099bd70_Vec3 pos;
};

struct _14099bd70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bd70_InnerB inner;
};

struct _14099bd70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bd70_Vec3 v08;
    _14099bd70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_241(_14099bd70_Query* q, const _14099bd70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_236(const _14099bd70_ShapeA* a, const _14099bd70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099bd70_ShapeA* a, const _14099bd70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099bd70_Vec3 v08 = a->inner.v08;
        _14099bd70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bd70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_241(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_236(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_261

// @f4 0x14099be20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_262 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099be20_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099be20_InnerA {
    uint32_t u04;
    _14099be20_Vec3 v08;
    _14099be20_Vec3 pos;
};

struct _14099be20_InnerB;

struct _14099be20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099be20_InnerA inner;
};

struct _14099be20_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _14099be20_Vec3 pos;
};

struct _14099be20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099be20_InnerB inner;
};

struct _14099be20_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099be20_Vec3 v08;
    _14099be20_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_242(_14099be20_Query* q, const _14099be20_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_237(const _14099be20_ShapeA* a, const _14099be20_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099be20_ShapeA* a, const _14099be20_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099be20_Vec3 v08 = a->inner.v08;
        _14099be20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099be20_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_242(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_237(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_262

// @f4 0x14099bed0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_263 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099bed0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bed0_InnerA {
    uint32_t u04;
    _14099bed0_Vec3 v08;
    _14099bed0_Vec3 pos;
};

struct _14099bed0_InnerB;

struct _14099bed0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bed0_InnerA inner;
};

struct _14099bed0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099bed0_Vec3 pos;
};

struct _14099bed0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bed0_InnerB inner;
};

struct _14099bed0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bed0_Vec3 v08;
    _14099bed0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_243(_14099bed0_Query* q, const _14099bed0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_238(const _14099bed0_ShapeA* a, const _14099bed0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099bed0_ShapeA* a, const _14099bed0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099bed0_Vec3 v08 = a->inner.v08;
        _14099bed0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bed0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_243(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_238(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_263

// @f4 0x14099bf80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_264 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099bf80_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bf80_InnerA {
    uint32_t u04;
    _14099bf80_Vec3 v08;
    _14099bf80_Vec3 pos;
};

struct _14099bf80_InnerB;

struct _14099bf80_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bf80_InnerA inner;
};

struct _14099bf80_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _14099bf80_Vec3 pos;
};

struct _14099bf80_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bf80_InnerB inner;
};

struct _14099bf80_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bf80_Vec3 v08;
    _14099bf80_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_244(_14099bf80_Query* q, const _14099bf80_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_239(const _14099bf80_ShapeA* a, const _14099bf80_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _14099bf80_ShapeA* a, const _14099bf80_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _14099bf80_Vec3 v08 = a->inner.v08;
        _14099bf80_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bf80_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_244(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_239(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_264

// @f4 0x14099c030
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_265 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099c030_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c030_InnerA {
    uint32_t u04;
    _14099c030_Vec3 v08;
    _14099c030_Vec3 pos;
};

struct _14099c030_InnerB;

struct _14099c030_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c030_InnerA inner;
};

struct _14099c030_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099c030_Vec3 pos;
};

struct _14099c030_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c030_InnerB inner;
};

struct _14099c030_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099c030_Vec3 v08;
    _14099c030_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_245(_14099c030_Query* q, const _14099c030_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistance_CombatMathUtilities_240(const _14099c030_ShapeA* a, const _14099c030_ShapeB* b);

inline bool IsPairFlagSet_14099c030(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c030(const _14099c030_ShapeA* a, const _14099c030_ShapeB* b) {
    if (IsPairFlagSet_14099c030(a->flags) && IsPairFlagSet_14099c030(b->flags)) {
        _14099c030_Vec3 v08 = a->inner.v08;
        _14099c030_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c030_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_245(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistance_CombatMathUtilities_240(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_265

// @f4 0x14099c0e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_266 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _14099c0e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c0e0_InnerA {
    uint32_t u04;
    _14099c0e0_Vec3 v08;
    _14099c0e0_Vec3 pos;
};

struct _14099c0e0_InnerB;

struct _14099c0e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c0e0_InnerA inner;
};

struct _14099c0e0_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _14099c0e0_Vec3 pos;
};

struct _14099c0e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c0e0_InnerB inner;
};

struct _14099c0e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099c0e0_Vec3 v08;
    _14099c0e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_13(_14099c0e0_Query* q, const _14099c0e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_13(const _14099c0e0_ShapeA* a, const _14099c0e0_ShapeB* b);

inline bool IsPairFlagSet_14099c0e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c0e0(const _14099c0e0_ShapeA* a, const _14099c0e0_ShapeB* b) {
    if (IsPairFlagSet_14099c0e0(a->flags) && IsPairFlagSet_14099c0e0(b->flags)) {
        _14099c0e0_Vec3 v08 = a->inner.v08;
        _14099c0e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c0e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_13(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_13(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_266

// @f4 0x14099c190
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_267 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_241();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_267(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_241();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_267

// @f4 0x14099c1a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_268 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_242();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_268(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_242();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_268

// @f4 0x14099c1b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_269 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_243();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_269(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_243();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_269

// @f4 0x14099c1c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_270 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_244();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_270(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_244();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_270

// @f4 0x14099c1d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_271 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_245();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_271(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_245();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_271

// @f4 0x14099c1e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_272 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_246();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_272(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_246();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_272

// @f4 0x14099c1f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_273 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_13();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_273(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_13();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_273

// @f4 0x14099c200
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_274 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_14(_14099c200_Query* q, const _14099c200_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_14(const _14099c200_ShapeA* a, const _14099c200_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_14(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_14(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_274

// @f4 0x14099c2c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_275 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_282(_14099c2c0_Query* q, const _14099c2c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_15(const _14099c2c0_ShapeA* a, const _14099c2c0_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_282(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_15(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_275

// @f4 0x14099c380
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_276 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_283(_14099c380_Query* q, const _14099c380_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_16(const _14099c380_ShapeA* a, const _14099c380_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_283(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_16(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_276

// @f4 0x14099c440
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_277 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_284(_14099c440_Query* q, const _14099c440_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_17(const _14099c440_ShapeA* a, const _14099c440_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_284(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_17(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_277

// @f4 0x14099c500
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_278 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_285(_14099c500_Query* q, const _14099c500_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_18(const _14099c500_ShapeA* a, const _14099c500_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_285(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_18(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_278

// @f4 0x14099c5c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_279 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_286(_14099c5c0_Query* q, const _14099c5c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_19(const _14099c5c0_ShapeA* a, const _14099c5c0_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_286(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_19(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_279

// @f4 0x14099c680
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_280 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_287(_14099c680_Query* q, const _14099c680_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_20(const _14099c680_ShapeA* a, const _14099c680_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_287(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_20(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_280

// @f4 0x14099c740
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_281 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_274(_14099c740_Query* q, const _14099c740_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_21(const _14099c740_ShapeA* a, const _14099c740_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_274(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_21(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_281

// @f4 0x14099c800
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_282 {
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
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_22(const SweptSphere&, const SweptAABB&);
extern float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_AABB(const Capsule&, const AABB&);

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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_AABB(capsule, second.baseShape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_22(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_282

// @f4 0x14099c920
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_283 {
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

void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Box(CapsuleShape* a_capsule, QueryTarget70Part* a_target);
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_23(CapsuleQuery* a_shape, QueryTarget70* a_target);

// When both are active, queries a capsule from the shape's start to its end placed relative to the target (header
// kind 0, flag from the global setting); otherwise falls back to CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_23.
void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_283(CapsuleQuery* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		NiBound bound = a_shape->m_bound;
		CapsuleShape capsule(bound.m_center, bound.m_center + (a_shape->m_end - a_target->m_position), bound.m_radius);
		CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Box(&capsule, &a_target->m_part);
	}
	else
	{
		CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_23(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_283

// @f4 0x14099ca40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_284 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_30(_14099ca40_Query* q, const _14099ca40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_24(const _14099ca40_ShapeA* a, const _14099ca40_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_30(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_24(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_284

// @f4 0x14099cb00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_285 {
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
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_25(const SweptSphere&, const SweptCone&);
extern float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Cone(const Capsule&, const Cone&);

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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Cone(capsule, second.baseShape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_25(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_285

// @f4 0x14099cc20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_286 {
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
extern float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_26(const SweptSphere&, const SweptHalfSpace&);
extern float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace(const Capsule&, const HalfSpace&);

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
        return CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace(capsule, second.baseShape);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_26(first, second);
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_286

// @f4 0x14099cd40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_287 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_address;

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

extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_33(_14099cd40_Query* q, const _14099cd40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_27(const _14099cd40_ShapeA* a, const _14099cd40_ShapeB* b);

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
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_33(&q, &b->inner);
    }
    return CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_27(a, b);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_287

// @f4 0x14099ce00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_288 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_28();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_288(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_28();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_288

// @f4 0x14099ce10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_289 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_29();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_289(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_29();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_289

// @f4 0x14099ce20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_290 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_30();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_290(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_30();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_290

// @f4 0x14099ce30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_291 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_31();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_291(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_31();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_291

// @f4 0x14099ce40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_292 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_32();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_292(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_32();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_292

// @f4 0x14099ce50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_293 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_33();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_293(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_33();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_293

// @f4 0x14099ce60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_294 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_14();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_294(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_14();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_294

// @f4 0x14099cea0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_296 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_247();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_296(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_247();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_296

// @f4 0x14099ceb0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_297 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_248();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_297(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_248();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_297

// @f4 0x14099cec0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_298 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_249();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_298(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_249();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_298

// @f4 0x14099ced0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_299 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_250();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_299(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_250();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_299

// @f4 0x14099cee0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_300 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_251();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_300(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_251();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_300

// @f4 0x14099cef0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_301 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_252();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_301(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_252();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_301

// @f4 0x14099cf00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_302 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_253();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_302(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_253();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_302

// @f4 0x14099cf10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_303 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_254();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_303(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_254();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_303

// @f4 0x14099cf20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_304 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_255();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_304(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_255();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_304

// @f4 0x14099cf30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_305 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_256();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_305(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_256();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_305

// @f4 0x14099cf40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_306 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_257();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_306(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_257();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_306

// @f4 0x14099cf50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_307 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_258();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_307(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_258();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_307

// @f4 0x14099cf60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_308 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_259();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_308(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_259();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_308

// @f4 0x14099cf70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_309 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_34();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_309(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_34();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_309

// @f4 0x14099cf80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_310 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_310(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_310

// @f4 0x14099cf90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_311 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_311(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_311

// @f4 0x14099cfa0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_312 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_312(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_312

// @f4 0x14099cfb0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_313 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_313(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_313

// @f4 0x14099d030
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_316 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_316(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_316

// @f4 0x14099d040
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_317 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_260();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_317(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_260();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_317

// @f4 0x14099d050
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_318 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_261();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_318(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_261();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_318

// @f4 0x14099d060
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_319 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_262();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_319(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_262();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_319

// @f4 0x14099d070
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_320 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_263();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_320(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_263();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_320

// @f4 0x14099d080
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_321 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_264();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_321(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_264();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_321

// @f4 0x14099d090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_322 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_265();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_322(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_265();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_322

// @f4 0x14099d0a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_323 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_266();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_323(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_266();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_323

// @f4 0x14099d0b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_324 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_267();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_324(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_267();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_324

// @f4 0x14099d0c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_325 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_268();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_325(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_268();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_325

// @f4 0x14099d0d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_326 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_269();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_326(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_269();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_326

// @f4 0x14099d0e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_327 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_270();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_327(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_270();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_327

// @f4 0x14099d0f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_328 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_271();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_328(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_271();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_328

// @f4 0x14099d100
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_329 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_272();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_329(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_272();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_329

// @f4 0x14099d110
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_330 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_35();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_330(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_35();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_330

// @f4 0x14099d120
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_331 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_331(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_331

// @f4 0x14099d130
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_332 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_332(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_332

// @f4 0x14099d140
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_333 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_333(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_333

// @f4 0x14099d150
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_334 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_334(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_334

// @f4 0x14099d230
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_338 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_273();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_338(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_273();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_338

// @f4 0x14099d240
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_339 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_274();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_339(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_274();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_339

// @f4 0x14099d250
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_340 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_275();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_340(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_275();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_340

// @f4 0x14099d260
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_341 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_276();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_341(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_276();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_341

// @f4 0x14099d270
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_342 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_277();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_342(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_277();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_342

// @f4 0x14099d280
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_343 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_278();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_343(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_278();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_343

// @f4 0x14099d290
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_344 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_279();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_344(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_279();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_344

// @f4 0x14099d2a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_345 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_280();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_345(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_280();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_345

// @f4 0x14099d2b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_346 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_281();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_346(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_281();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_346

// @f4 0x14099d2c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_347 {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CalculateDistance_CombatMathUtilities(void*, void*);

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_347(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_347

// @f4 0x14099d2d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_348 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_282();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_348(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_282();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_348

// @f4 0x14099d2e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_349 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_283();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_349(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_283();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_349

// @f4 0x14099d2f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_350 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_284();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_350(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_284();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_350

// @f4 0x14099d300
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_351 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_36();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_351(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_36();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_351

// @f4 0x14099d310
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_352 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_352(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_352

// @f4 0x14099d320
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_353 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_353(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_353

// @f4 0x14099d330
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_354 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_354(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_354

// @f4 0x14099d340
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_355 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_355(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_355

// @f4 0x14099d3f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_358 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_358(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_358

// @f4 0x14099d400
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_359 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_285();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_359(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_285();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_359

// @f4 0x14099d410
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_360 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_286();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_360(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_286();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_360

// @f4 0x14099d420
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_361 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_287();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_361(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_287();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_361

// @f4 0x14099d430
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_362 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_288();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_362(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_288();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_362

// @f4 0x14099d440
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_363 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_289();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_363(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_289();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_363

// @f4 0x14099d450
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_364 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_290();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_364(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_290();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_364

// @f4 0x14099d460
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_365 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_291();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_365(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_291();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_365

// @f4 0x14099d470
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_366 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_292();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_366(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_292();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_366

// @f4 0x14099d480
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_367 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_293();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_367(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_293();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_367

// @f4 0x14099d490
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_368 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_294();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_368(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_294();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_368

// @f4 0x14099d4a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_369 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_295();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_369(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_295();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_369

// @f4 0x14099d4b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_370 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_296();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_370(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_296();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_370

// @f4 0x14099d4c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_371 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_297();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_371(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_297();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_371

// @f4 0x14099d4d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_372 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_37();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_372(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_37();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_372

// @f4 0x14099d4e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_373 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_373(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_373

// @f4 0x14099d4f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_374 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_374(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_374

// @f4 0x14099d500
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_375 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_375(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_375

// @f4 0x14099d510
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_376 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_376(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_376

// @f4 0x14099d590
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_379 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_379(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_379

// @f4 0x14099d5a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_380 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_298();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_380(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_298();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_380

// @f4 0x14099d5b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_381 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_299();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_381(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_299();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_381

// @f4 0x14099d5c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_382 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_300();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_382(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_300();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_382

// @f4 0x14099d5d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_383 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_301();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_383(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_301();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_383

// @f4 0x14099d5e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_384 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_302();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_384(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_302();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_384

// @f4 0x14099d5f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_385 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_303();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_385(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_303();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_385

// @f4 0x14099d600
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_386 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_304();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_386(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_304();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_386

// @f4 0x14099d610
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_387 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_305();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_387(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_305();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_387

// @f4 0x14099d620
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_388 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_306();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_388(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_306();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_388

// @f4 0x14099d630
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_389 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_307();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_389(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_307();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_389

// @f4 0x14099d640
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_390 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_308();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_390(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_308();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_390

// @f4 0x14099d650
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_391 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_309();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_391(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_309();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_391

// @f4 0x14099d660
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_392 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_310();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_392(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_310();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_392

// @f4 0x14099d670
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_393 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_38();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_393(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_38();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_393

// @f4 0x14099d680
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_394 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_394(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_394

// @f4 0x14099d690
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_395 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Box();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_395(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_395

// @f4 0x14099d6a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_396 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_396(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_396

// @f4 0x14099d6b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_397 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Cone();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_397(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_397

// @f4 0x14099d6c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_398 {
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
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_398

// @f4 0x14099d750
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_400 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Point();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_400(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_400

// @f4 0x14099d760
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_401 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_311();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_401(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_311();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_401

// @f4 0x14099d770
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_402 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_312();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_402(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_312();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_402

// @f4 0x14099d780
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_403 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_313();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_403(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_313();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_403

// @f4 0x14099d790
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_404 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_314();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_404(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_314();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_404

// @f4 0x14099d7a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_405 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_315();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_405(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_315();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_405

// @f4 0x14099d7b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_406 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_316();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_406(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_316();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_406

// @f4 0x14099d7c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_407 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_317();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_407(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_317();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_407

// @f4 0x14099d7d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_408 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_318();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_408(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_318();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_408

// @f4 0x14099d7e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_409 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_319();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_409(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_319();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_409

// @f4 0x14099d7f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_410 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_320();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_410(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_320();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_410

// @f4 0x14099d800
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_411 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_321();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_411(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_321();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_411

// @f4 0x14099d810
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_412 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_322();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_412(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_322();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_412

// @f4 0x14099d820
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_413 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistance_CombatMathUtilities_323();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_413(void)
{
    CombatMathUtilities_CalculateDistance_CombatMathUtilities_323();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_413

// @f4 0x14099d830
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_414 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_39();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_414(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_39();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_414

// @f4 0x14099d910
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_419 {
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
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_419

// @f4 0x14099da00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_422 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_15();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_422(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_15();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_422

// @f4 0x14099da10
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_423 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_16();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_423(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_16();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_423

// @f4 0x14099da20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_424 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_17();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_424(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_17();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_424

// @f4 0x14099da30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_425 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_18();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_425(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_18();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_425

// @f4 0x14099da40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_426 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_19();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_426(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_19();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_426

// @f4 0x14099da50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_427 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_20();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_427(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_20();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_427

// @f4 0x14099da60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_428 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_21();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_428(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_21();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_428

// @f4 0x14099da70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_429 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_22();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_429(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_22();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_429

// @f4 0x14099da80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_430 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_23();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_430(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_23();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_430

// @f4 0x14099da90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_431 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_24();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_431(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_24();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_431

// @f4 0x14099daa0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_432 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_25();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_432(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_25();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_432

// @f4 0x14099dab0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_433 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_26();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_433(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_26();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_433

// @f4 0x14099dac0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_434 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_27();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_434(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_27();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_434

// @f4 0x14099dad0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_435 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_28();

void CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_435(void)
{
    CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_28();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_435

// @f4 0x14099e140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities

// @f4 0x14099e360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_2 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_2

// @f4 0x14099e820
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_4 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_4

// @f4 0x14099ea40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_5 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_5

// @f4 0x14099ec60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6 {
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

class Sphere_14099ec60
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

class Capsule_14099ec60 : public Shape
{
public:
    LineSegment Segment;
    float fRadius;
    Capsule_14099ec60(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection(SweptShape<Point> const&, Capsule const&)
extern bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_241(const SweptPoint& arShape1, const Capsule_14099ec60& arShape2);

class CheckIntersectionDispatcher2_14099ec60
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6(const SweptSweptPoint& arShape1, const Sphere_14099ec60& arShape2);
};

bool CheckIntersectionDispatcher2_14099ec60::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6(const SweptSweptPoint& arShape1, const Sphere_14099ec60& arShape2)
{
    // the outer sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_241(arShape1.mShape, Capsule_14099ec60(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6

// @f4 0x14099f140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_8 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_8

// @f4 0x14099f360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_9 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_9

// @f4 0x14099f580
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_10 {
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

class LineSegment_14099f580
{
public:
    NiPoint3 Start;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment_14099f580(const NiPoint3& aStart, const NiPoint3& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_14099f580
{
public:
    uint32_t uiHeader;
    NiPoint3 Center;
    float fRadius;
};

class Capsule_14099f580 : public Shape
{
public:
    LineSegment_14099f580 Segment;
    float fRadius;
    Capsule_14099f580(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

class SweptCapsule
{
public:
    uint32_t uiHeader;
    Capsule_14099f580 mShape;
    NiPoint3 Translation;
};

// SegmentDistanceSquared(LineSegment const&, LineSegment const&)
extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const LineSegment_14099f580& arSeg1, const LineSegment_14099f580& arSeg2);

// capsule against capsule: segment distance compared with the summed radii
inline bool CheckIntersection_14099f580(const Capsule_14099f580& arShape1, const Capsule_14099f580& arShape2)
{
    float fRadius = arShape1.fRadius + arShape2.fRadius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(arShape1.Segment, arShape2.Segment) <= fRadius * fRadius;
}

class CheckIntersectionDispatcher2_14099f580
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_10(const SweptCapsule& arShape1, const Sphere_14099f580& arShape2);
};

bool CheckIntersectionDispatcher2_14099f580::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_10(const SweptCapsule& arShape1, const Sphere_14099f580& arShape2)
{
    // the sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return CheckIntersection_14099f580(arShape1.mShape, Capsule_14099f580(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_10

// @f4 0x14099f7b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_11 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_11

// @f4 0x14099f9d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12 {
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

class Sphere_14099ec60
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

class Capsule_14099ec60 : public Shape
{
public:
    LineSegment Segment;
    float fRadius;
    Capsule_14099ec60(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection(SweptShape<Point> const&, Capsule const&)
extern bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule(const SweptPoint& arShape1, const Capsule_14099ec60& arShape2);

class CheckIntersectionDispatcher2_14099ec60
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12(const SweptSweptPoint& arShape1, const Sphere_14099ec60& arShape2);
};

bool CheckIntersectionDispatcher2_14099ec60::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12(const SweptSweptPoint& arShape1, const Sphere_14099ec60& arShape2)
{
    // the outer sweep is folded into the sphere, which becomes a capsule along the reversed translation
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule(arShape1.mShape, Capsule_14099ec60(arShape2.Center, -arShape1.Translation, arShape2.fRadius));
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12

// @f4 0x14099fbf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_13 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_13

// @f4 0x14099fe10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_14 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_14

// @f4 0x1409a00b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere

// @f4 0x1409a0220
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere

// @f4 0x1409a0250
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule

// @f4 0x1409a03b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point {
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

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point

// @f4 0x1409a03e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere {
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

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere

// @f4 0x1409a0560
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Sphere

// @f4 0x1409a0870
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule {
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
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule

// @f4 0x1409a0990
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_15 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_15

// @f4 0x1409a0a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_16 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_16

// @f4 0x1409a0cb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_18 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_18

// @f4 0x1409a0d90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_19 {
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

class Sphere_1409a0d90
{
public:
    uint32_t uiHeader;
    NiPoint3 Center;
    float fRadius;
};

class HalfSpace_1409a0d90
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
    HalfSpace_1409a0d90 mShape;
    NiPoint3 Translation;
};

class SweptSweptHalfSpace
{
public:
    uint32_t uiHeader;
    SweptHalfSpace mShape;
    NiPoint3 Translation;
};

class Capsule_1409a0d90 : public Shape
{
public:
    LineSegment Segment;
    float fRadius;
    Capsule_1409a0d90(const NiPoint3& aStart, const NiPoint3& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CheckIntersection<Capsule,SweptShape<HalfSpace> >
extern bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_282(const Capsule_1409a0d90& arShape1, const SweptHalfSpace& arShape2);

class CheckIntersectionDispatcher2_1409a0d90
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_19(const Sphere_1409a0d90& arShape1, const SweptSweptHalfSpace& arShape2);
};

bool CheckIntersectionDispatcher2_1409a0d90::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_19(const Sphere_1409a0d90& arShape1, const SweptSweptHalfSpace& arShape2)
{
    // the moving sphere is tested as a capsule swept along the reversed translation
    Capsule_1409a0d90 capsule(arShape1.Center, -arShape2.Translation, arShape1.fRadius);
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_282(capsule, arShape2.mShape);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_19

// @f4 0x1409a0e70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_20 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_20

// @f4 0x1409a10d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_22 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_22

// @f4 0x1409a11b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_23 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_23

// @f4 0x1409a1290
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_24 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_24

// @f4 0x1409a1380
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_25 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_25

// @f4 0x1409a1460
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_26 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_26

// @f4 0x1409a1540
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_27 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_27

// @f4 0x1409a1620
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_28 {
// addr: 0x1409a1620
// src: public PC_PDB_2019 0x1409a1620 CombatMathUtilities::CheckIntersectionDispatcher2<Sphere,SweptShape<Sphere> >::CheckIntersection

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

class NiPoint3_1409a1620
{
public:
    float x, y, z;
    NiPoint3_1409a1620() {}
    NiPoint3_1409a1620(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_1409a1620(const NiPoint3_1409a1620& a) : x(a.x), y(a.y), z(a.z) {}
    NiPoint3_1409a1620 operator+(const NiPoint3_1409a1620& a) const { return NiPoint3_1409a1620(x + a.x, y + a.y, z + a.z); }
    NiPoint3_1409a1620 operator-(const NiPoint3_1409a1620& a) const { return NiPoint3_1409a1620(x - a.x, y - a.y, z - a.z); }
    NiPoint3_1409a1620 operator-() const { return NiPoint3_1409a1620(-x, -y, -z); }
    float Dot(const NiPoint3_1409a1620& a) const { return x * a.x + y * a.y + z * a.z; }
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

class LineSegment_1409a1620
{
public:
    NiPoint3_1409a1620 Start;
    NiPoint3_1409a1620 Direction;
    float fLengthSquared;
    LineSegment_1409a1620(const NiPoint3_1409a1620& aStart, const NiPoint3_1409a1620& aEnd)
        : Start(aStart), Direction(aEnd - aStart)
    {
        fLengthSquared = Direction.Dot(Direction);
    }
};

class Sphere_1409a1620
{
public:
    uint32_t uiHeader;
    NiPoint3_1409a1620 Center;
    float fRadius;
};

class SweptSphere
{
public:
    uint32_t uiHeader;
    Sphere_1409a1620 mShape;
    NiPoint3_1409a1620 Translation;
};

class Capsule : public Shape
{
public:
    LineSegment_1409a1620 Segment;
    float fRadius;
    Capsule(const NiPoint3_1409a1620& aStart, const NiPoint3_1409a1620& aTranslation, float aRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(aStart, aStart + aTranslation), fRadius(aRadius) {}
};

// CombatMathUtilities::CalculateDistanceSquared(LineSegment const&, NiPoint3 const&)
extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const LineSegment_1409a1620& arSegment, const NiPoint3_1409a1620& arPoint);

class CheckIntersectionDispatcher2_1409a1620
{
public:
    static bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_28(const Sphere_1409a1620& arShape1, const SweptSphere& arShape2);
};

bool CheckIntersectionDispatcher2_1409a1620::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_28(const Sphere_1409a1620& arShape1, const SweptSphere& arShape2)
{
    // the moving sphere is tested as a capsule swept along the reversed translation
    Capsule capsule(arShape1.Center, -arShape2.Translation, arShape1.fRadius);
    const float fRadius = capsule.fRadius + arShape2.mShape.fRadius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule.Segment, arShape2.mShape.Center) <= fRadius * fRadius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_28

// @f4 0x1409a1710
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB

// @f4 0x1409a1750
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box

// @f4 0x1409a1780
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule {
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
float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* capsule, const float* point);

// No published symbol name is known at this address.
bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule(const RangePoint* point, const RangeCapsule* capsule) {
    float reach = capsule->radius + point->radius;
    float distanceSq = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(&capsule->x, &point->x);
    return distanceSq <= reach * reach;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule

// @f4 0x1409a17c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone {
struct Point
{
    float x, y, z;
};

struct Target;

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(Target* target, const Point* point); // squared distance

struct Sphere
{
    bool CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone(Target* target);

    uint32_t        unk00;
    Point center; // 0x04
    float           radius; // 0x10
};

// True when the target lies within the radius of the center.
bool Sphere::CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone(Target* target)
{
    float distance = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(target, &center);
    return radius * radius >= distance;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone

// @f4 0x1409a1950
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities {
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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_17(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_17(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities

// @f4 0x1409a1b30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_2 {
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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_36(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_2(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_36(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_2

// @f4 0x1409a1d10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_3 {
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
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_55(World* world, SweepQuery* query);

// Sweeps a sphere from the input's start along its offset.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_3(World* world, const SweepInput* input)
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_55(world, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_3

// @f4 0x1409a1ef0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_4 {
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
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_72(SearchContext* context, const SearchQuery* query);

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_4(SearchContext* context, const SearchInput* input)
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_72(context, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_4

// @f4 0x1409a20d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_5 {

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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_91(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_5(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_91(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_5

// @f4 0x1409a22b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_6 {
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
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_110(SearchContext* context, const SearchQuery* query);

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_6(SearchContext* context, const SearchInput* input)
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_110(context, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_6

// @f4 0x1409a2490
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_7 {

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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_129(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_7(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_129(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_7

// @f4 0x1409a2670
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_8 {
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
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_148(SearchContext* context, const SearchQuery* query);

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_8(SearchContext* context, const SearchInput* input)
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_148(context, &query);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_8

// @f4 0x1409a2850
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_9 {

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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_167(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_9(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_167(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_9

// @f4 0x1409a2ca0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_11 {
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
extern "C" void CombatMathUtilities_CheckIntersection_CombatMathUtilities_203(void* self, QueryResult* result);

void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_10(void* self, const QueryInput* in)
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_203(self, &r);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_11

// @f4 0x1409a2e80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_12 {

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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_222(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_11(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_222(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_12

// @f4 0x1409a3060
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_13 {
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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_241(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_12(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_241(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_13

// @f4 0x1409a32d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_15 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_272(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_13(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_272(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_15

// @f4 0x1409a3380
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_16 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_273(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_14(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_273(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_16

// @f4 0x1409a3430
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_17 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_274(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_15(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_274(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_17

// @f4 0x1409a34e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_18 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_275(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_16(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_275(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_18

// @f4 0x1409a3590
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_19 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_276(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_17(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_276(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_19

// @f4 0x1409a3640
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_20 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_277(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_18(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_277(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_20

// @f4 0x1409a36f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_21 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_278(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_19(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_278(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_21

// @f4 0x1409a37a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_22 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_279(PathingLocation* location, void* target);

// CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_20: builds the path query for a source location and starts the
// path request.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_20(const PathingSource* source, void* target) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_279(&location, target);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_22

// @f4 0x1409a3850
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_23 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_280(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_21(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_280(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_23

// @f4 0x1409a3a40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_25 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_281(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_22(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_281(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_25

// @f4 0x1409a3af0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_26 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_282(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_23(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_282(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_26

// @f4 0x1409a3ba0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_27 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_283(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_24(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_283(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_27

// @f4 0x1409a3c50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_28 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_AABB(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_25(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_AABB(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_28

// @f4 0x1409a3d00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_29 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Box(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_26(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Box(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_29

// @f4 0x1409a3db0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_30 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_30

// @f4 0x1409a3e80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_31 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Cone(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_28(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Cone(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_31

// @f4 0x1409a3f30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_32 {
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
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace(Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_29(SegmentSource* source) {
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
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace(&segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_32

// @f4 0x1409a3fe0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_33 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_33

// @f4 0x1409a41c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_34 {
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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_31(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_34

// @f4 0x1409a42f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Sphere

// @f4 0x1409a4400
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_35 {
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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_32(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_35

// @f4 0x1409a4500
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Sphere

// @f4 0x1409a4530
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule

// @f4 0x1409a4750
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point {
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

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Point

// @f4 0x1409a4780
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere {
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

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere

// @f4 0x1409a48a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_37 {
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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_34(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_37

// @f4 0x1409a49a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Sphere

// @f4 0x1409a4ab0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_38 {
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
uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_35(void* context, SegmentSource* source) {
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
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule(context, &segment);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_38

// @f4 0x1409a4cf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_39 {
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
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_39

// @f4 0x1409a4e00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule {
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
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule

// @f4 0x1409a4f20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB

// @f4 0x1409a4f60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box

// @f4 0x1409a4f90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule {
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
bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule

// @f4 0x1409a4fd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone

// @f4 0x1409a90f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_78 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_70();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_78(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_70();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_78

// @f4 0x1409a9100
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_79 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_71();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_79(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_71();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_79

// @f4 0x1409a9110
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_72();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_80(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_72();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_80

// @f4 0x1409a9120
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_81 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_73();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_81(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_73();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_81

// @f4 0x1409a9130
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_82 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_74();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_82(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_74();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_82

// @f4 0x1409a9140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_83 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_75();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_83(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_75();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_83

// @f4 0x1409a9150
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_84 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_4();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_84(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_4();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_84

// @f4 0x1409a9160
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_85 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9160_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9160_InnerA {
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
    _1409a9160_Vec3 pos;
};

struct _1409a9160_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409a9160_Vec3 pos;
};

struct _1409a9160_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9160_InnerA inner;
};

struct _1409a9160_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9160_InnerB inner;
};

struct _1409a9160_Query {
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
    _1409a9160_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_96(_1409a9160_Query* q, const _1409a9160_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_76(const _1409a9160_ShapeA* a, const _1409a9160_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9160_ShapeA* a, const _1409a9160_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9160_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9160_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_96(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_76(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_85

// @f4 0x1409a9260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_86 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9260_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9260_InnerA {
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
    _1409a9260_Vec3 pos;
};

struct _1409a9260_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409a9260_Vec3 pos;
};

struct _1409a9260_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9260_InnerA inner;
};

struct _1409a9260_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9260_InnerB inner;
};

struct _1409a9260_Query {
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
    _1409a9260_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_92(_1409a9260_Query* q, const _1409a9260_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_77(const _1409a9260_ShapeA* a, const _1409a9260_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9260_ShapeA* a, const _1409a9260_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9260_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9260_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_92(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_77(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_86

// @f4 0x1409a9360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_87 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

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

    BoundHeader() : type(0), group(CombatMathUtilities_ShapeT_uiShapeType_14_address) {}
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

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_78(ShapeBound* a, BoundTarget* b);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_93(ShapeBound* a, float* b);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_87(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_93(&local, other->body);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_78(self, other);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_87

// @f4 0x1409a9470
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_88 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9470_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9470_InnerA {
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
    _1409a9470_Vec3 pos;
};

struct _1409a9470_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409a9470_Vec3 pos;
};

struct _1409a9470_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9470_InnerA inner;
};

struct _1409a9470_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9470_InnerB inner;
};

struct _1409a9470_Query {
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
    _1409a9470_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_94(_1409a9470_Query* q, const _1409a9470_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_79(const _1409a9470_ShapeA* a, const _1409a9470_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9470_ShapeA* a, const _1409a9470_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9470_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9470_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_94(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_79(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_88

// @f4 0x1409a9570
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_89 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9570_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9570_InnerA {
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
    _1409a9570_Vec3 pos;
};

struct _1409a9570_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409a9570_Vec3 pos;
};

struct _1409a9570_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9570_InnerA inner;
};

struct _1409a9570_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9570_InnerB inner;
};

struct _1409a9570_Query {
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
    _1409a9570_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_95(_1409a9570_Query* q, const _1409a9570_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_80(const _1409a9570_ShapeA* a, const _1409a9570_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9570_ShapeA* a, const _1409a9570_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9570_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9570_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_95(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_80(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_89

// @f4 0x1409a9670
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_90 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9670_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9670_InnerA {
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
    _1409a9670_Vec3 pos;
};

struct _1409a9670_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a9670_Vec3 pos;
};

struct _1409a9670_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9670_InnerA inner;
};

struct _1409a9670_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9670_InnerB inner;
};

struct _1409a9670_Query {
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
    _1409a9670_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_97(_1409a9670_Query* q, const _1409a9670_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_81(const _1409a9670_ShapeA* a, const _1409a9670_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9670_ShapeA* a, const _1409a9670_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9670_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9670_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_97(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_81(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_90

// @f4 0x1409a9770
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_91 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9770_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9770_InnerA {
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
    _1409a9770_Vec3 pos;
};

struct _1409a9770_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409a9770_Vec3 pos;
};

struct _1409a9770_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9770_InnerA inner;
};

struct _1409a9770_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9770_InnerB inner;
};

struct _1409a9770_Query {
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
    _1409a9770_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_98(_1409a9770_Query* q, const _1409a9770_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_82(const _1409a9770_ShapeA* a, const _1409a9770_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9770_ShapeA* a, const _1409a9770_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9770_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9770_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_98(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_82(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_91

// @f4 0x1409a9870
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_92 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9870_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9870_InnerA {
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
    _1409a9870_Vec3 pos;
};

struct _1409a9870_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409a9870_Vec3 pos;
};

struct _1409a9870_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9870_InnerA inner;
};

struct _1409a9870_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9870_InnerB inner;
};

struct _1409a9870_Query {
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
    _1409a9870_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_89(_1409a9870_Query* q, const _1409a9870_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_83(const _1409a9870_ShapeA* a, const _1409a9870_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9870_ShapeA* a, const _1409a9870_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9870_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9870_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_89(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_83(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_92

// @f4 0x1409a9970
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_93 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14;

struct _1409a9970_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9970_InnerA {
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
    _1409a9970_Vec3 pos;
};

struct _1409a9970_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409a9970_Vec3 pos;
};

struct _1409a9970_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9970_InnerA inner;
};

struct _1409a9970_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409a9970_InnerB inner;
};

struct _1409a9970_Query {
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
    _1409a9970_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_90(_1409a9970_Query* q, const _1409a9970_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_84(const _1409a9970_ShapeA* a, const _1409a9970_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9970_ShapeA* a, const _1409a9970_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9970_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9970_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_90(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_84(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_93

// @f4 0x1409a9a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_94 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9a70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9a70_InnerA {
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
    _1409a9a70_Vec3 pos;
};

struct _1409a9a70_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409a9a70_Vec3 pos;
};

struct _1409a9a70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9a70_InnerA inner;
};

struct _1409a9a70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9a70_InnerB inner;
};

struct _1409a9a70_Query {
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
    _1409a9a70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_91(_1409a9a70_Query* q, const _1409a9a70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_85(const _1409a9a70_ShapeA* a, const _1409a9a70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9a70_ShapeA* a, const _1409a9a70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9a70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9a70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_91(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_85(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_94

// @f4 0x1409a9b70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_95 {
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

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_14_address;

void CombatMathUtilities_CheckIntersection_CombatMathUtilities_92(Xform* xform, void* other);
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_86(Xform* self, void* other);

// Steps one trail segment between two transforms: the scratch transform takes
// the header default, copies the ten floats and offsets its position by the
// parameter triple.  Non-blended inputs go straight to the plain emitter.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_95(Xform* self, float* other)
{
    if (self->IsBlended() && ((const Xform*)other)->IsBlended()) {
        ++other;
        Vec3 delta;
        delta.x = self->pos.x - other[10];
        delta.y = self->pos.y - other[11];
        delta.z = self->pos.z - other[12];

        Xform x;
        x.m00 = 0;
        x.m02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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

        CombatMathUtilities_CheckIntersection_CombatMathUtilities_92(&x, other);
    } else {
        CombatMathUtilities_CheckIntersection_CombatMathUtilities_86(self, other);
    }
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_95

// @f4 0x1409a9c70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_96 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9c70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9c70_InnerA {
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
    _1409a9c70_Vec3 pos;
};

struct _1409a9c70_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a9c70_Vec3 pos;
};

struct _1409a9c70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9c70_InnerA inner;
};

struct _1409a9c70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9c70_InnerB inner;
};

struct _1409a9c70_Query {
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
    _1409a9c70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_93(_1409a9c70_Query* q, const _1409a9c70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_87(const _1409a9c70_ShapeA* a, const _1409a9c70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9c70_ShapeA* a, const _1409a9c70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9c70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9c70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_93(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_87(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_96

// @f4 0x1409a9d70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_97 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9d70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9d70_InnerA {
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
    _1409a9d70_Vec3 pos;
};

struct _1409a9d70_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409a9d70_Vec3 pos;
};

struct _1409a9d70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9d70_InnerA inner;
};

struct _1409a9d70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9d70_InnerB inner;
};

struct _1409a9d70_Query {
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
    _1409a9d70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_94(_1409a9d70_Query* q, const _1409a9d70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_88(const _1409a9d70_ShapeA* a, const _1409a9d70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9d70_ShapeA* a, const _1409a9d70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9d70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9d70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_94(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_88(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_97

// @f4 0x1409a9e70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_98 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_14_address;

struct _1409a9e70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9e70_InnerA {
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
    _1409a9e70_Vec3 pos;
};

struct _1409a9e70_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409a9e70_Vec3 pos;
};

struct _1409a9e70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9e70_InnerA inner;
};

struct _1409a9e70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9e70_InnerB inner;
};

struct _1409a9e70_Query {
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
    _1409a9e70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_5(_1409a9e70_Query* q, const _1409a9e70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_5(const _1409a9e70_ShapeA* a, const _1409a9e70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9e70_ShapeA* a, const _1409a9e70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9e70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9e70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_14_address;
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
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_98

// @f4 0x1409a9f70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_99 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_89();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_99(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_89();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_99

// @f4 0x1409a9f80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_100 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_90();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_100(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_90();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_100

// @f4 0x1409a9f90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_101 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_91();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_101(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_91();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_101

// @f4 0x1409a9fa0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_102 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_92();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_102(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_92();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_102

// @f4 0x1409a9fb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_103 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_93();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_103(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_93();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_103

// @f4 0x1409a9fc0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_104 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_94();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_104(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_94();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_104

// @f4 0x1409a9fd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_105 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_5();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_105(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_5();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_105

// @f4 0x1409a9fe0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_106 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409a9fe0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9fe0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409a9fe0_Vec3 pos;
};

struct _1409a9fe0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a9fe0_Vec3 pos;
};

struct _1409a9fe0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9fe0_InnerA inner;
};

struct _1409a9fe0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9fe0_InnerB inner;
};

struct _1409a9fe0_Query {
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
    _1409a9fe0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_118(_1409a9fe0_Query* q, const _1409a9fe0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_95(const _1409a9fe0_ShapeA* a, const _1409a9fe0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409a9fe0_ShapeA* a, const _1409a9fe0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9fe0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9fe0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_118(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_95(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_106

// @f4 0x1409aa0c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_107 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa0c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa0c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa0c0_Vec3 pos;
};

struct _1409aa0c0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409aa0c0_Vec3 pos;
};

struct _1409aa0c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa0c0_InnerA inner;
};

struct _1409aa0c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa0c0_InnerB inner;
};

struct _1409aa0c0_Query {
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
    _1409aa0c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_113(_1409aa0c0_Query* q, const _1409aa0c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_96(const _1409aa0c0_ShapeA* a, const _1409aa0c0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa0c0_ShapeA* a, const _1409aa0c0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa0c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa0c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_113(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_96(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_107

// @f4 0x1409aa1a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_108 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa1a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa1a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa1a0_Vec3 pos;
};

struct _1409aa1a0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409aa1a0_Vec3 pos;
};

struct _1409aa1a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa1a0_InnerA inner;
};

struct _1409aa1a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409aa1a0_InnerB inner;
};

struct _1409aa1a0_Query {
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
    _1409aa1a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_114(_1409aa1a0_Query* q, const _1409aa1a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_97(const _1409aa1a0_ShapeA* a, const _1409aa1a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa1a0_ShapeA* a, const _1409aa1a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa1a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa1a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_114(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_97(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_108

// @f4 0x1409aa280
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_109 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa280_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa280_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa280_Vec3 pos;
};

struct _1409aa280_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409aa280_Vec3 pos;
};

struct _1409aa280_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa280_InnerA inner;
};

struct _1409aa280_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa280_InnerB inner;
};

struct _1409aa280_Query {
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
    _1409aa280_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_115(_1409aa280_Query* q, const _1409aa280_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_98(const _1409aa280_ShapeA* a, const _1409aa280_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa280_ShapeA* a, const _1409aa280_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa280_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa280_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_115(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_98(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_109

// @f4 0x1409aa360
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_110 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa360_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa360_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa360_Vec3 pos;
};

struct _1409aa360_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409aa360_Vec3 pos;
};

struct _1409aa360_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa360_InnerA inner;
};

struct _1409aa360_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa360_InnerB inner;
};

struct _1409aa360_Query {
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
    _1409aa360_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_116(_1409aa360_Query* q, const _1409aa360_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_99(const _1409aa360_ShapeA* a, const _1409aa360_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa360_ShapeA* a, const _1409aa360_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa360_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa360_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_116(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_99(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_110

// @f4 0x1409aa440
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_111 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa440_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa440_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa440_Vec3 pos;
};

struct _1409aa440_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409aa440_Vec3 pos;
};

struct _1409aa440_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa440_InnerA inner;
};

struct _1409aa440_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa440_InnerB inner;
};

struct _1409aa440_Query {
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
    _1409aa440_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_117(_1409aa440_Query* q, const _1409aa440_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_100(const _1409aa440_ShapeA* a, const _1409aa440_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa440_ShapeA* a, const _1409aa440_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa440_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa440_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_117(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_100(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_111

// @f4 0x1409aa520
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_112 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa520_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa520_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa520_Vec3 pos;
};

struct _1409aa520_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aa520_Vec3 pos;
};

struct _1409aa520_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa520_InnerA inner;
};

struct _1409aa520_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa520_InnerB inner;
};

struct _1409aa520_Query {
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
    _1409aa520_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_119(_1409aa520_Query* q, const _1409aa520_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_101(const _1409aa520_ShapeA* a, const _1409aa520_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa520_ShapeA* a, const _1409aa520_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa520_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa520_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_119(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_101(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_112

// @f4 0x1409aa600
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_113 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa600_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa600_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa600_Vec3 pos;
};

struct _1409aa600_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409aa600_Vec3 pos;
};

struct _1409aa600_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa600_InnerA inner;
};

struct _1409aa600_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa600_InnerB inner;
};

struct _1409aa600_Query {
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
    _1409aa600_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_108(_1409aa600_Query* q, const _1409aa600_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_102(const _1409aa600_ShapeA* a, const _1409aa600_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa600_ShapeA* a, const _1409aa600_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa600_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa600_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_108(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_102(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_113

// @f4 0x1409aa6e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_114 {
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

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_109(const PathLocation* location, const PathSpace* space);
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_103(const PathLocation* location, const PathSpaceOwner* owner);

// src: reasoned name. When both sides are relative, re-expresses the location against the owner's space
// before handing it on; otherwise passes it through unchanged.
void ConvertPathLocation(const PathLocation* location, const PathSpaceOwner* owner)
{
    if (location->IsRelative() && owner->IsRelative())
    {
        NiPoint3 offset = location->position - owner->space.origin;
        PathLocation local;
        local.type = 0;
        local.space = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        CombatMathUtilities_CheckIntersection_CombatMathUtilities_109(&local, &owner->space);
    }
    else
    {
        CombatMathUtilities_CheckIntersection_CombatMathUtilities_103(location, owner);
    }
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_114

// @f4 0x1409aa7c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_115 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa7c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa7c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa7c0_Vec3 pos;
};

struct _1409aa7c0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aa7c0_Vec3 pos;
};

struct _1409aa7c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa7c0_InnerA inner;
};

struct _1409aa7c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa7c0_InnerB inner;
};

struct _1409aa7c0_Query {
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
    _1409aa7c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_110(_1409aa7c0_Query* q, const _1409aa7c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_104(const _1409aa7c0_ShapeA* a, const _1409aa7c0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa7c0_ShapeA* a, const _1409aa7c0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa7c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa7c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_110(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_104(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_115

// @f4 0x1409aa8a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_116 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa8a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa8a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa8a0_Vec3 pos;
};

struct _1409aa8a0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409aa8a0_Vec3 pos;
};

struct _1409aa8a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa8a0_InnerA inner;
};

struct _1409aa8a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa8a0_InnerB inner;
};

struct _1409aa8a0_Query {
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
    _1409aa8a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_111(_1409aa8a0_Query* q, const _1409aa8a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_105(const _1409aa8a0_ShapeA* a, const _1409aa8a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa8a0_ShapeA* a, const _1409aa8a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa8a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa8a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_111(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_105(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_116

// @f4 0x1409aa980
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_117 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aa980_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa980_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa980_Vec3 pos;
};

struct _1409aa980_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409aa980_Vec3 pos;
};

struct _1409aa980_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa980_InnerA inner;
};

struct _1409aa980_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa980_InnerB inner;
};

struct _1409aa980_Query {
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
    _1409aa980_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_112(_1409aa980_Query* q, const _1409aa980_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_106(const _1409aa980_ShapeA* a, const _1409aa980_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aa980_ShapeA* a, const _1409aa980_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa980_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa980_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_112(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_106(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_117

// @f4 0x1409aaa60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_118 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aaa60_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aaa60_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aaa60_Vec3 pos;
};

struct _1409aaa60_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409aaa60_Vec3 pos;
};

struct _1409aaa60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaa60_InnerA inner;
};

struct _1409aaa60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaa60_InnerB inner;
};

struct _1409aaa60_Query {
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
    _1409aaa60_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_113(_1409aaa60_Query* q, const _1409aaa60_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_107(const _1409aaa60_ShapeA* a, const _1409aaa60_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aaa60_ShapeA* a, const _1409aaa60_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aaa60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aaa60_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_113(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_107(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_118

// @f4 0x1409aab40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_119 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_9;

struct _1409aab40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aab40_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aab40_Vec3 pos;
};

struct _1409aab40_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409aab40_Vec3 pos;
};

struct _1409aab40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aab40_InnerA inner;
};

struct _1409aab40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aab40_InnerB inner;
};

struct _1409aab40_Query {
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
    _1409aab40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6(_1409aab40_Query* q, const _1409aab40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_6(const _1409aab40_ShapeA* a, const _1409aab40_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aab40_ShapeA* a, const _1409aab40_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aab40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aab40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_9;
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
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_6(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_119

// @f4 0x1409aac20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_120 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_108();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_120(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_108();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_120

// @f4 0x1409aac30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_121 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_109();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_121(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_109();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_121

// @f4 0x1409aac40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_122 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_110();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_122(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_110();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_122

// @f4 0x1409aac50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_123 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_111();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_123(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_111();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_123

// @f4 0x1409aac60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_124 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_112();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_124(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_112();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_124

// @f4 0x1409aac70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_125 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_113();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_125(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_113();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_125

// @f4 0x1409aac80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_126 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_126(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_126

// @f4 0x1409aac90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_127 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409aac90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aac90_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409aac90_Vec3 pos;
};

struct _1409aac90_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aac90_Vec3 pos;
};

struct _1409aac90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aac90_InnerA inner;
};

struct _1409aac90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aac90_InnerB inner;
};

struct _1409aac90_Query {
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
    _1409aac90_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_140(_1409aac90_Query* q, const _1409aac90_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_114(const _1409aac90_ShapeA* a, const _1409aac90_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aac90_ShapeA* a, const _1409aac90_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aac90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aac90_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_140(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_114(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_127

// @f4 0x1409aad70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_128 {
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

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_115(const SourceShape*, const TargetShape*);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_134(const SourceShape*, const TargetPayload*);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_128(const SourceShape* first, const TargetShape* second)
{
    if (first->header.HasLocalOrigin() && second->header.HasLocalOrigin()) {
        const TargetPayload& relativeTo = second->payload;
        const SourcePayload& source = first->payload;
        const Point3 relativeOrigin = source.origin - relativeTo.origin;
        SourceShape local = {
            { 0, CombatMathUtilities_ShapeT_uiShapeType_10, 0 },
            {
                source.shapeId, source.materialId, source.radius,
                { source.axis.x, source.axis.y, source.axis.z },
                { source.extent.x, source.extent.y, source.extent.z },
                { relativeOrigin.x, relativeOrigin.y, relativeOrigin.z }
            }
        };
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_134(&local, &relativeTo);
    }

    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_115(first, second);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_128

// @f4 0x1409aae50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_129 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409aae50_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aae50_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409aae50_Vec3 pos;
};

struct _1409aae50_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409aae50_Vec3 pos;
};

struct _1409aae50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aae50_InnerA inner;
};

struct _1409aae50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409aae50_InnerB inner;
};

struct _1409aae50_Query {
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
    _1409aae50_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_135(_1409aae50_Query* q, const _1409aae50_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_116(const _1409aae50_ShapeA* a, const _1409aae50_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aae50_ShapeA* a, const _1409aae50_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aae50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aae50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_135(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_116(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_129

// @f4 0x1409aaf40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_130 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409aaf40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aaf40_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409aaf40_Vec3 pos;
};

struct _1409aaf40_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409aaf40_Vec3 pos;
};

struct _1409aaf40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaf40_InnerA inner;
};

struct _1409aaf40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaf40_InnerB inner;
};

struct _1409aaf40_Query {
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
    _1409aaf40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_136(_1409aaf40_Query* q, const _1409aaf40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_117(const _1409aaf40_ShapeA* a, const _1409aaf40_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aaf40_ShapeA* a, const _1409aaf40_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aaf40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aaf40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_136(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_117(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_130

// @f4 0x1409ab020
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_131 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab020_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab020_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab020_Vec3 pos;
};

struct _1409ab020_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409ab020_Vec3 pos;
};

struct _1409ab020_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab020_InnerA inner;
};

struct _1409ab020_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab020_InnerB inner;
};

struct _1409ab020_Query {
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
    _1409ab020_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_137(_1409ab020_Query* q, const _1409ab020_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_118(const _1409ab020_ShapeA* a, const _1409ab020_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab020_ShapeA* a, const _1409ab020_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab020_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab020_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_137(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_118(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_131

// @f4 0x1409ab100
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_132 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab100_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab100_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab100_Vec3 pos;
};

struct _1409ab100_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409ab100_Vec3 pos;
};

struct _1409ab100_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab100_InnerA inner;
};

struct _1409ab100_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab100_InnerB inner;
};

struct _1409ab100_Query {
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
    _1409ab100_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_138(_1409ab100_Query* q, const _1409ab100_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_119(const _1409ab100_ShapeA* a, const _1409ab100_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab100_ShapeA* a, const _1409ab100_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab100_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab100_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_138(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_119(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_132

// @f4 0x1409ab1e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_133 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab1e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab1e0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab1e0_Vec3 pos;
};

struct _1409ab1e0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409ab1e0_Vec3 pos;
};

struct _1409ab1e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab1e0_InnerA inner;
};

struct _1409ab1e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab1e0_InnerB inner;
};

struct _1409ab1e0_Query {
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
    _1409ab1e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_139(_1409ab1e0_Query* q, const _1409ab1e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_120(const _1409ab1e0_ShapeA* a, const _1409ab1e0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab1e0_ShapeA* a, const _1409ab1e0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab1e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab1e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_139(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_120(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_133

// @f4 0x1409ab2c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_134 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab2c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab2c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab2c0_Vec3 pos;
};

struct _1409ab2c0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409ab2c0_Vec3 pos;
};

struct _1409ab2c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab2c0_InnerA inner;
};

struct _1409ab2c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab2c0_InnerB inner;
};

struct _1409ab2c0_Query {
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
    _1409ab2c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_127(_1409ab2c0_Query* q, const _1409ab2c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_121(const _1409ab2c0_ShapeA* a, const _1409ab2c0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab2c0_ShapeA* a, const _1409ab2c0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab2c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab2c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_127(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_121(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_134

// @f4 0x1409ab3a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_135 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab3a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab3a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab3a0_Vec3 pos;
};

struct _1409ab3a0_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409ab3a0_Vec3 pos;
};

struct _1409ab3a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab3a0_InnerA inner;
};

struct _1409ab3a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409ab3a0_InnerB inner;
};

struct _1409ab3a0_Query {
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
    _1409ab3a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_128(_1409ab3a0_Query* q, const _1409ab3a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_122(const _1409ab3a0_ShapeA* a, const _1409ab3a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab3a0_ShapeA* a, const _1409ab3a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab3a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab3a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_128(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_122(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_135

// @f4 0x1409ab480
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_136 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab480_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab480_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab480_Vec3 pos;
};

struct _1409ab480_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409ab480_Vec3 pos;
};

struct _1409ab480_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab480_InnerA inner;
};

struct _1409ab480_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab480_InnerB inner;
};

struct _1409ab480_Query {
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
    _1409ab480_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_129(_1409ab480_Query* q, const _1409ab480_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_123(const _1409ab480_ShapeA* a, const _1409ab480_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab480_ShapeA* a, const _1409ab480_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab480_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab480_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_129(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_123(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_136

// @f4 0x1409ab560
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_137 {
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

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_124(const SourceShape*, const TargetShape*);
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_130(const SourceShape*, const TargetPayload*);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_137(const SourceShape* first, const TargetShape* second)
{
    if (first->header.HasLocalOrigin() && second->header.HasLocalOrigin()) {
        const TargetPayload& relativeTo = second->payload;
        const SourcePayload& source = first->payload;
        const Point3 relativeOrigin = source.origin - relativeTo.origin;
        SourceShape local = {
            { 0, CombatMathUtilities_ShapeT_uiShapeType_10, 0 },
            {
                source.shapeId, source.materialId, source.radius,
                { source.axis.x, source.axis.y, source.axis.z },
                { source.extent.x, source.extent.y, source.extent.z },
                { relativeOrigin.x, relativeOrigin.y, relativeOrigin.z }
            }
        };
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_130(&local, &relativeTo);
    }

    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_124(first, second);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_137

// @f4 0x1409ab640
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_138 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab640_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab640_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab640_Vec3 pos;
};

struct _1409ab640_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409ab640_Vec3 pos;
};

struct _1409ab640_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab640_InnerA inner;
};

struct _1409ab640_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab640_InnerB inner;
};

struct _1409ab640_Query {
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
    _1409ab640_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_131(_1409ab640_Query* q, const _1409ab640_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_125(const _1409ab640_ShapeA* a, const _1409ab640_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab640_ShapeA* a, const _1409ab640_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab640_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab640_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_131(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_125(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_138

// @f4 0x1409ab720
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_139 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab720_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab720_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab720_Vec3 pos;
};

struct _1409ab720_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409ab720_Vec3 pos;
};

struct _1409ab720_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab720_InnerA inner;
};

struct _1409ab720_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab720_InnerB inner;
};

struct _1409ab720_Query {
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
    _1409ab720_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_132(_1409ab720_Query* q, const _1409ab720_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_126(const _1409ab720_ShapeA* a, const _1409ab720_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab720_ShapeA* a, const _1409ab720_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab720_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab720_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_132(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_126(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_139

// @f4 0x1409ab800
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_140 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_10;

struct _1409ab800_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab800_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab800_Vec3 pos;
};

struct _1409ab800_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409ab800_Vec3 pos;
};

struct _1409ab800_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab800_InnerA inner;
};

struct _1409ab800_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab800_InnerB inner;
};

struct _1409ab800_Query {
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
    _1409ab800_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_7(_1409ab800_Query* q, const _1409ab800_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_7(const _1409ab800_ShapeA* a, const _1409ab800_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab800_ShapeA* a, const _1409ab800_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab800_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab800_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_10;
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
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_7(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_7(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_140

// @f4 0x1409ab8e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_141 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_127();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_141(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_127();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_141

// @f4 0x1409ab8f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_142 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_128();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_142(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_128();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_142

// @f4 0x1409ab900
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_143 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_129();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_143(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_129();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_143

// @f4 0x1409ab910
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_144 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_130();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_144(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_130();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_144

// @f4 0x1409ab920
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_145 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_131();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_145(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_131();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_145

// @f4 0x1409ab930
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_146 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_132();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_146(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_132();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_146

// @f4 0x1409ab940
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_147 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_7();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_147(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_7();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_147

// @f4 0x1409ab950
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_148 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409ab950_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab950_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409ab950_Vec3 pos;
};

struct _1409ab950_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409ab950_Vec3 pos;
};

struct _1409ab950_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab950_InnerA inner;
};

struct _1409ab950_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab950_InnerB inner;
};

struct _1409ab950_Query {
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
    _1409ab950_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_146(_1409ab950_Query* q, const _1409ab950_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_133(const _1409ab950_ShapeA* a, const _1409ab950_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ab950_ShapeA* a, const _1409ab950_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ab950_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab950_Query q;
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
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_146(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_133(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_148

// @f4 0x1409aba20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_149 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409aba20_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aba20_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409aba20_Vec3 pos;
};

struct _1409aba20_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409aba20_Vec3 pos;
};

struct _1409aba20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aba20_InnerA inner;
};

struct _1409aba20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aba20_InnerB inner;
};

struct _1409aba20_Query {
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
    _1409aba20_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_148(_1409aba20_Query* q, const _1409aba20_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_134(const _1409aba20_ShapeA* a, const _1409aba20_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aba20_ShapeA* a, const _1409aba20_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aba20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aba20_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_148(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_134(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_149

// @f4 0x1409abaf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_150 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409abaf0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abaf0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abaf0_Vec3 pos;
};

struct _1409abaf0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409abaf0_Vec3 pos;
};

struct _1409abaf0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abaf0_InnerA inner;
};

struct _1409abaf0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409abaf0_InnerB inner;
};

struct _1409abaf0_Query {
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
    _1409abaf0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_156(_1409abaf0_Query* q, const _1409abaf0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_135(const _1409abaf0_ShapeA* a, const _1409abaf0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409abaf0_ShapeA* a, const _1409abaf0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abaf0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abaf0_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_156(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_135(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_150

// @f4 0x1409abbd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_151 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409abbd0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abbd0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abbd0_Vec3 pos;
};

struct _1409abbd0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409abbd0_Vec3 pos;
};

struct _1409abbd0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abbd0_InnerA inner;
};

struct _1409abbd0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abbd0_InnerB inner;
};

struct _1409abbd0_Query {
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
    _1409abbd0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_157(_1409abbd0_Query* q, const _1409abbd0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_136(const _1409abbd0_ShapeA* a, const _1409abbd0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409abbd0_ShapeA* a, const _1409abbd0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abbd0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abbd0_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_157(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_136(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_151

// @f4 0x1409abca0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_152 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409abca0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abca0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abca0_Vec3 pos;
};

struct _1409abca0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409abca0_Vec3 pos;
};

struct _1409abca0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abca0_InnerA inner;
};

struct _1409abca0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abca0_InnerB inner;
};

struct _1409abca0_Query {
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
    _1409abca0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_158(_1409abca0_Query* q, const _1409abca0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_137(const _1409abca0_ShapeA* a, const _1409abca0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409abca0_ShapeA* a, const _1409abca0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abca0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abca0_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_158(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_137(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_152
