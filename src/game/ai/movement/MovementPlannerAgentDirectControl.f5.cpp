// Functions of game/ai/movement/MovementPlannerAgentDirectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <math.h>
#include "IMovementState.h"
#include "types/BSPathingFaceTarget.h"
#include "NiPoint3A.h"

// @f4 0x140f3c3a0  game/ai/movement/MovementPlannerAgentDirectControl.cpp:195
// MovementPlannerAgentDirectControl::CanIgnoreFaceTarget
// src: PDB 1.10.155


extern float fBackPedalAngle_uValue_str;
extern float DEG_TO_RAD_MovementPlannerAgentDirectControl;




template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct MovementPlannerAgentDirectControl {
    bool CanIgnoreFaceTarget() const;

    const IMovementState* movementState() const
    {
        return *reinterpret_cast<const IMovementState* const*>(reinterpret_cast<const uint8_t*>(this) - 0x10);
    }

    uint8_t unk000[0x10];            // 0x00
    BSReadWriteLock lock;            // 0x10
    uint8_t unk018[0x10];            // 0x18
    float faceTargetAngle;           // 0x28
    uint8_t unk02C[0x14];            // 0x2C
    BSPathingFaceTarget faceTarget;  // 0x40
};

bool MovementPlannerAgentDirectControl::CanIgnoreFaceTarget() const
{
    BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(*const_cast<BSReadWriteLock*>(&this->lock));

    bool bcanIgnore = true;
    if (this->faceTarget.HasFaceTarget()) {
        bcanIgnore = !this->movementState()->CanStrafe();
        if (bcanIgnore && this->movementState()->CanMoveBackwards()) {
            NiPoint3A targetAngle;
            const float maxAngle = DEG_TO_RAD_MovementPlannerAgentDirectControl * fBackPedalAngle_uValue_str;
            this->faceTarget.ComputeTargetAngle(*this->movementState(), targetAngle);

            float targetAndAngleDifference = targetAngle.z - this->faceTargetAngle;
            if (targetAndAngleDifference > 3.1415927f) {
                targetAndAngleDifference = fmodf(targetAndAngleDifference - -3.1415927f, 6.2831855f) - 3.1415927f;
            } else if (targetAndAngleDifference < -3.1415927f) {
                targetAndAngleDifference = fmodf(targetAndAngleDifference - -3.1415927f, 6.2831855f) + 3.1415927f;
            }
            bcanIgnore = maxAngle > fabsf(targetAndAngleDifference);
        }
    }

    return bcanIgnore;
}
