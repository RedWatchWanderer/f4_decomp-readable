// Functions of shared/pathfinding/movement/MovementHandlerAgentPlayerControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140284dc0
namespace ns_MovementHandlerAgentPlayerControls_Update {
extern "C" float fmodf(float, float);

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct MovementData {
    NiPoint3A uiUnknown00; // meaning unknown
    NiPoint3A uiUnknown10; // meaning unknown
    float uiUnknown20; // meaning unknown
};

struct MovementHandlerOutputDataSmallDelta : MovementData {
    float fTimeDelta;
};

struct MovementTweenerAgentOutputData {
    NiPoint3 DeltaVector;
    NiPoint3 DeltaRotation;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template<class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct IMovementState;
class MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementState* pMovementState; // inferred from constructor
};

struct IMovementHandlerAgent { virtual ~IMovementHandlerAgent(); };
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};
struct IMovementSetPlayerControls { virtual ~IMovementSetPlayerControls(); };
struct IMovementQueryDesiredDeltas { virtual ~IMovementQueryDesiredDeltas(); };
class BSFixedString;
struct IMovementTweenerAgent {
    virtual ~IMovementTweenerAgent();
    virtual const BSFixedString& GetAgentType() const = 0;
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData&) = 0;
};

namespace MovementLargeDelta {
    struct IdleSelectionData {
        unsigned int uiUnknown00; // meaning unknown
        unsigned int uiUnknown04; // meaning unknown
        unsigned int uiUnknown08; // meaning unknown
        unsigned int uiUnknown0C; // meaning unknown
    };
}

struct IMovementControllerRegisterInterface;
class MovementHandlerAgentPlayerControls : public MovementHandlerAgent, public IMovementSetPlayerControls,
                                          public IMovementQueryDesiredDeltas, public IMovementTweenerAgent {
    virtual void Update(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerAgentOutputData& arRetData);
    bool CheckIdleState();

    MovementLargeDelta::IdleSelectionData LastSelectedEnum;
    float LastSelectedIdleToDirection;
    float CurrentFrameToDirection;
    float NewIdleSelectionDelay;
    float DisableLargeDeltaTimer;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
};

extern const NiPoint3 NiPoint3_ZERO_2;
extern const float DEG_TO_RAD_MovementHandlerAgentPlayerControls; // DEG_TO_RAD
extern SettingT<INISettingCollection> ThirdPersonTransitionExtraAngularSpeed; // fThirdPersonTransitionExtraAngularSpeed

// src: PC_PDB_2019 0x140284dc0
void MovementHandlerAgentPlayerControls::Update(const MovementHandlerOutputDataSmallDelta& arUpdateData,
                                               MovementTweenerAgentOutputData& arRetData) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    arRetData.DeltaVector = NiPoint3_ZERO_2;
    if (CheckIdleState()) {
        const float maxTurn = ThirdPersonTransitionExtraAngularSpeed.uValue.f * DEG_TO_RAD_MovementHandlerAgentPlayerControls * arUpdateData.fTimeDelta;
        const float pi = 3.14159265358979323846f;
        const float minAngle = -pi;
        float delta = CurrentFrameToDirection - LastSelectedIdleToDirection;
        if (delta > pi)
            delta = fmodf(delta - minAngle, 2.0f * pi) - pi;
        else if (delta < minAngle)
            delta = fmodf(delta - minAngle, 2.0f * pi) + pi;

        const float minTurn = -maxTurn;
        if (delta > maxTurn)
            delta = maxTurn;
        else if (delta < minTurn)
            delta = minTurn;

        LastSelectedIdleToDirection += delta;
        arRetData.DeltaRotation.x = 0.0f;
        arRetData.DeltaRotation.y = 0.0f;
        arRetData.DeltaRotation.z = delta;
    } else {
        arRetData.DeltaRotation = NiPoint3_ZERO_2;
    }
}
}   // namespace ns_MovementHandlerAgentPlayerControls_Update
