// Functions of bspathfinding/MovementCorrection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x142537aa0
namespace ns_MovementCorrection_ComputeCorrectionFixedDelta {
struct MovementVector {
  float x, y, z;
  MovementVector() {}
  MovementVector(float x, float y, float z) : x(x), y(y), z(z) {}

  MovementVector &operator=(const MovementVector &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  MovementVector operator+(const MovementVector &v) const {
    return MovementVector(x + v.x, y + v.y, z + v.z);
  }
};

struct MovementRotation {
  float basis[3][4];
};
struct __declspec(align(16)) PackedMovementVector {
  union {
    float coordinates[3];
    __m128 packed;
  };

  PackedMovementVector operator+(PackedMovementVector rhs) const {
    PackedMovementVector sum(*this);
    sum += rhs;
    return sum;
  }
  PackedMovementVector operator*(float scale) const {
    PackedMovementVector result;
    result.packed =
        _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
    return result;
  }

  PackedMovementVector &operator+=(PackedMovementVector rhs) {
    packed = _mm_add_ps(packed, rhs.packed);
    return *this;
  }
};

inline PackedMovementVector rotate(const MovementVector &v, const MovementRotation &m) {
  PackedMovementVector r;
  r.coordinates[0] = m.basis[0][0] * v.x + m.basis[1][0] * v.y + m.basis[2][0] * v.z;
  r.coordinates[1] = m.basis[0][1] * v.x + m.basis[1][1] * v.y + m.basis[2][1] * v.z;
  r.coordinates[2] = m.basis[0][2] * v.x + m.basis[1][2] * v.y + m.basis[2][2] * v.z;
  return r;
}

struct __declspec(align(16)) MovementTransform {
  MovementRotation rotation;
  MovementVector translation;
  float scale;
  MovementTransform() : scale(1.0f) {}
};
struct MovementActor;
struct MovementActorOperations {
  void *basicOperations[4];
  void (*getAngles)(MovementActor *, MovementVector &);
};
struct MovementActor {
  MovementActorOperations *ops;
};

extern void IMovementState_GetCCTransform(MovementActor *, MovementTransform &);
extern const MovementVector NiPoint3_ZERO_2;
struct MovementSample {
  unsigned kind;
  MovementVector position, angles, velocity, localPosition, localAngles;
  MovementVector localHeading, localVelocity, desiredRate, previousRate,
      previousDesiredRate;
  float parameters[5];
};

struct MovementDifference {
  MovementVector position, angles, positionError, angleError;
  MovementVector headingError, velocityError, rotationRateError,
      desiredRateError;
  float parameters[5];
};

bool MovementCorrection_ComputeCorrectionFixedDelta(const MovementSample *sample, MovementActor *actor,
                   MovementDifference *out) {
  MovementTransform transform;
  out->positionError = sample->position;
  IMovementState_GetCCTransform(actor, transform);
  MovementVector angles;
  actor->ops->getAngles(actor, angles);
  {
    PackedMovementVector delta;
    delta.coordinates[0] = sample->position.x;
    delta.coordinates[1] = sample->position.y;
    delta.coordinates[2] = sample->position.z;
    PackedMovementVector origin;
    origin.coordinates[0] = transform.translation.x;
    origin.coordinates[1] = transform.translation.y;
    origin.coordinates[2] = transform.translation.z;
    const __m128 result =
        (delta + (origin + rotate(sample->localPosition, transform.rotation) *
                               transform.scale)).packed;
    out->position.x = result.m128_f32[0];
    out->position.y = result.m128_f32[1];
    out->position.z = result.m128_f32[2];
  }
  out->angleError = sample->angles;
  const float upperAngle = 3.14159265358979323846f;
  const float lowerAngle = -upperAngle;
  const float revolution = upperAngle - lowerAngle;
  if (out->angleError.x > upperAngle)
    out->angleError.x =
        fmodf(out->angleError.x - lowerAngle, revolution) + lowerAngle;
  else if (out->angleError.x < lowerAngle)
    out->angleError.x =
        fmodf(out->angleError.x - lowerAngle, revolution) + upperAngle;
  if (out->angleError.y > upperAngle)
    out->angleError.y =
        fmodf(out->angleError.y - lowerAngle, revolution) + lowerAngle;
  else if (out->angleError.y < lowerAngle)
    out->angleError.y =
        fmodf(out->angleError.y - lowerAngle, revolution) + upperAngle;
  if (out->angleError.z > upperAngle)
    out->angleError.z =
        fmodf(out->angleError.z - lowerAngle, revolution) + lowerAngle;
  else if (out->angleError.z < lowerAngle)
    out->angleError.z =
        fmodf(out->angleError.z - lowerAngle, revolution) + upperAngle;

  out->angles = (angles + sample->localAngles) + sample->angles;
  for (unsigned i = 0; i < 5; ++i)
    out->parameters[i] = sample->parameters[i];
  out->headingError = NiPoint3_ZERO_2;
  out->velocityError = NiPoint3_ZERO_2;
  out->rotationRateError = NiPoint3_ZERO_2;
  out->desiredRateError = NiPoint3_ZERO_2;
  return true;
}
}   // namespace ns_MovementCorrection_ComputeCorrectionFixedDelta
