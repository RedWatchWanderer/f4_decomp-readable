// Functions of bspathfinding/MovementUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1424ec270
namespace ns_MovementUtils_CalcTimeDeltaAdjustedGain {
extern const float real_3f800000;  // the upper limit
extern const float real_41f00000;  // a scale factor

// Returns the product of the two values and the scale real_41f00000, clamped to [0, real_3f800000].
float MovementUtils_CalcTimeDeltaAdjustedGain(float first, float second)
{
    float value = first * second * real_41f00000;
    if (value > real_3f800000) {
        return real_3f800000;
    }
    if (value >= 0.0f) {
        return value;
    }
    return 0.0f;
}
}   // namespace ns_MovementUtils_CalcTimeDeltaAdjustedGain

// @f4 0x1424ec2a0
namespace ns_MovementUtils_InterpolateValue {
// Linear interpolation from start to end by t.
float MovementUtils_InterpolateValue(float start, float end, float t)
{
    return (end - start) * t + start;
}
}   // namespace ns_MovementUtils_InterpolateValue

// @f4 0x1424ec2c0
namespace ns_MovementUtils_InterpolateVector {
struct Vector3
{
    float x;
    float y;
    float z;
};

void MovementUtils_InterpolateVector(const Vector3& start, const Vector3& end, float weight, Vector3* result)
{
    result->x = (end.x - start.x) * weight + start.x;
    result->y = (end.y - start.y) * weight + start.y;
    result->z = (end.z - start.z) * weight + start.z;
}
}   // namespace ns_MovementUtils_InterpolateVector

// @f4 0x1424ec310
namespace ns_CheckIntersectionParameter {
// src: REASONED lowers the stored value only for a nonnegative candidate.
void LowerValueIfNonnegative(float candidate, float* value) {
    if (candidate >= 0.0f) {
        if (candidate >= *value) {
            candidate = *value;
        }
        *value = candidate;
    }
}
}   // namespace ns_CheckIntersectionParameter

// @f4 0x1424ec330
namespace ns_MovementUtils_ClampEulerAngleVector {
struct Vec3
{
	float x, y, z;
};

static inline float Clamp(float a, float l)
{
	float nl = -l;
	if (a > l)
		return l;
	if (!(a >= nl))
		return nl;
	return a;
}

void MovementUtils_ClampEulerAngleVector(const Vec3* v, const Vec3* limit, Vec3* out)
{
	out->x = Clamp(v->x, limit->x);
	out->y = Clamp(v->y, limit->y);
	out->z = Clamp(v->z, limit->z);
}
}   // namespace ns_MovementUtils_ClampEulerAngleVector

// @f4 0x1424ec3c0
namespace ns_MovementVector_SetDirectionAndSpeed_NiPoint3_float {
extern "C" float atan2f(float, float);

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1424ec3c0
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed) {
    // Q14: The two independent horizontal components are read in y, x order.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const float z = arDirection.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
    fSpeed = afSpeed;
}
}   // namespace ns_MovementVector_SetDirectionAndSpeed_NiPoint3_float
