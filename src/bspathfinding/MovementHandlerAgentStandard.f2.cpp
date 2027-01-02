// Functions of bspathfinding/MovementHandlerAgentStandard in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "shared/IMovementHandlerAgent.h"
#include "IMovementState.h"
#include "types/MovementHandlerUpdateDataSmallDelta.h"
#include "types/MovementAgent.h"
#include "enums/MovementHandlerAgentStandard_STATE.h"
#include "shared/bscoremath.h"

// @f4 0x142552c30  bspathfinding/MovementHandlerAgentStandard.cpp:714
namespace ns_MovementHandlerAgentStandard_UpdateCurrentState {
extern char IMovementSelectIdle_TypeString;
extern const float real_40a00000;


class IMovementSelectIdle
{
public:
    virtual void Unk00();
    virtual void SelectIdle();
    virtual void RetrieveIdleData();
    virtual void PlayIdle();
    virtual void StopIdle();
    virtual void Cancel();
    virtual bool IsDone();
};

class IMovementControllerRegisterInterface
{
public:
    virtual void Unk00();
    virtual void RegisterInterface();
    virtual void Unk10();
    virtual IMovementSelectIdle* GetInterface(const void* apType);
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

class IMovementParameters
{
public:
    virtual void Unk00();
    virtual void GetMaxSpeed();
    virtual float GetAcceleration();
};

class BSPathingRequest
{
public:
    uint8_t pad00[0x100];
    IMovementParameters* spDefaultParameters;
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
        IMovementSelectIdle* pActive = pRegisterInterface ? pRegisterInterface->GetInterface(&IMovementSelectIdle_TypeString) : 0;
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
    if (State.eState == MovementHandlerAgentStandard_STATE::WAITING_FOR_ANIM)
    {
        IMovementSelectIdle* pselectIdle = pRegisterInterface ? pRegisterInterface->GetInterface(&IMovementSelectIdle_TypeString) : 0;
        if (pselectIdle)
        {
            if (!pselectIdle->IsDone())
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
    else if (State.eState == MovementHandlerAgentStandard_STATE::PLAYING_ANIM)
    {
        if (abMotionDrivenC)
        {
            State.eState = kStarting;
            bCancelController = true;
        }
    }
    else if (State.eState == MovementHandlerAgentStandard_STATE::PLAYING_OTHER_ANIM && abMotionDrivenC)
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
    float speedToCheck = aMaxSpeedOnPathC;
    float distanceToCheck = FLT_MAX;
    bool bSpeedOverride = true;
    if (rData.bForcedSpeed)
    {
        speedToCheck = rData.fForcedSpeed;
        distanceToCheck = rData.fForcedMinDistance;
    }
    else if (rData.bOverrideSpeed)
    {
        speedToCheck = rData.fOverrideSpeed;
        distanceToCheck = rData.fOverrideMinDistance;
    }
    else
    {
        bSpeedOverride = false;
    }

    if ((eState == kNone || eState == kAdjustingSpeed || eState == kStarting) && eState != kWaitingForController && bSpeedOverride && fabsf(aMaxSpeedOnPathC - speedToCheck) >= real_40a00000 )
    {
        BSPathingRequest* pRequest = aspRequestC.pPtr;
        float fAcceleration = pRequest && pRequest->spDefaultParameters ? pRequest->spDefaultParameters->GetAcceleration() : 2.0f;
        float maxAccelAndDeceleration = pMovementState->DenormalizeAcceleration(fAcceleration);
        if (maxAccelAndDeceleration > 0.0f)
        {
            float fStartSpeed = BSMAX(afCurrentAnimationSpeedC, afCurrentRequestedSpeedC);
            MovementUtils::EstimateTransitionDistance(fStartSpeed, speedToCheck, maxAccelAndDeceleration, maxAccelAndDeceleration, distanceNeededToAdjustSpeed, unusedTimeToStop);
        }
        if (!(distanceToCheck >  distanceNeededToAdjustSpeed * 1.333f ))
            State.eState = kAdjustingSpeed;
        else if (State.eState == MovementHandlerAgentStandard_STATE::SMOOTHING_LOOKING_TO_ACTION_OR_GOAL)
            State.eState = kNone;
    }
    else if ((State.eState == MovementHandlerAgentStandard_STATE::SMOOTHING_LOOKING_TO_ACTION_OR_GOAL && (!bSpeedOverride || fabsf(aMaxSpeedOnPathC - speedToCheck) < real_40a00000)) ||
             (State.eState == kStopping && afCurrentRequestedSpeedC < real_40a00000 && afCurrentAnimationSpeedC < real_40a00000))
    {
        State.eState = kNone;
    }
}
}   // namespace ns_MovementHandlerAgentStandard_UpdateCurrentState

// @f4 0x142552fc0  bspathfinding/MovementHandlerAgentStandard.cpp:824
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementHandlerAgentStandard_PerformVectorDampening {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142552fc0 (function, parameter and local names, class layouts)

extern float fMaxAngleToConsiderFacingAndDirectionAlignedS_uValue_str;     // angle epsilon in degrees
extern float DEG_TO_RAD_MovementHandlerAgentStandard;     // DEG_TO_RAD
// Q14: the right angle is a zero-initialized global (DEG_90_MovementHandlerAgentStandard) set by a dynamic initializer; here a unit-local copy
static const float DEG_90_MovementHandlerAgentStandard = 90.0f * DEG_TO_RAD_MovementHandlerAgentStandard;
extern float fMaxAngleToCrossBlendS_uValue_str;     // forward snap angle in degrees
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard;     // fMaxAngleToConsiderForwardC
extern float DEG_180_MovementHandlerAgentStandard;     // DEG_180
extern unsigned int IMovementQueryState_TypeString;

// gamebryo/corelibs/nimain/nimath.h
static const float NI_PI = 3.1415927f;

// the speed below which an actor counts as standing still
static const float fMinMovingSpeed = 5.0f;

class MovementVector;

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
    void DampenMovementVector(const MovementVector& arCurrent, const MovementVector& arDesired, float afMaxAcceleration, float afMaxDeceleration, const NiPoint3& arMaxRotationalVelocity, float afTimeDelta, MovementVector& arResult);
}

// src: PC_PDB_2019 (MovementVector: euler angles and speed, 0x20 bytes; the aligned angle makes it 16-byte aligned)
class __declspec(align(16)) MovementVector
{
public:
    MovementVector() {}
    MovementVector(const NiPoint3& arEulerAngles, float afSpeed) { fSpeed = afSpeed; EulerAngles = arEulerAngles; }
    // Q14: the angles are copied with the aligned load and store intrinsics (the game's copy keeps the 16-byte store
    // ahead of the speed load); stands in for the aligned 16-byte copy the shared NiPoint3A header does not give
    MovementVector& operator=(const MovementVector& arOther)
    {
        _mm_store_ps(&EulerAngles.x, _mm_load_ps(&arOther.EulerAngles.x));
        fSpeed = arOther.fSpeed;
        return *this;
    }

    // Q14: the direction scaled by the speed, zero when not moving
    void GetVector(NiPoint3& arVector) const
    {
        if (fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(EulerAngles, arVector);
            arVector *= fSpeed;
        }
        else
        {
            arVector = NiPoint3::ZERO;
        }
    }

    NiPoint3A EulerAngles;
    float fSpeed;
};

// Q14: the engine's inline wrap of an angle into minus pi to pi, then its magnitude
inline float BSAngleWrapAndAbs(float afAngle)
{
    if (afAngle > NI_PI)
        afAngle = fmodf(afAngle - -NI_PI, 2.0f * NI_PI) - NI_PI;
    else if (afAngle < -NI_PI)
        afAngle = fmodf(afAngle - -NI_PI, 2.0f * NI_PI) + NI_PI;
    return fabsf(afAngle);
}

// src: PC_PDB_2019 `anonymous namespace'::DampenFacingVelocity
void DampenFacingVelocity_float(float aCurrentYawVelocityC, float aYawDistanceRemainingC, float afTimeDelta, float aMaxVelocityCCW, float aMaxVelocityCW, float afMaxAngularAcceleration, float& arDampedYawVelocity);


// stand-in: the movement controller object the agent points at
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void DoGetNumericID();  virtual void DoGetPathingLocation();  virtual void DoGetLocation();  virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();  virtual void DoGetAnimationSpeed();  virtual void DoGetCurrentSpeed();  virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();  virtual void DoGetCurrentMaxSpeeds();  virtual void DoGetMovementRadius();  virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();  virtual void DoGetMovementHeight();  virtual void DoGetMovementPitch();  virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();  virtual void DoMakeDefaultMovementParameters();  virtual void DoGetDefaultMovementParameters();  virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();  virtual void DoGetUseVelocityObstacles();  virtual void DoGetCollisionFilter();
    virtual bool DoCanRotate();
};

class IMovementQueryState
{
public:
    virtual ~IMovementQueryState();
    virtual void QFaceTarget();
    virtual bool CanIgnoreFaceTarget();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void Slot10();
    virtual IMovementQueryState* GetInterface(const unsigned int& arType);
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    IMovementState* pController; // 0x10
};

class IMovementTweenerAgent
{
public:
    virtual ~IMovementTweenerAgent();
    uint64_t unk08;
};

class MovementHandlerAgentStandard : public MovementAgent, public IMovementHandlerAgent, public IMovementTweenerAgent
{
public:
    struct StateData
    {
        uint64_t IdleEnums_FromState;
        uint64_t IdleEnums_ToState;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint32_t eState;
        bool bLastFrameNonAnimatedNoSpeedRotateTowardsDesired; // 0x44
        uint64_t unk48;
    };

private:
    void PerformVectorDampening(bool abCanStrafeSidewaysC, bool abCanStrafeBackwardsC, bool abCanMoveVerticalC, const MovementHandlerUpdateDataSmallDelta& arUpdateData, const NiPoint3A& arLastFrameMovement_WSC, const NiPoint3A& arLastFrameOrientation_WSC, const float& arLastFrameSpeedC, const NiPoint3A& arLastFrameMomentumVectorRotationVelocityC, const NiPoint3A& arLastFrameAngularVelocity, const NiPoint3A& arDesiredMovement_WSC, const NiPoint3A& arDesiredOrientation_WSC, const float& arDesiredSpeedC, MovementVector& arOutMovementVector_WS, NiPoint3A& arOutOrientation_WS);

    StateData State;                                          // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface; // 0x80
    uint64_t unk88;
};

// Q14: a 16-byte aligned point for the direction vectors and the orientation temporary; it stands in for the
// 16-byte alignment the shared NiPoint3A header does not declare (the game moves these values with aligned
// 16-byte loads and stores and gives them 16-byte aligned stack slots)
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
};

// Q14: the horizontal speed, zero when the movement points straight up or down
inline float GetXYSpeed(bool abCanMoveVertical, const NiPoint3& arEulerAngles, const NiPoint3& arVector, float afAngleEpsilon)
{
    if (abCanMoveVertical && DEG_90_MovementHandlerAgentStandard - fabsf(arEulerAngles.x) < afAngleEpsilon)
        return 0.0f;
    return arVector.XYLength();
}

// Q14: limit a change to plus or minus a maximum
inline float LimitChange(float afChange, float afMaxChange)
{
    if (afChange >= 0.0f)
    {
        if (afChange < afMaxChange)
            return afChange;
        return afMaxChange;
    }
    if (afChange > -afMaxChange)
        return afChange;
    return -afMaxChange;
}

// Q14: clamp into a range
inline float Clamp(float afValue, float afMin, float afMax)
{
    if (afValue > afMax)
        return afMax;
    if (afValue < afMin)
        return afMin;
    return afValue;
}

// src: PC_PDB_2019 0x142552fc0
void MovementHandlerAgentStandard::PerformVectorDampening(bool abCanStrafeSidewaysC, bool abCanStrafeBackwardsC, bool abCanMoveVerticalC, const MovementHandlerUpdateDataSmallDelta& arUpdateData, const NiPoint3A& arLastFrameMovement_WSC, const NiPoint3A& arLastFrameOrientation_WSC, const float& arLastFrameSpeedC, const NiPoint3A& arLastFrameMomentumVectorRotationVelocityC, const NiPoint3A& arLastFrameAngularVelocity, const NiPoint3A& arDesiredMovement_WSC, const NiPoint3A& arDesiredOrientation_WSC, const float& arDesiredSpeedC, MovementVector& arOutMovementVector_WS, NiPoint3A& arOutOrientation_WS)
{
    // Q14: the factors written in this order load the epsilon degrees first
    const float fAngleEpsilon = DEG_TO_RAD_MovementHandlerAgentStandard * fMaxAngleToConsiderFacingAndDirectionAlignedS_uValue_str;

    MovementVector lastFrameMovementVector_WS(arLastFrameMovement_WSC, arLastFrameSpeedC);
    // Q14: aligned stand-in type (see AlignedPoint3A)
    AlignedPoint3A lastframeVector_WS(NiPoint3::ZERO);
    lastFrameMovementVector_WS.GetVector(lastframeVector_WS);
    const float fLastFrameXYSpeed = GetXYSpeed(abCanMoveVerticalC, arLastFrameMovement_WSC, lastframeVector_WS, fAngleEpsilon);
    const bool bLastFrameMoving = fLastFrameXYSpeed >= fMinMovingSpeed;

    const bool bLastFrameRotateTowardsDesired = State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired;
    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = false;

    MovementVector desiredMovementVector_WS(arDesiredMovement_WSC, arDesiredSpeedC);
    // Q14: aligned stand-in type (see AlignedPoint3A)
    AlignedPoint3A desiredVector_WS(NiPoint3::ZERO);
    desiredMovementVector_WS.GetVector(desiredVector_WS);
    const float fDesiredXYSpeed = GetXYSpeed(abCanMoveVerticalC, arDesiredMovement_WSC, desiredVector_WS, fAngleEpsilon);
    const bool bdesiredXYSpeedMovingC = fDesiredXYSpeed >= fMinMovingSpeed;

    MovementVector lastFrameXYMovementVector_WS(NiPoint3(0.0f, 0.0f, arLastFrameMovement_WSC.z), fLastFrameXYSpeed);
    MovementVector desiredXYMovementVector_WS(NiPoint3(0.0f, 0.0f, arDesiredMovement_WSC.z), fDesiredXYSpeed);

    bool bDampenOrientation = true;
    bool bUpdateOrientation = true;
    bool bDampenMovement = true;
    IMovementQueryState* pqueryState = pRegisterInterface ? pRegisterInterface->GetInterface(IMovementQueryState_TypeString) : 0;
    const bool bInterfaceControlled = pqueryState && (!pqueryState->CanIgnoreFaceTarget() || !pController->DoCanRotate());

    // Q14: the branch without the interface is written first
    if (!bInterfaceControlled)
    {
        bDampenOrientation = false;
        if (bLastFrameMoving && BSAngleWrapAndAbs(arLastFrameMovement_WSC.z - arLastFrameOrientation_WSC.z) > fAngleEpsilon)
        {
            desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameMovementVector_WS.EulerAngles);
            desiredXYMovementVector_WS.fSpeed = 0.0f;
            bUpdateOrientation = false;
            arOutOrientation_WS.z = arLastFrameOrientation_WSC.z;
        }
        else
        {
            const bool bMovingVertically = !bLastFrameMoving && abCanMoveVerticalC && arLastFrameSpeedC >= fMinMovingSpeed
                && DEG_90_MovementHandlerAgentStandard - fabsf(arLastFrameMovement_WSC.x) < fAngleEpsilon;
            const float fFromYaw = bLastFrameMoving ? arLastFrameMovement_WSC.z : arLastFrameOrientation_WSC.z;
            // Q14: the angle wrap is written out here; the game inlines it at this spot, unlike the called BSAngleWrapAndAbs
            float fYawDifference = arDesiredMovement_WSC.z - fFromYaw;
            if (fYawDifference > NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) - NI_PI;
            else if (fYawDifference < -NI_PI)
                fYawDifference = fmodf(fYawDifference - -NI_PI, 2.0f * NI_PI) + NI_PI;
            fYawDifference = fabsf(fYawDifference);
            if (!bLastFrameMoving)
            {
                if (fYawDifference > ((bdesiredXYSpeedMovingC && !bLastFrameRotateTowardsDesired) ? fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard : fAngleEpsilon))
                {
                    bDampenOrientation = true;
                    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = true;
                    bDampenMovement = false;
                    if (bMovingVertically)
                        lastFrameXYMovementVector_WS.EulerAngles = NiPoint3(0.0f, 0.0f, arLastFrameOrientation_WSC.z);
                }
                else if (fYawDifference > fAngleEpsilon)
                {
                    // Q14: the larger speed is chosen into a local, then stored once
                    const float fAcceleratedSpeed = arUpdateData.fMaxAcceleration * arUpdateData.fTimeDelta;
                    const float fSpeed = fAcceleratedSpeed > fMinMovingSpeed ? fAcceleratedSpeed : fMinMovingSpeed;
                    lastFrameXYMovementVector_WS.fSpeed = fSpeed;
                }
            }
            // Q14: the two tests written as nested ifs
            else if (!bdesiredXYSpeedMovingC)
            {
                if (fYawDifference > fAngleEpsilon)
                    desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameXYMovementVector_WS.EulerAngles);
            }
        }
    }
    else
    {
        if (!abCanStrafeSidewaysC)
        {
            const float fLastFrameYaw = arLastFrameOrientation_WSC.z;
            if (BSAngleWrapAndAbs(arDesiredOrientation_WSC.z - fLastFrameYaw) > fAngleEpsilon
                && BSAngleWrapAndAbs(DEG_180_MovementHandlerAgentStandard + arDesiredMovement_WSC.z - fLastFrameYaw) > fAngleEpsilon)
            {
                bDampenOrientation = !bLastFrameMoving;
                if (bLastFrameMoving)
                {
                    arOutOrientation_WS.z = fLastFrameYaw;
                    desiredXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(lastFrameXYMovementVector_WS.EulerAngles);
                    desiredXYMovementVector_WS.fSpeed = 0.0f;
                    bUpdateOrientation = false;
                }
                else
                {
                    bDampenMovement = false;
                    State.bLastFrameNonAnimatedNoSpeedRotateTowardsDesired = true;
                }
            }
        }
        else if (!bLastFrameMoving)
        {
            lastFrameXYMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(desiredXYMovementVector_WS.EulerAngles);
        }
    }

    arOutMovementVector_WS = lastFrameXYMovementVector_WS;

    if (bDampenMovement)
    {
        const float fMinRotationalAcceleration = fAngleEpsilon / arUpdateData.fTimeDelta;
        float fRotationalAcceleration = arUpdateData.fTimeDelta * arUpdateData.fAngleAcceleration;
        if (!(fRotationalAcceleration > fMinRotationalAcceleration))
            fRotationalAcceleration = fMinRotationalAcceleration;
        NiPoint3A maxRotationalVelocityThisFrame;
        maxRotationalVelocityThisFrame.x = fabsf(arLastFrameMomentumVectorRotationVelocityC.x) + fRotationalAcceleration;
        maxRotationalVelocityThisFrame.y = fabsf(arLastFrameMomentumVectorRotationVelocityC.y) + fRotationalAcceleration;
        maxRotationalVelocityThisFrame.z = fabsf(arLastFrameMomentumVectorRotationVelocityC.z) + fRotationalAcceleration;
        const NiPoint3& kMaxRotationSpeed = arUpdateData.MaxRotationSpeed;
        maxRotationalVelocityThisFrame.x = Clamp(maxRotationalVelocityThisFrame.x, -kMaxRotationSpeed.x, kMaxRotationSpeed.x);
        maxRotationalVelocityThisFrame.y = Clamp(maxRotationalVelocityThisFrame.y, -kMaxRotationSpeed.y, kMaxRotationSpeed.y);
        maxRotationalVelocityThisFrame.z = Clamp(maxRotationalVelocityThisFrame.z, -kMaxRotationSpeed.z, kMaxRotationSpeed.z);
        MovementUtils::DampenMovementVector(lastFrameXYMovementVector_WS, desiredXYMovementVector_WS, arUpdateData.fMaxAcceleration, arUpdateData.fMaxDeceleration, maxRotationalVelocityThisFrame, arUpdateData.fTimeDelta, arOutMovementVector_WS);

        if (bInterfaceControlled && bLastFrameMoving && bdesiredXYSpeedMovingC)
        {
            const float fDesiredYaw = desiredXYMovementVector_WS.EulerAngles.z;
            if (BSAngleWrapAndAbs(fDesiredYaw - lastFrameXYMovementVector_WS.EulerAngles.z) >= fMaxAngleToCrossBlendS_uValue_str * DEG_TO_RAD_MovementHandlerAgentStandard
                && arOutMovementVector_WS.fSpeed < fMinMovingSpeed)
            {
                arOutMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(desiredXYMovementVector_WS.EulerAngles);
                arOutMovementVector_WS.fSpeed = fMinMovingSpeed;
            }
        }
    }

    if (bUpdateOrientation)
    {
        if (!bDampenOrientation)
        {
            arOutOrientation_WS = arOutMovementVector_WS.fSpeed >= fMinMovingSpeed ? arOutMovementVector_WS.EulerAngles : arLastFrameOrientation_WSC;
        }
        else
        {
            const float fTargetYaw = bInterfaceControlled ? arDesiredOrientation_WSC.z : desiredXYMovementVector_WS.EulerAngles.z;
            // Q14: the angle wrap is written out here as well
            float desiredYawLastFrameDifference = fTargetYaw - arLastFrameOrientation_WSC.z;
            if (desiredYawLastFrameDifference > NI_PI)
                desiredYawLastFrameDifference = fmodf(desiredYawLastFrameDifference - -NI_PI, 2.0f * NI_PI) - NI_PI;
            else if (desiredYawLastFrameDifference < -NI_PI)
                desiredYawLastFrameDifference = fmodf(desiredYawLastFrameDifference - -NI_PI, 2.0f * NI_PI) + NI_PI;
            float dampedYawVelocity = arLastFrameAngularVelocity.z;
            DampenFacingVelocity_float(dampedYawVelocity, desiredYawLastFrameDifference, arUpdateData.fTimeDelta, -arUpdateData.MaxRotationSpeed.z, arUpdateData.MaxRotationSpeed.z, arUpdateData.fAngleAcceleration, dampedYawVelocity);
            // Q14: aligned stand-in type for the temporary (see AlignedPoint3A)
            arOutOrientation_WS = AlignedPoint3A(NiPoint3(0.0f, 0.0f, dampedYawVelocity * arUpdateData.fTimeDelta + arLastFrameOrientation_WSC.z));
            if (!bInterfaceControlled)
                arOutMovementVector_WS.EulerAngles = static_cast<const NiPoint3&>(arOutOrientation_WS);
        }
    }

    if (abCanMoveVerticalC)
    {
        // Q14: the last frame's vertical component read once into a local
        const float fLastZ = lastframeVector_WS.z;
        const float zoutSpeedC = LimitChange(desiredVector_WS.z - fLastZ, arUpdateData.fMaxAcceleration * arUpdateData.fTimeDelta) + fLastZ;
        const float fVerticalSpeed = fabsf(zoutSpeedC);
        if (fVerticalSpeed >= fMinMovingSpeed)
        {
            const float fSpeed = sqrtf(fVerticalSpeed * fVerticalSpeed + arOutMovementVector_WS.fSpeed * arOutMovementVector_WS.fSpeed);
            const float fSine = fVerticalSpeed / fSpeed;
            arOutMovementVector_WS.fSpeed = fSpeed;
            // Q14: the sine clamped through the helper, then the sign chosen
            const float fClampedSine = Clamp(fSine, 0.0f, 1.0f);
            float fSign = 1.0f;
            if (zoutSpeedC > 0.0f)
                fSign = -1.0f;
            arOutMovementVector_WS.EulerAngles.x = asinf(fClampedSine) * fSign;
        }
    }
}
}   // namespace ns_MovementHandlerAgentStandard_PerformVectorDampening
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1425539c0  bspathfinding/MovementHandlerAgentStandard.cpp:209
namespace ns_ShouldReduceSpeedForRemainingDistanceToGoal {
struct MovementVector { char pad[0x10]; float fSpeed; };

namespace MovementUtils {
bool ComputeSpeedForDistanceAndTargetSpeed(float, float, float, float, float, float&, float&, bool);
}

bool ShouldReduceSpeedForRemainingDistanceToGoal(float aGoalSpeedC, float aGoalDistanceC, float aTimeDeltaC, bool abSoftGoalRadius, MovementVector* arInOutVector, float aAccelAndDeceleration)
{
    if (!(aGoalDistanceC > 0.0f) && !(aGoalSpeedC >= 5.0f))
        return true;
    float minSpeed = 5.0f;
    if (!abSoftGoalRadius && aGoalSpeedC < minSpeed)
        aGoalSpeedC = minSpeed;
    float ftimeToReachTarget = 0.0f;
    float speed = arInOutVector->fSpeed;
    float rem = aGoalDistanceC - speed * aTimeDeltaC;
    if (!(rem > 0.0f))
        rem = 0.0f;
    MovementUtils::ComputeSpeedForDistanceAndTargetSpeed(aAccelAndDeceleration, aAccelAndDeceleration, speed, aGoalSpeedC, rem, ftimeToReachTarget, speed, true);
    float now = arInOutVector->fSpeed;
    if (now > aGoalSpeedC) {
        if (now > speed)
            return true;
    }
    if (!(now >= aGoalSpeedC)) {
        if (!(now >= speed))
            return true;
    }
    return false;
}
}   // namespace ns_ShouldReduceSpeedForRemainingDistanceToGoal

// @f4 0x142553f60  bspathfinding/MovementHandlerAgentStandard.cpp:176
namespace ns_DampenFacingVelocity {
// DampenFacingVelocity_float: 255 bytes.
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
            float desiredYawAcceleration = (fDesired - aCurrentYawVelocityC) * fInvTimeDelta;
            float fMinAccel = -afMaxAngularAcceleration;
            float fClamped = desiredYawAcceleration > afMaxAngularAcceleration ? afMaxAngularAcceleration : (desiredYawAcceleration < fMinAccel ? fMinAccel : desiredYawAcceleration);
            float finalYawVelocity = fClamped * afTimeDelta + aCurrentYawVelocityC;
            arDampedYawVelocity = finalYawVelocity > aMaxVelocityCW ? aMaxVelocityCW : (finalYawVelocity < aMaxVelocityCCW ? aMaxVelocityCCW : finalYawVelocity);
        }
        else
        {
            arDampedYawVelocity = aCurrentYawVelocityC;
        }
    }
}
}   // namespace ns_DampenFacingVelocity
