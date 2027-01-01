// Functions of game/ai/movement/MovementHandlerAgentDirectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"

// @f4 0x140f38550  game/ai/movement/MovementHandlerAgentDirectControl.cpp:296

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};



class MovementHandlerAgentDirectControl
{
public:
    void MovementHandlerAgentDirectControl_RampToRotationSpeed(const NiPoint3& value, float amount);
    void MovementHandlerAgentDirectControl_SetRotationSpeed(const NiPoint3* value) throw();

    char pad00[0x44];
    float State_fMovementRotationSpeedMultTimeLeft;               // 0x44
    char pad48[0x50 - 0x48];
    BSReadWriteLock Lock;       // 0x50
    char pad58[0x68 - 0x58];
    NiPoint3 TargetMovementRotationSpeedMult;      // 0x68
};

void MovementHandlerAgentDirectControl::MovementHandlerAgentDirectControl_RampToRotationSpeed(const NiPoint3& arRotationSpeedMult, float afTime)
{
    BSAutoWriteLock guard(&Lock);
    if (afTime < 0.01f)
    {
        MovementHandlerAgentDirectControl_SetRotationSpeed(&arRotationSpeedMult);
    }
    else
    {
        TargetMovementRotationSpeedMult.x = arRotationSpeedMult.x;
        TargetMovementRotationSpeedMult.y = arRotationSpeedMult.y;
        TargetMovementRotationSpeedMult.z = arRotationSpeedMult.z;
        State_fMovementRotationSpeedMultTimeLeft = afTime;
    }
}
