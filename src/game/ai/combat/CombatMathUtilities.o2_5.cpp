// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x1409b0020
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_257 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b0020_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0020_InnerA {
    uint32_t u04;
    _1409b0020_Vec3 v08;
    _1409b0020_Vec3 pos;
};

struct _1409b0020_InnerB;

struct _1409b0020_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0020_InnerA inner;
};

struct _1409b0020_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409b0020_Vec3 pos;
};

struct _1409b0020_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0020_InnerB inner;
};

struct _1409b0020_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0020_Vec3 v08;
    _1409b0020_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_264(_1409b0020_Query* q, const _1409b0020_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_230(const _1409b0020_ShapeA* a, const _1409b0020_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0020_ShapeA* a, const _1409b0020_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b0020_Vec3 v08 = a->inner.v08;
        _1409b0020_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0020_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_264(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_230(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_257

// @f4 0x1409b00d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_258 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b00d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b00d0_InnerA {
    uint32_t u04;
    _1409b00d0_Vec3 v08;
    _1409b00d0_Vec3 pos;
};

struct _1409b00d0_InnerB;

struct _1409b00d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b00d0_InnerA inner;
};

struct _1409b00d0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409b00d0_Vec3 pos;
};

struct _1409b00d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b00d0_InnerB inner;
};

struct _1409b00d0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b00d0_Vec3 v08;
    _1409b00d0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_265(_1409b00d0_Query* q, const _1409b00d0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_231(const _1409b00d0_ShapeA* a, const _1409b00d0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b00d0_ShapeA* a, const _1409b00d0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b00d0_Vec3 v08 = a->inner.v08;
        _1409b00d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b00d0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_265(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_231(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_258

// @f4 0x1409b0180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_259 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b0180_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0180_InnerA {
    uint32_t u04;
    _1409b0180_Vec3 v08;
    _1409b0180_Vec3 pos;
};

struct _1409b0180_InnerB;

struct _1409b0180_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0180_InnerA inner;
};

struct _1409b0180_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409b0180_Vec3 pos;
};

struct _1409b0180_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0180_InnerB inner;
};

struct _1409b0180_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0180_Vec3 v08;
    _1409b0180_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_253(_1409b0180_Query* q, const _1409b0180_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_232(const _1409b0180_ShapeA* a, const _1409b0180_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0180_ShapeA* a, const _1409b0180_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b0180_Vec3 v08 = a->inner.v08;
        _1409b0180_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0180_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_253(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_232(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_259

// @f4 0x1409b0230
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_260 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b0230_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0230_InnerA {
    uint32_t u04;
    _1409b0230_Vec3 v08;
    _1409b0230_Vec3 pos;
};

struct _1409b0230_InnerB;

struct _1409b0230_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0230_InnerA inner;
};

struct _1409b0230_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409b0230_Vec3 pos;
};

struct _1409b0230_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0230_InnerB inner;
};

struct _1409b0230_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0230_Vec3 v08;
    _1409b0230_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_266(_1409b0230_Query* q, const _1409b0230_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_233(const _1409b0230_ShapeA* a, const _1409b0230_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0230_ShapeA* a, const _1409b0230_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b0230_Vec3 v08 = a->inner.v08;
        _1409b0230_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0230_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_266(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_233(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_260

// @f4 0x1409b02e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_261 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b02e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b02e0_InnerA {
    uint32_t u04;
    _1409b02e0_Vec3 v08;
    _1409b02e0_Vec3 pos;
};

struct _1409b02e0_InnerB;

struct _1409b02e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b02e0_InnerA inner;
};

struct _1409b02e0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409b02e0_Vec3 pos;
};

struct _1409b02e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b02e0_InnerB inner;
};

struct _1409b02e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b02e0_Vec3 v08;
    _1409b02e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_239(_1409b02e0_Query* q, const _1409b02e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_234(const _1409b02e0_ShapeA* a, const _1409b02e0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b02e0_ShapeA* a, const _1409b02e0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b02e0_Vec3 v08 = a->inner.v08;
        _1409b02e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b02e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_239(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_234(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_261

// @f4 0x1409b0390
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_262 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b0390_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0390_InnerA {
    uint32_t u04;
    _1409b0390_Vec3 v08;
    _1409b0390_Vec3 pos;
};

struct _1409b0390_InnerB;

struct _1409b0390_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0390_InnerA inner;
};

struct _1409b0390_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409b0390_Vec3 pos;
};

struct _1409b0390_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409b0390_InnerB inner;
};

struct _1409b0390_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0390_Vec3 v08;
    _1409b0390_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_240(_1409b0390_Query* q, const _1409b0390_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_235(const _1409b0390_ShapeA* a, const _1409b0390_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0390_ShapeA* a, const _1409b0390_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b0390_Vec3 v08 = a->inner.v08;
        _1409b0390_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0390_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_240(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_235(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_262

// @f4 0x1409b0440
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_263 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _1409b0440_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0440_InnerA {
    uint32_t u04;
    _1409b0440_Vec3 v08;
    _1409b0440_Vec3 pos;
};

struct _1409b0440_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409b0440_Vec3 pos;
};

struct _1409b0440_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0440_InnerA inner;
};

struct _1409b0440_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0440_InnerB inner;
};

struct _1409b0440_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0440_Vec3 v08;
    _1409b0440_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_241(_1409b0440_Query* q, const _1409b0440_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_236(const _1409b0440_ShapeA* a, const _1409b0440_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0440_ShapeA* a, const _1409b0440_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b0440_Vec3 v08 = a->inner.v08;
        _1409b0440_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0440_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_241(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_236(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_263

// @f4 0x1409b04f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_264 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b04f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b04f0_InnerA {
    uint32_t u04;
    _1409b04f0_Vec3 v08;
    _1409b04f0_Vec3 pos;
};

struct _1409b04f0_InnerB;

struct _1409b04f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b04f0_InnerA inner;
};

struct _1409b04f0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409b04f0_Vec3 pos;
};

struct _1409b04f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b04f0_InnerB inner;
};

struct _1409b04f0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b04f0_Vec3 v08;
    _1409b04f0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_242(_1409b04f0_Query* q, const _1409b04f0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_237(const _1409b04f0_ShapeA* a, const _1409b04f0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b04f0_ShapeA* a, const _1409b04f0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b04f0_Vec3 v08 = a->inner.v08;
        _1409b04f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b04f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_242(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_237(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_264

// @f4 0x1409b05a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_265 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6_address;

struct _1409b05a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b05a0_InnerA {
    uint32_t u04;
    _1409b05a0_Vec3 v08;
    _1409b05a0_Vec3 pos;
};

struct _1409b05a0_InnerB;

struct _1409b05a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b05a0_InnerA inner;
};

struct _1409b05a0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409b05a0_Vec3 pos;
};

struct _1409b05a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b05a0_InnerB inner;
};

struct _1409b05a0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b05a0_Vec3 v08;
    _1409b05a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_243(_1409b05a0_Query* q, const _1409b05a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_238(const _1409b05a0_ShapeA* a, const _1409b05a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b05a0_ShapeA* a, const _1409b05a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409b05a0_Vec3 v08 = a->inner.v08;
        _1409b05a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b05a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_243(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_238(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_265

// @f4 0x1409b0650
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_266 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6_address;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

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
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6_address; } };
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
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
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
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0650
template <>
bool CheckIntersectionDispatcher<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Point>& s1 = static_cast<const SweptShape<Point>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Point> rel(s1.mShape, s1.Translation - s2.Translation);
        return CheckIntersectionSweptSphere2(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_266

// @f4 0x1409b07c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_267 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_239();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_267(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_239();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_267

// @f4 0x1409b07d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_268 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_240();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_268(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_240();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_268

// @f4 0x1409b07e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_269 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_241();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_269(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_241();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_269

// @f4 0x1409b07f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_270 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_242();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_270(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_242();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_270

// @f4 0x1409b0800
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_271 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_243();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_271(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_243();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_271

// @f4 0x1409b0810
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_272 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_244();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_272(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_244();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_272

// @f4 0x1409b0820
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_273 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_13();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_273(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_13();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_273

// @f4 0x1409b0830
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_274 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6_address;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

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
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6_address; } };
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
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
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
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0830
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        return CheckIntersectionSweptSphere2(SweptShape<Sphere>(s1.mShape, s1.Translation - s2.Translation), s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_274

// @f4 0x1409b09b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_275 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

struct _1409b09b0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b09b0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b09b0_Vec3 pos;
};

struct _1409b09b0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409b09b0_Vec3 pos;
};

struct _1409b09b0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b09b0_InnerA inner;
};

struct _1409b09b0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b09b0_InnerB inner;
};

struct _1409b09b0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b09b0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_282(_1409b09b0_Query* q, const _1409b09b0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_13(const _1409b09b0_ShapeA* a, const _1409b09b0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b09b0_ShapeA* a, const _1409b09b0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b09b0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b09b0_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_282(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_13(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_275

// @f4 0x1409b0a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_276 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

struct _1409b0a70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0a70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0a70_Vec3 pos;
};

struct _1409b0a70_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409b0a70_Vec3 pos;
};

struct _1409b0a70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0a70_InnerA inner;
};

struct _1409b0a70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409b0a70_InnerB inner;
};

struct _1409b0a70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0a70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_283(_1409b0a70_Query* q, const _1409b0a70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_14(const _1409b0a70_ShapeA* a, const _1409b0a70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0a70_ShapeA* a, const _1409b0a70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0a70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0a70_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_283(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_14(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_276

// @f4 0x1409b0b30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_277 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

struct _1409b0b30_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0b30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0b30_Vec3 pos;
};

struct _1409b0b30_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409b0b30_Vec3 pos;
};

struct _1409b0b30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0b30_InnerA inner;
};

struct _1409b0b30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0b30_InnerB inner;
};

struct _1409b0b30_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0b30_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_284(_1409b0b30_Query* q, const _1409b0b30_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_15(const _1409b0b30_ShapeA* a, const _1409b0b30_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0b30_ShapeA* a, const _1409b0b30_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0b30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0b30_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_284(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_15(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_277

// @f4 0x1409b0bf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_278 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

struct _1409b0bf0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0bf0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0bf0_Vec3 pos;
};

struct _1409b0bf0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409b0bf0_Vec3 pos;
};

struct _1409b0bf0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0bf0_InnerA inner;
};

struct _1409b0bf0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0bf0_InnerB inner;
};

struct _1409b0bf0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0bf0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_285(_1409b0bf0_Query* q, const _1409b0bf0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_16(const _1409b0bf0_ShapeA* a, const _1409b0bf0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0bf0_ShapeA* a, const _1409b0bf0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0bf0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0bf0_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_285(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_16(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_278

// @f4 0x1409b0cb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_279 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

struct _1409b0cb0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0cb0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0cb0_Vec3 pos;
};

struct _1409b0cb0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409b0cb0_Vec3 pos;
};

struct _1409b0cb0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0cb0_InnerA inner;
};

struct _1409b0cb0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0cb0_InnerB inner;
};

struct _1409b0cb0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0cb0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_286(_1409b0cb0_Query* q, const _1409b0cb0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_17(const _1409b0cb0_ShapeA* a, const _1409b0cb0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0cb0_ShapeA* a, const _1409b0cb0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0cb0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0cb0_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_286(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_17(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_279

// @f4 0x1409b0d70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_280 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

struct _1409b0d70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0d70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0d70_Vec3 pos;
};

struct _1409b0d70_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409b0d70_Vec3 pos;
};

struct _1409b0d70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0d70_InnerA inner;
};

struct _1409b0d70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0d70_InnerB inner;
};

struct _1409b0d70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0d70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_287(_1409b0d70_Query* q, const _1409b0d70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_18(const _1409b0d70_ShapeA* a, const _1409b0d70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0d70_ShapeA* a, const _1409b0d70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0d70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0d70_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_287(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_18(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_280

// @f4 0x1409b0e30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_281 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType;

struct _1409b0e30_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0e30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0e30_Vec3 pos;
};

struct _1409b0e30_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409b0e30_Vec3 pos;
};

struct _1409b0e30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0e30_InnerA inner;
};

struct _1409b0e30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0e30_InnerB inner;
};

struct _1409b0e30_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0e30_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_274(_1409b0e30_Query* q, const _1409b0e30_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_19(const _1409b0e30_ShapeA* a, const _1409b0e30_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409b0e30_ShapeA* a, const _1409b0e30_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0e30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0e30_Query q;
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
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_274(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_19(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_281

// @f4 0x1409b0ef0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_282 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6_address;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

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
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6_address; } };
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
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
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

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0ef0
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<AABB> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<AABB>& s2 = static_cast<const SweptShape<AABB>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, AABB>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<AABB> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_282

// @f4 0x1409b1010
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_283 {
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

void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Box(CapsuleShape* a_capsule, QueryTarget70Part* a_target);
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_21(CapsuleQuery* a_shape, QueryTarget70* a_target);

// When both are active, queries a capsule from the shape's start to its end placed relative to the target (header
// kind 0, flag from the global setting); otherwise falls back to CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_21.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_283(CapsuleQuery* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		NiBound bound = a_shape->m_bound;
		CapsuleShape capsule(bound.m_center, bound.m_center + (a_shape->m_end - a_target->m_position), bound.m_radius);
		CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Box(&capsule, &a_target->m_part);
	}
	else
	{
		CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_21(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_283

// @f4 0x1409b1130
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_284 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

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
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6; } };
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
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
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
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1130
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Capsule>& s2 = static_cast<const SweptShape<Capsule>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Capsule>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_284

// @f4 0x1409b1260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_285 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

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
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6; } };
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
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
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

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1260
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Cone> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Cone>& s2 = static_cast<const SweptShape<Cone>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Cone>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Cone> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_285

// @f4 0x1409b1380
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_286 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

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
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6; } };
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
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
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

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1380
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<HalfSpace> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<HalfSpace>& s2 = static_cast<const SweptShape<HalfSpace>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, HalfSpace>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<HalfSpace> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_286

// @f4 0x1409b14a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_287 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_6;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_12;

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
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6; } };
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
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_12; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_3; } };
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
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b14a0
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Point>& s2 = static_cast<const SweptShape<Point>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Point>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_287

// @f4 0x1409b15d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_288 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_25();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_288(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_25();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_288

// @f4 0x1409b15e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_289 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_26();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_289(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_26();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_289

// @f4 0x1409b15f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_290 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_27();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_290(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_27();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_290

// @f4 0x1409b1600
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_291 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_28();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_291(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_28();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_291

// @f4 0x1409b1610
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_292 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_29();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_292(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_29();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_292

// @f4 0x1409b1620
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_293 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_30();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_293(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_30();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_293

// @f4 0x1409b1630
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_294 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_14();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_294(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_14();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_294

// @f4 0x1409b1640
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_295 {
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

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<AABB, AABB>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const AABB& box = static_cast<const AABB&>(shapeA);
    const AABB& otherBox = static_cast<const AABB&>(shapeB);
    if (otherBox.minimum.x > box.maximum.x || !(otherBox.maximum.x >= box.minimum.x) ||
        otherBox.minimum.y > box.maximum.y || !(otherBox.maximum.y >= box.minimum.y) ||
        otherBox.minimum.z > box.maximum.z || !(otherBox.maximum.z >= box.minimum.z))
        return false;
    return true;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_295

// @f4 0x1409b1690
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_296 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_246();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_296(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_246();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_296

// @f4 0x1409b16a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_297 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_247();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_297(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_247();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_297

// @f4 0x1409b16b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_298 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_248();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_298(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_248();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_298

// @f4 0x1409b16c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_299 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_249();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_299(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_249();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_299

// @f4 0x1409b16d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_300 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_250();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_300(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_250();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_300

// @f4 0x1409b16e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_301 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_251();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_301(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_251();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_301

// @f4 0x1409b16f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_302 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_252();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_302(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_252();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_302

// @f4 0x1409b1700
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_303 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_253();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_303(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_253();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_303

// @f4 0x1409b1710
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_304 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_254();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_304(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_254();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_304

// @f4 0x1409b1720
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_305 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_255();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_305(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_255();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_305

// @f4 0x1409b1730
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_306 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_256();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_306(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_256();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_306

// @f4 0x1409b1740
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_307 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_257();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_307(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_257();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_307

// @f4 0x1409b1750
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_308 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_258();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_308(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_258();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_308

// @f4 0x1409b1760
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_309 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_31();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_309(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_31();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_309

// @f4 0x1409b1770
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_310 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_310(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_310

// @f4 0x1409b1780
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_311 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_311(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_311

// @f4 0x1409b1790
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_312 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_312(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_312

// @f4 0x1409b17a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_313 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_313(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_313

// @f4 0x1409b17f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_315 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_315(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_315

// @f4 0x1409b1820
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_316 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_316(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_316

// @f4 0x1409b1830
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_317 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_259();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_317(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_259();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_317

// @f4 0x1409b1840
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_318 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_260();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_318(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_260();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_318

// @f4 0x1409b1850
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_319 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_261();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_319(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_261();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_319

// @f4 0x1409b1860
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_320 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_262();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_320(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_262();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_320

// @f4 0x1409b1870
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_321 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_263();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_321(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_263();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_321

// @f4 0x1409b1880
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_322 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_264();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_322(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_264();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_322

// @f4 0x1409b1890
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_323 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_265();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_323(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_265();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_323

// @f4 0x1409b18a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_324 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_266();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_324(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_266();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_324

// @f4 0x1409b18b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_325 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_267();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_325(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_267();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_325

// @f4 0x1409b18c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_326 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_268();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_326(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_268();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_326

// @f4 0x1409b18d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_327 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_269();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_327(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_269();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_327

// @f4 0x1409b18e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_328 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_270();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_328(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_270();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_328

// @f4 0x1409b18f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_329 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_271();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_329(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_271();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_329

// @f4 0x1409b1900
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_330 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_32();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_330(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_32();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_330

// @f4 0x1409b1910
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_331 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_331(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_331

// @f4 0x1409b1920
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_332 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_332(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_332

// @f4 0x1409b1930
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_333 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_333(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_333

// @f4 0x1409b1940
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_334 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_334(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_334

// @f4 0x1409b1950
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_335 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_335(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_335

// @f4 0x1409b1960
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_336 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_336(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_336

// @f4 0x1409b1990
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_337 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_337(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_337

// @f4 0x1409b19d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_338 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_272();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_338(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_272();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_338

// @f4 0x1409b19e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_339 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_273();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_339(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_273();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_339

// @f4 0x1409b19f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_340 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_274();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_340(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_274();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_340

// @f4 0x1409b1a00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_341 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_275();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_341(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_275();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_341

// @f4 0x1409b1a10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_342 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_276();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_342(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_276();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_342

// @f4 0x1409b1a20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_343 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_277();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_343(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_277();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_343

// @f4 0x1409b1a30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_344 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_278();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_344(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_278();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_344

// @f4 0x1409b1a40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_345 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_279();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_345(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_279();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_345

// @f4 0x1409b1a50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_346 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_280();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_346(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_280();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_346

// @f4 0x1409b1a60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_347 {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CheckIntersection_CombatMathUtilities(void*, void*);

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_347(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_347

// @f4 0x1409b1a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_348 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_281();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_348(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_281();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_348

// @f4 0x1409b1a80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_349 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_282();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_349(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_282();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_349

// @f4 0x1409b1a90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_350 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_283();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_350(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_283();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_350

// @f4 0x1409b1aa0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_351 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_33();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_351(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_33();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_351

// @f4 0x1409b1ab0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_352 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_352(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_352

// @f4 0x1409b1ac0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_353 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_353(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_353

// @f4 0x1409b1ad0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_354 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_354(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_354

// @f4 0x1409b1ae0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_355 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_355(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_355

// @f4 0x1409b1af0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_356 {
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
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_356(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_356

// @f4 0x1409b1b20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_357 {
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
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_357(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_357

// @f4 0x1409b1b60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_358 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_358(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_358

// @f4 0x1409b1b70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_359 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_285();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_359(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_285();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_359

// @f4 0x1409b1b80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_360 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_286();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_360(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_286();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_360

// @f4 0x1409b1b90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_361 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_287();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_361(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_287();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_361

// @f4 0x1409b1ba0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_362 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_288();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_362(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_288();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_362

// @f4 0x1409b1bb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_363 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_289();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_363(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_289();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_363

// @f4 0x1409b1bc0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_364 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_290();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_364(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_290();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_364

// @f4 0x1409b1bd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_365 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_291();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_365(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_291();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_365

// @f4 0x1409b1be0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_366 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_292();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_366(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_292();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_366

// @f4 0x1409b1bf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_367 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_293();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_367(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_293();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_367

// @f4 0x1409b1c00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_368 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_294();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_368(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_294();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_368

// @f4 0x1409b1c10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_369 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_295();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_369(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_295();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_369

// @f4 0x1409b1c20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_370 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_296();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_370(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_296();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_370

// @f4 0x1409b1c30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_371 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_297();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_371(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_297();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_371

// @f4 0x1409b1c40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_372 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_34();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_372(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_34();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_372

// @f4 0x1409b1c50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_373 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_373(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_373

// @f4 0x1409b1c60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_374 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_374(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_374

// @f4 0x1409b1c70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_375 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_375(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_375

// @f4 0x1409b1c80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_376 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_376(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_376

// @f4 0x1409b1c90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_377 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_377(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_377

// @f4 0x1409b1ca0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_378 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_378(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_378

// @f4 0x1409b1cd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_379 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_379(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_379

// @f4 0x1409b1ce0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_380 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_298();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_380(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_298();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_380

// @f4 0x1409b1cf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_381 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_299();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_381(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_299();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_381

// @f4 0x1409b1d00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_382 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_300();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_382(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_300();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_382

// @f4 0x1409b1d10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_383 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_301();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_383(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_301();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_383

// @f4 0x1409b1d20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_384 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_302();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_384(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_302();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_384

// @f4 0x1409b1d30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_385 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_303();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_385(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_303();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_385

// @f4 0x1409b1d40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_386 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_304();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_386(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_304();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_386

// @f4 0x1409b1d50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_387 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_305();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_387(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_305();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_387

// @f4 0x1409b1d60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_388 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_306();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_388(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_306();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_388

// @f4 0x1409b1d70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_389 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_307();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_389(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_307();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_389

// @f4 0x1409b1d80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_390 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_308();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_390(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_308();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_390

// @f4 0x1409b1d90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_391 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_309();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_391(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_309();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_391

// @f4 0x1409b1da0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_392 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_310();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_392(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_310();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_392

// @f4 0x1409b1db0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_393 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_35();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_393(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_35();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_393

// @f4 0x1409b1dc0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_394 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_394(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_394

// @f4 0x1409b1dd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_395 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_395(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_395

// @f4 0x1409b1de0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_396 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_396(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_396

// @f4 0x1409b1df0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_397 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_397(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_397

// @f4 0x1409b1e70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_400 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_400(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_400

// @f4 0x1409b1e80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_401 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_311();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_401(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_311();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_401

// @f4 0x1409b1e90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_402 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_312();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_402(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_312();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_402

// @f4 0x1409b1ea0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_403 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_313();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_403(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_313();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_403

// @f4 0x1409b1eb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_404 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_314();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_404(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_314();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_404

// @f4 0x1409b1ec0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_405 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_315();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_405(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_315();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_405

// @f4 0x1409b1ed0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_406 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_316();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_406(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_316();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_406

// @f4 0x1409b1ee0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_407 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_317();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_407(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_317();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_407

// @f4 0x1409b1ef0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_408 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_318();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_408(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_318();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_408

// @f4 0x1409b1f00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_409 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_319();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_409(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_319();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_409

// @f4 0x1409b1f10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_410 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_320();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_410(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_320();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_410

// @f4 0x1409b1f20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_411 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_321();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_411(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_321();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_411

// @f4 0x1409b1f30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_412 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_322();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_412(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_322();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_412

// @f4 0x1409b1f40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_413 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_323();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_413(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_323();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_413

// @f4 0x1409b1f50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_414 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_36();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_414(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_36();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_414

// @f4 0x1409b1fa0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_416 {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Point(void*, void*);

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_416(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Point(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_416

// @f4 0x1409b1fb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_417 {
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
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_417(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_417

// @f4 0x1409b1ff0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_418 {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point(void*, void*);

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_418(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_418
