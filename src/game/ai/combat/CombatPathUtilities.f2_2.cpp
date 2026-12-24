// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1411f9780
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPathingSolution_FindClosestPoint {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static const float kMaxFloat = FLT_MAX;
extern unsigned iCombatPathingSplineSubSegmentCount_uValue_str;

class BSPathingSpline {
  public:
    NiPoint3 cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
    BSPathingSpline()
        : cubic(NiPoint3::ZERO), quadratic(NiPoint3::ZERO), linear(NiPoint3::ZERO), origin(NiPoint3::ZERO),
          displacement(NiPoint3::ZERO), inversePlanarLengthSquared(FLT_MAX) {}

    void Evaluate(float t, NiPoint3& point) const {
        point = ((cubic * t + quadratic) * t + linear) * t;
        if (inversePlanarLengthSquared != kMaxFloat) {
            point.z = (point.x * displacement.x + point.y * displacement.y) * displacement.z *
                      inversePlanarLengthSquared;
        }
        point += origin;
    }
};

// SetKeys receives the spline as its first argument before the two position and tangent pairs.
// @f4-second-body 0x1400dce30
void BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool(BSPathingSpline* self, const NiPoint3& arLocation1, const NiPoint3& arTangent1,
                   const NiPoint3& arLocation2, const NiPoint3& arTangent2, bool ab3DSpace) {
    self->cubic = arLocation1 * 2.0f;
    self->cubic += arLocation2 * -2.0f;
    self->cubic += arTangent1 * 1.0f;
    self->cubic += arTangent2 * 1.0f;
    self->quadratic = arLocation1 * -3.0f;
    self->quadratic += arLocation2 * 3.0f;
    self->quadratic += arTangent1 * -2.0f;
    self->quadratic += arTangent2 * -1.0f;
    self->linear = arTangent1;
    self->origin = arLocation1;
    self->displacement = arLocation2;
    self->displacement -= arLocation1;

    if (ab3DSpace) {
        self->inversePlanarLengthSquared = FLT_MAX;
        return;
    }
    const float lengthSquared = self->displacement.SqrXYLength();
    if (lengthSquared > 0.001f)
        self->inversePlanarLengthSquared = 1.0f / lengthSquared;
    else
        self->inversePlanarLengthSquared = FLT_MAX;
}

namespace CombatMathUtilities {
class LineSegment {
  public:
    NiPoint3 origin, delta;
    float lengthSquared;
    LineSegment(const NiPoint3& a, const NiPoint3& b)
        : origin(a), delta(b - a), lengthSquared(delta.Dot(delta)) {}
};
void CalculateClosestPoint(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint);
}

struct CurveKnot {
    NiPoint3 position;
    unsigned char knotData[44];
    NiPoint3 tangent;
    float parameter;
};
struct CurvePath {
    unsigned char pathData[0x90];
    CurveKnot* knots;
};
struct CurveSample {
    NiPoint3 direction, position;
    unsigned index;
    float parameter;
};
static inline float Ceiling(float value) {
    float rounded = static_cast<float>(static_cast<int>(value));
    if (rounded - value < 0.0f)
        rounded += 1.0f;
    return rounded;
}

struct CurveSearch {
    CurvePath* path;
    float firstSample;
    NiPoint3 CombatPathingSolution_FindClosestPoint(const CurveSample& sample, const NiPoint3& query) const;
};

NiPoint3 CurveSearch::CombatPathingSolution_FindClosestPoint(const CurveSample& sample, const NiPoint3& query) const {
    BSPathingSpline curve;
    float bestDistanceSquared = kMaxFloat;
    NiPoint3 nearest = sample.position;
    const unsigned key = sample.index;
    const CurveKnot* knots = path->knots;
    const CurveKnot& a = knots[key];
    const CurveKnot& b = knots[key + 1];
    BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool(&curve, a.position, a.tangent, b.position, b.tangent, false);
    NiPoint3 previous;
    curve.Evaluate(sample.parameter, previous);
    unsigned index;
    if (firstSample > 0.0f)
        index = static_cast<int>(Ceiling(firstSample));
    else
        index = 1;
    const float step = 1.0f / iCombatPathingSplineSubSegmentCount_uValue_str;
    for (; index <= iCombatPathingSplineSubSegmentCount_uValue_str; ++index) {
        float t = index * step;
        if (t >= 1.0f)
            t = 1.0f;
        NiPoint3 current;
        curve.Evaluate(t, current);
        CombatMathUtilities::LineSegment line(previous, current);
        NiPoint3 point;
        CombatMathUtilities::CalculateClosestPoint(line, query, point);
        NiPoint3 diff = point - query;
        float distanceSquared = diff.Dot(diff);
        if (distanceSquared < bestDistanceSquared) {
            nearest = point;
            bestDistanceSquared = distanceSquared;
        }
        previous = current;
    }
    return nearest;
}
}   // namespace ns_CombatPathingSolution_FindClosestPoint
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
