// Functions of bspathfinding/MovementHandlerAgentStandard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142552c30
namespace ns_MovementHandlerAgentStandard_UpdateCurrentState {
extern char IMovementSelectIdle_TypeString;
extern const float real_7f7fffff;
extern const float real_40a00000;

class IMovementState
{
public:
    float DenormalizeAcceleration(float afAcceleration) const;
};

class IMovementControllerState
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Cancel();
    virtual bool IsDone();
};

class IMovementControllerRegisterInterface
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementControllerState* QueryState(const void* apType);
};

struct MovementHandlerUpdateDataSmallDelta
{
    uint8_t pad00[0xac];
    bool bOverrideSpeed;
    uint8_t padAD[3];
    float fOverrideMinDistance;
    float fOverrideSpeed;
    uint8_t padB8;
    bool bForcedSpeed;
    uint8_t padBA[2];
    float fForcedMinDistance;
    float fForcedSpeed;
};

struct MovementHandlerOutputDataSmallDelta;

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class BSPathingSpeedSource
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual float GetAcceleration();
};

class BSPathingRequest
{
public:
    uint8_t pad00[0x100];
    BSPathingSpeedSource* pSpeedSource;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace MovementUtils
{
    bool EstimateTransitionDistance(float afStartSpeed, float afEndSpeed, float afAcceleration, float afDeceleration, float& arDistance, float& arTime);
}

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint8_t pad08[0x8];
    IMovementState* pMovementState;
};

class IMovementHandlerAgent
{
public:
    virtual ~IMovementHandlerAgent();
};

class IMovementTweenerAgent
{
public:
    virtual ~IMovementTweenerAgent();
    uint8_t pad08[0x8];
};

class MovementHandlerAgentStandard : public MovementAgent, public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    enum StateType
    {
        kNone = 0,
        kUnk1 = 1,
        kWaitingForController = 2,
        kControllerActive = 3,
        kAdjustingSpeed = 4,
        kStopping = 5,
        kStarting = 6,
        kUnk7 = 7,
        kRotating = 8
    };

    struct StateData
    {
        uint8_t pad00[0x40];
        StateType eState;
        uint8_t pad44[0xc];
    };

    __forceinline void CancelController()
    {
        IMovementControllerState* pActive = pRegisterInterface ? pRegisterInterface->QueryState(&IMovementSelectIdle_TypeString) : 0;
        if (pActive)
            pActive->Cancel();
    }

    void UpdateCurrentState(const MovementHandlerAgentUpdateDataSmallDelta& arUpdateDataC, float afCurrentRequestedSpeedC, float afCurrentAnimationSpeedC, float aMaxSpeedOnPathC, bool abMotionDrivenC, bool abAllowRotationC, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequestC);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    uint8_t pad88[0x8];
};

void MovementHandlerAgentStandard::UpdateCurrentState(const MovementHandlerAgentUpdateDataSmallDelta& arUpdateDataC, float afCurrentRequestedSpeedC, float afCurrentAnimationSpeedC, float aMaxSpeedOnPathC, bool abMotionDrivenC, bool abAllowRotationC, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequestC)
{
    bool bCancelController = false;
    if (State.eState == kControllerActive)
    {
        IMovementControllerState* pController = pRegisterInterface ? pRegisterInterface->QueryState(&IMovementSelectIdle_TypeString) : 0;
        if (pController)
        {
            if (!pController->IsDone())
            {
                if (abMotionDrivenC)
                {
                    State.eState = kNone;
                    bCancelController = true;
                }
                else
                {
                    State.eState = kWaitingForController;
                }
            }
        }
        else
        {
            State.eState = kNone;
        }
    }
    else if (State.eState == kWaitingForController)
    {
        if (abMotionDrivenC)
        {
            State.eState = kStarting;
            bCancelController = true;
        }
    }
    else if (State.eState == kRotating && abMotionDrivenC)
    {
        State.eState = kNone;
    }
    else if (abAllowRotationC)
    {
        State.eState = kRotating;
    }

    if (bCancelController)
        CancelController();

    StateType eState = State.eState;
    if (eState == kWaitingForController || eState == kControllerActive || eState == kRotating)
        return;

    const MovementHandlerUpdateDataSmallDelta& rData = arUpdateDataC.rUpdateData;
    float distanceNeededToAdjustSpeed = 0.0f;
    float unusedTimeToStop = 0.0f;
    float fTargetSpeed = aMaxSpeedOnPathC;
    float fMinDistance = real_7f7fffff;
    bool bSpeedOverride = true;
    if (rData.bForcedSpeed)
    {
        fTargetSpeed = rData.fForcedSpeed;
        fMinDistance = rData.fForcedMinDistance;
    }
    else if (rData.bOverrideSpeed)
    {
        fTargetSpeed = rData.fOverrideSpeed;
        fMinDistance = rData.fOverrideMinDistance;
    }
    else
    {
        bSpeedOverride = false;
    }

    if ((eState == kNone || eState == kAdjustingSpeed || eState == kStarting) && eState != kWaitingForController && bSpeedOverride && fabsf(aMaxSpeedOnPathC - fTargetSpeed) >= real_40a00000 )
    {
        BSPathingRequest* pRequest = aspRequestC.pPtr;
        float fAcceleration = pRequest && pRequest->pSpeedSource ? pRequest->pSpeedSource->GetAcceleration() : 2.0f;
        float fDenormalized = pMovementState->DenormalizeAcceleration(fAcceleration);
        if (fDenormalized > 0.0f)
        {
            float fStartSpeed = afCurrentAnimationSpeedC > afCurrentRequestedSpeedC ? afCurrentAnimationSpeedC : afCurrentRequestedSpeedC;
            MovementUtils::EstimateTransitionDistance(fStartSpeed, fTargetSpeed, fDenormalized, fDenormalized, distanceNeededToAdjustSpeed, unusedTimeToStop);
        }
        if (!(fMinDistance >  distanceNeededToAdjustSpeed * 1.333f ))
            State.eState = kAdjustingSpeed;
        else if (State.eState == kAdjustingSpeed)
            State.eState = kNone;
    }
    else if ((State.eState == kAdjustingSpeed && (!bSpeedOverride || fabsf(aMaxSpeedOnPathC - fTargetSpeed) < real_40a00000)) ||
             (State.eState == kStopping && afCurrentRequestedSpeedC < real_40a00000 && afCurrentAnimationSpeedC < real_40a00000))
    {
        State.eState = kNone;
    }
}
}   // namespace ns_MovementHandlerAgentStandard_UpdateCurrentState

// @f4 0x1425539c0
namespace ns_ShouldReduceSpeedForRemainingDistanceToGoal {
struct MoveParams { char pad[0x10]; float speed; };

namespace MovementUtils {
bool ComputeSpeedForDistanceAndTargetSpeed(float, float, float, float, float, float&, float&, bool);
}
extern float real_40a00000;

bool ShouldReduceSpeedForRemainingDistanceToGoal_float_float_float_bool_MovementVector_float(float cur, float dist, float accel, bool flag, MoveParams* p, float target)
{
    if (!(dist > 0.0f) && !(cur >= real_40a00000))
        return true;
    float minSpeed = real_40a00000;
    if (!flag && cur < minSpeed)
        cur = minSpeed;
    float out = 0.0f;
    float speed = p->speed;
    float rem = dist - speed * accel;
    if (!(rem > 0.0f))
        rem = 0.0f;
    MovementUtils::ComputeSpeedForDistanceAndTargetSpeed(target, target, speed, cur, rem, out, speed, true);
    float now = p->speed;
    if (now > cur) {
        if (now > speed)
            return true;
    }
    if (!(now >= cur)) {
        if (!(now >= speed))
            return true;
    }
    return false;
}
}   // namespace ns_ShouldReduceSpeedForRemainingDistanceToGoal

// @f4 0x142553f60
namespace ns_DampenFacingVelocity {
// DampenFacingVelocity_float_float_float_float_float_float_float: 255 bytes.
// Real name (PC_PDB_2019): `anonymous namespace'::DampenFacingVelocity
// Declaration: void `anonymous namespace'::DampenFacingVelocity(float aCurrentYawVelocityC, float aYawDistanceRemainingC, float afTimeDelta, float aMaxVelocityCCW, float aMaxVelocityCW, float afMaxAngularAcceleration, float& arDampedYawVelocity)
// Original source file: BSPathfinding/MovementHandlerAgentStandard.cpp
// Tag it: // src: PC_PDB_2019 0x142553f60
// Read it with `python3 f4check.py --disasm 0x142553f60` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace MovementUtils
{
    float LimitAngularVelocityComponent(float afVelocity, float afTimeDelta, float afMaxAngularAcceleration, float afDistance);
}

namespace
{
    // src: PC_PDB_2019 0x142553f60
    void DampenFacingVelocity(float aCurrentYawVelocityC, float aYawDistanceRemainingC, float afTimeDelta, float aMaxVelocityCCW, float aMaxVelocityCW, float afMaxAngularAcceleration, float& arDampedYawVelocity)
    {
        if (afTimeDelta > 0.00001f)
        {
            float fInvTimeDelta = 1.0f / afTimeDelta;
            float fDesired = MovementUtils::LimitAngularVelocityComponent(fInvTimeDelta * aYawDistanceRemainingC, afTimeDelta, afMaxAngularAcceleration, aYawDistanceRemainingC);
            float fAccel = (fDesired - aCurrentYawVelocityC) * fInvTimeDelta;
            float fMinAccel = -afMaxAngularAcceleration;
            float fClamped = fAccel > afMaxAngularAcceleration ? afMaxAngularAcceleration : (fAccel < fMinAccel ? fMinAccel : fAccel);
            float fVelocity = fClamped * afTimeDelta + aCurrentYawVelocityC;
            arDampedYawVelocity = fVelocity > aMaxVelocityCW ? aMaxVelocityCW : (fVelocity < aMaxVelocityCCW ? aMaxVelocityCCW : fVelocity);
        }
        else
        {
            arDampedYawVelocity = aCurrentYawVelocityC;
        }
    }
}
}   // namespace ns_DampenFacingVelocity
