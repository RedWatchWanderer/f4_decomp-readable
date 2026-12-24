// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3A.h"
#include "IMovementState.h"
#include "BSFixedString.h"

// @f4 0x142509c80
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementAgentPathFollowerStandard_ShouldRotateTowardsMovementVector {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

static __forceinline __m128 dot3(__m128 a, __m128 b) {
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(product, yz);
}

extern const __m128 DirectX_g_XMInfinity;
static __forceinline void normalize(NiPoint3A &direction) {
    __m128 v = direction;
    __m128 square = dot3(v, v);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    __m128 unit = _mm_div_ps(v, length);
    unit = _mm_and_ps(unit, _mm_cmpneq_ps(length, _mm_setzero_ps()));
    direction = _mm_and_ps(unit, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}
// The state dispatch uses point outputs and Boolean queries in slots 3, 4, 9, 22 and 24.
struct MovementStateMethods {
    void *identity[3];
    void (*getLocation)(IMovementState *, NiPoint3 &);
    void (*getEulerAngles)(IMovementState *, NiPoint3 &);
    void *speeds[4];
    void (*getMovementRotation)(IMovementState *, NiPoint3 &);
    void *dimensions[12];
    bool (*useVelocityObstacles)(IMovementState *);
    void *collisionFilter;
    bool (*canRotate)(IMovementState *);
};
static inline const MovementStateMethods *stateMethods(IMovementState *state) {
    return *reinterpret_cast<const MovementStateMethods *const *>(state);
}
extern float IMovementState_DenormalizeSpeed(const IMovementState *, float);
class BSPathingFaceTarget {
  public:
    bool HasFaceTarget() const;
};
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void *heap;
};
struct SphereArena;
extern void BSTObjectArena_dtor_MovementControllerAI(SphereArena *);
struct SphereArena : BSTObjectArenaScrapAllocBase {
    void *head;
    void **link;
    void *tail, *spare, *back, *front;
    unsigned count;

    SphereArena() {
        head = 0;
        link = &head;
        tail = 0;
        spare = 0;
        back = 0;
        front = 0;
        count = 0;
    }
    ~SphereArena() { BSTObjectArena_dtor_MovementControllerAI(this); }
};
struct MotionQuery : IMovementInterface {
    virtual void getMotion();
    virtual void getTranslation();
    virtual void getRotation();
    virtual bool allowRotation() const;
};
struct FacingQuery : IMovementInterface {
    virtual BSPathingFaceTarget *faceTarget() const;
};
struct ObstacleQuery : IMovementInterface {
    virtual void getObstacles();
    virtual bool getSpheres(SphereArena &) const;
};
struct IMovementControllerRegisterInterface {
    virtual ~IMovementControllerRegisterInterface();
    virtual void registerInterface(const BSFixedString &, IMovementInterface *);
    virtual void removeInterface(const BSFixedString &);
    virtual IMovementInterface *findInterface(const BSFixedString &) const;
};
struct IMovementParameters {
    struct Methods {
        void *destructor;
        float (*normalizedSpeed)(IMovementParameters *);
    } *methods;
};
struct BSPathingRequest {
    char settings[0xc0];
    struct {
        float radius;
    } ActorAttributes;
    char requestData[0x3c];
    IMovementParameters *spDefaultParameters;
};
class BSPathingSolution;
struct PathFollowerStateUpdateData;
class MovementAgentPathFollowerStandard {
    char agentHeader[0x10];
    IMovementState *pMovementState;
    char stateData[0x168];
    __declspec(align(16)) NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    char followerState[0x10];
    // The two intrusive handles are read only as pointers. Neither changes ownership here.
    BSPathingRequest *spRequest;
    BSPathingSolution *spPath;
    template <class T> T *query(const BSFixedString &key) const {
        return pRegisterInterface ? static_cast<T *>(pRegisterInterface->findInterface(key)) : 0;
    }
    bool ShouldRotateTowardsMovementVector(const PathFollowerStateUpdateData *, bool &, bool &) const;
};
extern const BSFixedString IMovementMotionDrivenControl_TypeString, IMovementQueryState_TypeString, IMovementQueryActorAvoidance_TypeString;
extern float MaxAngleToConsiderFacingPathWhileMovingSC, fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard, fMaxCollisionTimeSC_uValue_str;
extern bool IMovementState_CanStrafe(const IMovementState *);

extern bool IMovementState_RequestedMoving(const IMovementState *);
class PathFollowerStateFollowPathToParameter {
  public:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData &, NiPoint3A &);
    static bool ComputeCurrentPathDirection(const BSPathingSolution &, const NiPoint3A &, float, float,
                                            const NiPoint3A &, NiPoint3A &);
};
// The caller passes the arena by const reference as the first argument.
extern bool MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(const SphereArena &, const NiPoint3 &, const NiPoint3 &, bool, float &);

// src: PC_PDB_2019 0x142509c80
bool MovementAgentPathFollowerStandard::ShouldRotateTowardsMovementVector(
    const PathFollowerStateUpdateData *apUpdateData, bool &arbAllowRotationViaLocomotion,
    bool &arbAllowRotationViaAnimation) const {
    bool rotate = false;
    MotionQuery *control = query<MotionQuery>(IMovementMotionDrivenControl_TypeString);
    bool allowed = !control || control->allowRotation();
    if (spPath && stateMethods(pMovementState)->canRotate(pMovementState) && allowed) {
        bool canStrafe = IMovementState_CanStrafe(pMovementState);
        FacingQuery *facing = query<FacingQuery>(IMovementQueryState_TypeString);
        bool faceTarget = facing && facing->faceTarget()->HasFaceTarget();
        bool moving = IMovementState_RequestedMoving(pMovementState);
        __declspec(align(16)) NiPoint3A location(NiPoint3::ZERO);
        stateMethods(pMovementState)->getLocation(pMovementState, location);
        __declspec(align(16)) NiPoint3A movementRotation(NiPoint3::ZERO);
        stateMethods(pMovementState)->getEulerAngles(pMovementState, movementRotation);
        if (moving) {
            __declspec(align(16)) NiPoint3A movementVector;
            stateMethods(pMovementState)->getMovementRotation(pMovementState, movementVector);
            movementRotation = _mm_add_ps(_mm_load_ps(&movementRotation.x), _mm_load_ps(&movementVector.x));
        }
        __declspec(align(16)) NiPoint3A pathDirection(NiPoint3::ZERO);
        if (apUpdateData)
            PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(*apUpdateData, pathDirection);
        else {
            float radius = spRequest->ActorAttributes.radius;
            __declspec(align(16)) NiPoint3A deltaToPath = LastPointOnPath - location;
            PathFollowerStateFollowPathToParameter::ComputeCurrentPathDirection(
                *spPath, deltaToPath, radius, fLastParameter, LastPointOnPath, pathDirection);
        }
        if (pathDirection.x != 0.0f || pathDirection.y != 0.0f) {
            float angle = movementRotation.z - pathDirection.GetZAngleFromVector();
            const float pi = 3.14159265f;
            if (angle > pi)
                angle = fmodf(angle - (-pi), 2 * pi) - pi;
            else if (angle < -pi)
                angle = fmodf(angle - (-pi), 2 * pi) + pi;
            rotate = fabsf(angle) >= (moving ? MaxAngleToConsiderFacingPathWhileMovingSC : fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard) && (!canStrafe || !faceTarget);
            if (rotate && spRequest && stateMethods(pMovementState)->useVelocityObstacles(pMovementState)) {
                ObstacleQuery *queryObstacles = query<ObstacleQuery>(IMovementQueryActorAvoidance_TypeString);
                if (queryObstacles) {
                    SphereArena sphereObstacles;
                    if (queryObstacles->getSpheres(sphereObstacles) && sphereObstacles.count) {
                        normalize(pathDirection);
                        IMovementParameters *params = spRequest->spDefaultParameters;
                        IMovementState *state = pMovementState;
                        float speed = IMovementState_DenormalizeSpeed(state, params->methods->normalizedSpeed(params));
                        pathDirection = _mm_mul_ps(pathDirection, _mm_set1_ps(speed));
                        float fminTOI = FLT_MAX;
                        rotate = MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(sphereObstacles, location, pathDirection, false, fminTOI) ||
                                 fminTOI >= fMaxCollisionTimeSC_uValue_str;
                    }
                }
            }
            arbAllowRotationViaLocomotion = rotate;
            arbAllowRotationViaAnimation = rotate;
        }
    }
    return rotate;
}
}   // namespace ns_MovementAgentPathFollowerStandard_ShouldRotateTowardsMovementVector
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
