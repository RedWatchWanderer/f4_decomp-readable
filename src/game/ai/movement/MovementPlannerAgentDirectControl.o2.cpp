// Functions of game/ai/movement/MovementPlannerAgentDirectControl in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140f3c230
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementPlannerAgentDirectControl_SetTargetAngle {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// A point with all three components at the largest float: "no point".
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

// const float fSmallAngleS, a constant of this file. The game fills it in at start-up from the float in
// front of it, so it is defined here the same way.
extern const float DEG_1_MovementPlannerAgentDirectControl;
static const float fSmallAngleS_MovementPlannerAgentDirectControl = DEG_1_MovementPlannerAgentDirectControl;

// What a pathing agent should face: nothing, an angle or a point, with two tolerances.
struct BSPathingFaceTarget
{
    enum
    {
        FACE_ANGLE = 1
    };

    // Faces a fixed angle with the default tolerances.
    void SetAngle(NiPoint3 aPoint, float afAngle)
    {
        eType = FACE_ANGLE;
        fAngle = afAngle;
        kPoint = aPoint;
        fTolerance14 = fSmallAngleS_MovementPlannerAgentDirectControl;
        fTolerance18 = fSmallAngleS_MovementPlannerAgentDirectControl;
    }

    int      eType;          // 0x00
    NiPoint3 kPoint;         // 0x04
    float    fAngle;         // 0x10
    float    fTolerance14;   // 0x14
    float    fTolerance18;   // 0x18
};

struct IMovementControllerRegisterInterface;

struct MovementVector
{
    unsigned char pad_00[0x20];
};

class MovementPlannerAgentDirectControl
{
public:
    void SetTargetAngle(const NiPoint3& arTargetAngle);

    unsigned char                         pad_00[0x28];         // MovementPlannerAgent, IMovementQueryState
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x28
    BSReadWriteLock                       Lock;                 // 0x30
    unsigned char                         pad_38[0x8];
    MovementVector                        TargetVector;         // 0x40
    BSPathingFaceTarget                   Target;               // 0x60
};

// src: PC_PDB_2019 0x140f3c230
// Under the write lock, makes the face target the heading (z) of the given angles.
void MovementPlannerAgentDirectControl::SetTargetAngle(const NiPoint3& arTargetAngle)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(Lock);
    Target.SetAngle(NiPoint3_INFINITY_POINT3, arTargetAngle.z);
}
}   // namespace ns_MovementPlannerAgentDirectControl_SetTargetAngle
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
