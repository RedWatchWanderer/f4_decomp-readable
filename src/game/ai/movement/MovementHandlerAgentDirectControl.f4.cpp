// Functions of game/ai/movement/MovementHandlerAgentDirectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <math.h>
#include <stdint.h>
#include "shared/IMovementControllerRegisterInterface.h"

// @f4 0x140f37e60  game/ai/movement/MovementHandlerAgentDirectControl.cpp:144
namespace ns_MovementHandlerAgentDirectControl_UpdateSmallDelta {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator*(const NiPoint3 &v) const {
    return NiPoint3(x * v.x, y * v.y, z * v.z);
  }

  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
namespace Movement {
struct MaxSpeeds {
  float Speeds[28];
};
} // namespace Movement
struct MovementHandlerAgentUpdateDataSmallDelta {
  struct Input {
    char movementState[0xc4];
    float fTimeDelta;
  } *rUpdateData;
  struct Output {
    NiPoint3 direction;
    float directionWeight;
    NiPoint3 rotationSpeed;
    float rotationWeight, fMovementSpeed;
  } *rOutputDataSoFar;
};
class IMovementState {
public:
  struct Methods {
    void *base[10];
    bool (*DoGetCurrentMaxSpeeds)(IMovementState *, Movement::MaxSpeeds &);
  } *methods;
  void GetMaxRotationSpeed(const Movement::MaxSpeeds &, NiPoint3 &) const;
};
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *controller;
  IMovementState *state;
};
class IMovementHandlerAgent {
public:
  virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &) = 0;
};
class MovementHandlerAgent : public MovementAgent,
                             public IMovementHandlerAgent {};
class MovementHandlerAgentDirectControl : public MovementHandlerAgent {
public:
  struct StateData {
    NiPoint3 MovementDirectionEuler;
    float fMovementSpeedMult;
    NiPoint3 MovementRotationSpeedMult;
    float fMovementDirectionEulerTimeLeft, fMovementSpeedMultTimeLeft, fMovementRotationSpeedMultTimeLeft;
  } State;
  IMovementControllerRegisterInterface* pRegisterInterface;
  BSReadWriteLock Lock;
  NiPoint3 TargetMovementDirectionEuler;
  float fTargetMovementSpeedMult;
  NiPoint3 TargetMovementRotationSpeedMult;
  virtual void
  UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData);
};
extern void RampValueAndDecrementTimer_NiPoint3(NiPoint3 &, const NiPoint3 &, float &, float);
extern void MovementUtils_ComputeDirectionFromEulerAngles(const NiPoint3 &, NiPoint3 &);
extern float MovementUtils_ComputeCurrentSpeedForNormalizedDirection(const NiPoint3 &, const Movement::MaxSpeeds &);

class MovementReadGuard {
public:
  BSReadWriteLock *lock;
  MovementReadGuard(BSReadWriteLock &l) : lock(&l) { l.LockForRead(); }
  ~MovementReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};

static inline void ramp(float &value, const float &target, float &timer,
                        float delta) {
  if (timer > delta) {
    value += (target - value) * delta / timer;
    timer -= delta;
  } else if (timer > 0.0f) {
    value = target;
    timer = 0.0f;
  }
}

// src: PC_PDB_2019 0x140f37e60
void MovementHandlerAgentDirectControl::UpdateSmallDelta(
    MovementHandlerAgentUpdateDataSmallDelta &arUpdateData) {
  MovementReadGuard guard(Lock);
  Movement::MaxSpeeds maxSpeeds;
  for (unsigned i = 0; i < 28; ++i)
    maxSpeeds.Speeds[i] = 0.0f;
  if (state->methods->DoGetCurrentMaxSpeeds(state, maxSpeeds)) {
    float ftimeDelta = arUpdateData.rUpdateData->fTimeDelta;
    RampValueAndDecrementTimer_NiPoint3(State.MovementDirectionEuler, TargetMovementDirectionEuler,
                  State.fMovementDirectionEulerTimeLeft, ftimeDelta);
    ramp(State.fMovementSpeedMult, fTargetMovementSpeedMult, State.fMovementSpeedMultTimeLeft, ftimeDelta);
    RampValueAndDecrementTimer_NiPoint3(State.MovementRotationSpeedMult, TargetMovementRotationSpeedMult,
                  State.fMovementRotationSpeedMultTimeLeft, ftimeDelta);
    arUpdateData.rOutputDataSoFar->direction = State.MovementDirectionEuler;
    NiPoint3 speedVec(NiPoint3_ZERO);
    MovementUtils_ComputeDirectionFromEulerAngles(State.MovementDirectionEuler, speedVec);
    speedVec *= State.fMovementSpeedMult;
    arUpdateData.rOutputDataSoFar->fMovementSpeed = MovementUtils_ComputeCurrentSpeedForNormalizedDirection(speedVec, maxSpeeds);
    NiPoint3 currentMaxRotationSpeed(NiPoint3_ZERO);
    state->GetMaxRotationSpeed(maxSpeeds, currentMaxRotationSpeed);
    arUpdateData.rOutputDataSoFar->rotationSpeed =
        currentMaxRotationSpeed * State.MovementRotationSpeedMult;
  }
}
}   // namespace ns_MovementHandlerAgentDirectControl_UpdateSmallDelta

// @f4 0x140f382b0  game/ai/movement/MovementHandlerAgentDirectControl.cpp:253
namespace ns_MovementHandlerAgentDirectControl_RampToMovementDirection {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 delta = {x - other.x, y - other.y, z - other.z};
        return delta;
    }
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    void operator+=(const NiPoint3& delta) {
        x += delta.x;
        y += delta.y;
        z += delta.z;
    }
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock*);
struct WriteGuard {
    BSReadWriteLock* lock;
    WriteGuard(BSReadWriteLock& value) : lock(&value) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteGuard() { if (lock) lock->UnlockWrite(); }
};

struct MovementHandlerAgentDirectControl {
    char header[0x20];
    NiPoint3 State_MovementDirectionEuler;
    char interpolationState[0x10];
    float State_fMovementDirectionEulerTimeLeft;
    char state[0x10];
    BSReadWriteLock Lock;
    NiPoint3 TargetMovementDirectionEuler;
};
void MovementHandlerAgentDirectControl_SetMovementDirection(MovementHandlerAgentDirectControl*, const NiPoint3&);

inline float WrapAngle(float angle) {
    const float pi = 3.14159265358979323846f;
    const float minimum = -pi;
    if (angle > pi)
        return fmodf(angle - minimum, 2.0f * pi) - pi;
    if (!(angle >= minimum))
        return fmodf(angle - minimum, 2.0f * pi) + pi;
    return angle;
}

// src: reasoned from wrapping each Euler angle delta and storing the interpolation target.
void SetRotationTarget(MovementHandlerAgentDirectControl& rotation, const NiPoint3& arDirectionEuler, float afTime) {
    WriteGuard guard(rotation.Lock);
    if (!(afTime >= 0.01f)) {
        MovementHandlerAgentDirectControl_SetMovementDirection(&rotation, arDirectionEuler);
        return;
    }

    NiPoint3 delta = arDirectionEuler - rotation.State_MovementDirectionEuler;
    delta.x = WrapAngle(delta.x);
    delta.y = WrapAngle(delta.y);
    delta.z = WrapAngle(delta.z);
    rotation.TargetMovementDirectionEuler = rotation.State_MovementDirectionEuler;
    rotation.TargetMovementDirectionEuler += delta;
    rotation.State_fMovementDirectionEulerTimeLeft = afTime;
}
}   // namespace ns_MovementHandlerAgentDirectControl_RampToMovementDirection

// @f4 0x140f384c0  game/ai/movement/MovementHandlerAgentDirectControl.cpp:278
namespace ns_MovementHandlerAgentDirectControl_RampToMovementSpeed {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};


struct MovementHandlerAgentDirectControl {
    uint8_t unk00[0x2c];
    float State_fMovementSpeedMult;
    uint8_t unk30[0x10];
    float State_fMovementSpeedMultTimeLeft;
    uint8_t unk44[0x0c];
    BSReadWriteLock Lock;
    uint8_t unk58[0x0c];
    float fTargetMovementSpeedMult;

    void Fn(float a1, float a2);
};

void MovementHandlerAgentDirectControl::Fn(float afSpeedMult, float afTime) {
    AutoWriteLock guard(&Lock);
    if (!(afTime >= 0.01f)) {
        AutoWriteLock guard2(&Lock);
        State_fMovementSpeedMultTimeLeft = 0.0f;
        State_fMovementSpeedMult = afSpeedMult;
        fTargetMovementSpeedMult = afSpeedMult;
    } else {
        fTargetMovementSpeedMult = afSpeedMult;
        State_fMovementSpeedMultTimeLeft = afTime;
    }
}
}   // namespace ns_MovementHandlerAgentDirectControl_RampToMovementSpeed
