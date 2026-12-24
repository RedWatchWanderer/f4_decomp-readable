// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "IMovementState.h"
#include "BSPathingLocation.h"
#include <math.h>

// @f4 0x142508190
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerStandard_EndIdleIsValid {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSPathingFaceTarget;
class BSPathingSolution;
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void UnregisterInterface();
    virtual IMovementInterface *GetInterfaceByName(const BSFixedString &name);
};

struct IdlePermission : IMovementInterface {
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual bool AllowsIdle() const;
};
struct FaceTargetQuery : IMovementInterface {
    virtual const BSPathingFaceTarget *GetFaceTarget() const;
    virtual bool IsFaceTargetDone() const;
};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest {
public:
    unsigned char requestBase[0x10], Start[0x38];
    BSPathingGoal Goal;
    unsigned char pathSettings[0xa0];
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};
struct IdleMovementData {
    NiPoint3A Translation, Rotation, StartVelocity, EndVelocity;
    unsigned char rotationAndTiming[0x90];
};
struct IdleResultMovementData {
    IdleMovementData MovementData;
    BSFixedString DynamicAnimationFilename;
    unsigned IdleFormID;
};
class PathIdleData {
public:
    unsigned char correctionState[0xa0];
    IdleResultMovementData IdleData;
    float StrafingZAngle;
    bool UsingGoalAngle, StrafingIdle;
};

class MovementAgentPathFollowerStandard {
    unsigned char agentBase[0x10];
    const IMovementState *pMovementState;
    unsigned char followerState[0x180];
    IMovementControllerRegisterInterface *pRegisterInterface;
    unsigned char lockAndState[0x10];
    BSPathingRequest *spRequest;
    BSPathingSolution *spPath;
    PathIdleData *spStoredIdle;

    template<class T> T *Query(const BSFixedString &name) {
        return pRegisterInterface ? static_cast<T *>(pRegisterInterface->GetInterfaceByName(name)) : 0;
    }
    bool EndIdleIsValid();
};

extern const BSFixedString IMovementMotionDrivenControl_TypeString, IMovementQueryState_TypeString;
extern const NiTransform NiTransform_IDENTITY;
extern const float MaxAllowableStrafingAngleErrorSC, fMinMoveSpeedSqrS_MovementAgentPathFollowerStandard;
extern void IMovementState_GetTransform(const IMovementState *, NiTransform &);
extern float IMovementState_DenormalizeSpeed(const IMovementState *, float);
extern void BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3_bool(const BSPathingFaceTarget *, const NiPoint3A &, const NiPoint3A &,
                          const NiPoint3A &, const NiPoint3A &, NiPoint3 &, bool);
extern void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData *);

// src: PC_PDB_2019 0x142508190
bool MovementAgentPathFollowerStandard::EndIdleIsValid() {
    bool valid = false;
    IdlePermission *condition = Query<IdlePermission>(IMovementMotionDrivenControl_TypeString);
    bool allowed = !condition || condition->AllowsIdle();
    if (spStoredIdle && allowed && !spRequest->bDisablePathEndIdle) {
        NiTransform actorTransform;
        actorTransform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
        actorTransform.m_fScale = 1.0f;
        _mm_store_ps(&actorTransform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));
        IMovementState_GetTransform(pMovementState, actorTransform);
        if (spStoredIdle->StrafingIdle) {
            FaceTargetQuery *control = Query<FaceTargetQuery>(IMovementQueryState_TypeString);
            if (control && !control->IsFaceTargetDone()) {
                const BSPathingFaceTarget *target = control->GetFaceTarget();
                NiPoint3 faceTargetAngleWS;
                BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3_bool(target, actorTransform.m_Translate, NiPoint3::ZERO,
                              actorTransform.m_Translate, NiPoint3::ZERO, faceTargetAngleWS, false);
                float delta = spStoredIdle->StrafingZAngle - faceTargetAngleWS.z;
                const float pi = 3.14159265f;
                if (delta > pi)
                    delta = fmodf(delta - (-pi), 2 * pi) - pi;
                else if (delta < -pi)
                    delta = fmodf(delta - (-pi), 2 * pi) + pi;
                if (fabsf(delta) < MaxAllowableStrafingAngleErrorSC) {
                    spStoredIdle->StrafingZAngle = faceTargetAngleWS.z;
                    valid = true;
                }
            }
        } else if (spRequest) {
            float speed = IMovementState_DenormalizeSpeed(pMovementState, spRequest->Goal.fNormalizedSpeedAtGoal);
            float squared = spStoredIdle->IdleData.MovementData.EndVelocity.SqrXYLength();
            if ((speed < 5 && squared < fMinMoveSpeedSqrS_MovementAgentPathFollowerStandard) ||
                (speed >= 5 && squared >= fMinMoveSpeedSqrS_MovementAgentPathFollowerStandard))
                valid = true;
        }
    }
    if (!valid) {
        PathIdleData *old = spStoredIdle;
        if (old) {
            spStoredIdle = 0;
            BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(old);
        }
    }
    return valid;
}
}   // namespace ns_MovementAgentPathFollowerStandard_EndIdleIsValid
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
