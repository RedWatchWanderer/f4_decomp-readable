// Functions of Havok/physics/physics/dynamics/solver/event/hknpSolverEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dbd90
namespace ns_hknpContactSolverEvent_calculateContactPointPositions {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

struct hknpContactJacobian;
struct hkcdManifold4;

struct hknpContactSolverType {
    enum Enum : int;
};

struct hknpSolverInfo {
    unsigned char m_stepState[0x20];
    hkSimdFloat32 m_stepDeltaTime;
    unsigned char m_solverState[0x60];
    hkSimdFloat32 m_maxCorrectionVelocity;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class __declspec(align(16)) hknpMotion {
    unsigned char m_motionState[0x80];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
};

class hknpMotionManager {
public:
    unsigned char m_motionSlots[8];
    hkArray<hknpMotion> m_motions;
    unsigned char m_remainingState[0x220];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    unsigned char m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    hknpContactSolverType::Enum getContactSolverType() const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_contactSolverType;
    }

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

    const hknpSolverInfo& getSolverInfo() const { return m_solverInfo; }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpContactSolverType::Enum m_contactSolverType;
    unsigned char m_stateBeforeSolverInfo[0x1c];
    hknpSolverInfo m_solverInfo;
    unsigned char m_stateBeforeThreadSafetyCheck[0x2c0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpContactSolverEvent {
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifoldOut) const;

private:
    unsigned char m_eventHeader[0x10];
    const hknpContactJacobian* m_contactJacobian;
};

extern hknpBodyId hknpContactJacobianUtil_getBodyIdA(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);
extern hknpBodyId hknpContactJacobianUtil_getBodyIdB(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);

namespace hknpContactJacobianUtil {
void calculateContactPointsPosition(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian,
                                    const hknpSolverInfo& solverInfo, const hknpMotion& motionA,
                                    const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut);
}

// src: PC_PDB_2019 0x1416dbd90
void hknpContactSolverEvent::calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifoldOut) const
{
    const hknpBodyId bodyIdA = hknpContactJacobianUtil_getBodyIdA(world->getContactSolverType(), m_contactJacobian);
    const hknpBodyId bodyIdB = hknpContactJacobianUtil_getBodyIdB(world->getContactSolverType(), m_contactJacobian);
    const hknpMotion& motionA = world->getMotion(world->getBody(bodyIdA).m_motionId);
    const hknpMotion& motionB = world->getMotion(world->getBody(bodyIdB).m_motionId);
    const hknpContactSolverType::Enum solverType = world->getContactSolverType();
    hknpContactJacobianUtil::calculateContactPointsPosition(solverType, m_contactJacobian, world->getSolverInfo(),
                                                          motionA, motionB, manifoldOut);
}
}   // namespace ns_hknpContactSolverEvent_calculateContactPointPositions

// @f4 0x1416dbee0
namespace ns_hknpContactSolverEvent_predictCurrentContactPointDistances {
// src: PC_PDB_2019 0x1416dbee0  hknpContactSolverEvent::predictCurrentContactPointDistances (Havok 2014.1, hknpEvents)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

struct hknpMotionId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpBody
{
public:
    hkUint8 m_pad0[0x68];
    hknpMotionId m_motionId;
    hkUint8 m_pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    hkUint8 m_pad0[0x2c];
    int m_solverId;
    hkUint8 m_pad30[0x80 - 0x30];
};

struct hkcdManifold4
{
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) hkReal m_distances[4];
    hkVector4f m_positions[4];
};

class hknpSolverUtil
{
public:
    static void calculateProjectedPointVelocitiesUsingIntegratedVelocities(const hkcdManifold4& manifold, const hknpMotion* motionA,
                                                                          const hknpMotion* motionB, hkVector4f* __restrict projectedPointVelocitiesOut);
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
};

class hknpMotionManager
{
public:
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[id.value()]; }

    hkUint8 m_pad0[0x8];
    hkArray<hknpMotion> m_motions;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpBodyId id = bodyId;
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.getBody(id);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_motionManager.getMotion(motionId);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0xd8 - 0x10 - sizeof(hknpBodyManager)];
    hknpMotionManager m_motionManager;
    hkUint8 m_pad2[0x350 - 0xd8 - sizeof(hknpMotionManager)];
    hkSimdFloat32 m_deltaTime;
    hkUint8 m_pad3[0x690 - 0x360];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpContactSolverEvent
{
public:
    void predictCurrentContactPointDistances(hknpWorld* world, const hkcdManifold4& manifold, hkVector4f* contactPointDistances) const;

    hkUint8 m_header[0x8];
    hknpBodyId m_bodyIds[2];
};

void hknpContactSolverEvent::predictCurrentContactPointDistances(hknpWorld* world, const hkcdManifold4& manifold, hkVector4f* contactPointDistances) const
{
    const hknpBody& bodyA = world->getBody(m_bodyIds[0]);
    const hknpBody& bodyB = world->getBody(m_bodyIds[1]);
    const hknpMotion& motionA = world->getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = world->getMotion(bodyB.m_motionId);
    hkVector4f projectedPointVelocities;
    hknpSolverUtil::calculateProjectedPointVelocitiesUsingIntegratedVelocities(manifold, &motionA, &motionB, &projectedPointVelocities);
    hkVector4f distances; distances.load<4>(manifold.m_distances);
    contactPointDistances->setAddMul(distances, projectedPointVelocities, world->m_deltaTime);
}
}   // namespace ns_hknpContactSolverEvent_predictCurrentContactPointDistances

// @f4 0x1416dbfe0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpContactSolverEvent_calculateToi {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdManifold4 {
    int m_numPoints;
    hkReal m_minDistance;
    hkVector4f m_normal;
    hkVector4f m_manifoldVector;
    hkVector4f m_distances[1];
    hkVector4f m_positions[4];
};

class hknpWorld;

class hknpContactSolverEvent {
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifoldOut) const;
    void predictCurrentContactPointDistances(hknpWorld* world, const hkcdManifold4& manifold,
                                             hkVector4f* distancesOut) const;
    hkSimdFloat32 calculateToi(hknpWorld* world, const hkSimdFloat32& targetDistance) const;
};

// src: PC_PDB_2019 0x1416dbfe0
hkSimdFloat32 hknpContactSolverEvent::calculateToi(hknpWorld* world, const hkSimdFloat32& targetDistance) const
{
    hkcdManifold4 manifold;
    calculateContactPointPositions(world, &manifold);
    hkVector4f predictedDistances;
    predictCurrentContactPointDistances(world, manifold, &predictedDistances);

    const int numPoints = hkMath::min2(manifold.m_numPoints, 4);
    const hkVector4f& startDistances = manifold.m_distances[0];
    hkVector4f numerator;
    numerator.setSub(startDistances, targetDistance);
    hkVector4f zero;
    zero.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    numerator.setMin(numerator, zero);
    numerator.setSub(startDistances, numerator);

    hkVector4f denominator;
    denominator.setSub(startDistances, predictedDistances);
    denominator.setMax(denominator, hkVector4f::getConstant<HK_QUADREAL_EPS>());
    hkVector4f impactTimes;
    impactTimes.setDiv(numerator, denominator);

    switch (numPoints) {
    case 0:
        return hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    case 1:
        return impactTimes.horizontalMin<1>();
    case 2:
        return impactTimes.horizontalMin<2>();
    case 3:
        return impactTimes.horizontalMin<3>();
    default:
        return impactTimes.horizontalMin<4>();
    }
}
}   // namespace ns_hknpContactSolverEvent_calculateToi
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1416dc100
namespace ns_hknpContactImpulseEvent_printCommand {
// src: PC_PDB_2019 0x1416dc100
// hknpContactImpulseEvent::printCommand - one line on the console stream: the
// event state, the two body ids, and, while the manifold is still alive, the
// contact normal, the four contact positions and the accumulated impulses.


// The four contact points of a manifold, with the contact normal in between.
struct __declspec(align(16)) hkcdManifold4
{
    char m_unknown00[0x10];
    hkVector4f m_normal;             // 0x10
    char m_unknown20[0x20];
    hkVector4f m_positions[4];       // 0x40
};

class hknpWorld;

class hknpContactSolverEvent
{
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;

    char m_unknown00[8];
    unsigned int m_bodyIdA;          // 0x08
    unsigned int m_bodyIdB;          // 0x0c
    void* m_manifold;                // 0x10
};

struct hknpContactImpulseEvent : public hknpContactSolverEvent
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    char m_unknown18[8];
    unsigned char m_status;          // 0x20
    char m_unknown21[3];
    float m_frictionFactor;          // 0x24
    char m_unknown28[8];
    hkVector4f m_contactImpulses;    // 0x30
};

extern const char string_60[];

void hknpContactImpulseEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int bodyIdB = m_bodyIdB;
    unsigned int bodyIdA = m_bodyIdA;
    const char* status[4] = { "NONE", "STARTED", "FINISHED", "CONTINUED" };

    out << "hknpContactImpulseEvent " << status[m_status] << " bodyIds="
        << bodyIdA << string_60 << bodyIdB;

    if (m_manifold)
    {
        hkcdManifold4 manifold;
        calculateContactPointPositions(world, &manifold);

        out << " normal=" << manifold.m_normal
            << " pos0=" << manifold.m_positions[0]
            << " pos1=" << manifold.m_positions[1]
            << " pos2=" << manifold.m_positions[2]
            << " pos3=" << manifold.m_positions[3]
            << " impulses=" << m_contactImpulses;
    }
    else
    {
        out << " (manifold destroyed)";
    }
}
}   // namespace ns_hknpContactImpulseEvent_printCommand

// @f4 0x1416dc2b0
namespace ns_hknpContactImpulseClippedEvent_printCommand {
// src: PC_PDB_2019 0x1416dc2b0

class hknpWorld;

class __declspec(align(16)) hkVector4f {
public:
    float m_x, m_y, m_z, m_w;
};

struct __declspec(align(16)) hkcdManifold4 {
    int m_numPoints;
    int m_reserved0[3];
    hkVector4f m_normal;
    hkVector4f m_reserved1[2];
    hkVector4f m_positions[4];
};

class hkOstream {
public:
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int value);
    hkOstream& operator<<(const hkVector4f& value);
};

struct hknpContactSolverEvent {
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;

    unsigned __int64 m_eventData;
    unsigned int m_bodyIds[2];
};

struct hknpContactImpulseClippedEvent : hknpContactSolverEvent {
    float m_sumContactImpulseUnclipped;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpContactImpulseClippedEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    hkcdManifold4 manifold;
    calculateContactPointPositions(world, &manifold);

    const unsigned int body1 = m_bodyIds[1];
    const unsigned int body0 = m_bodyIds[0];
    out << "hknpContactImpulseClippedEvent bodyIds=" << body0 << "," << body1
        << " normal=" << manifold.m_normal
        << " pos0=" << manifold.m_positions[0]
        << " pos1=" << manifold.m_positions[1]
        << " pos2=" << manifold.m_positions[2]
        << " pos3=" << manifold.m_positions[3];
}
}   // namespace ns_hknpContactImpulseClippedEvent_printCommand

// @f4 0x1416dc3c0
namespace ns_hknpConstraintForceEvent_printCommand {
void hkOstream_operator_shl_hkOStream_2(void*, const char*, void*);

void hknpConstraintForceEvent_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_operator_shl_hkOStream_2(apArg3, "ConstraintForceEvent", apArg3);
}
}   // namespace ns_hknpConstraintForceEvent_printCommand

// @f4 0x1416dc3e0
namespace ns_hknpConstraintForceExceededEvent_printCommand {
void hkOstream_operator_shl_hkOStream_2(void*, const char*, void*);

void hknpConstraintForceExceededEvent_printCommand(void* apArg1, void* apArg2, void* apArg3)
{
    hkOstream_operator_shl_hkOStream_2(apArg3, "ConstraintForceExceededEvent", apArg3);
}
}   // namespace ns_hknpConstraintForceExceededEvent_printCommand

// @f4 0x1416dc400
namespace ns_hknpLinearIntegrationClippedEvent_printCommand {
class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(uint32_t value);
    hkOstream& operator<<(const hkVector4f& value);
};

class hknpWorld;

class hknpLinearIntegrationClippedEvent
{
public:
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1416dc400
void hknpLinearIntegrationClippedEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    uint32_t id = *(const uint32_t*)((const uint8_t*)this + 8);
    const hkVector4f& stolenVelocity = *(const hkVector4f*)((const uint8_t*)this + 0x10);
    out << "LinearIntegrationClippedCommand Id=" << id << " StolenVel =" << stolenVelocity;
}
}   // namespace ns_hknpLinearIntegrationClippedEvent_printCommand

// @f4 0x1416dc480
namespace ns_hknpWorld_getContactSolverType {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpContactSolverType
{
public:
    enum Enum
    {
        Enum_Default = 0
    };
};

class hknpWorld
{
public:
    hknpContactSolverType::Enum getContactSolverType() const;

    unsigned char m_pad_0000[0x310];                        // +0x000
    hknpContactSolverType::Enum m_contactSolverType;        // +0x310
    unsigned char m_pad_0314[0x690 - 0x314];                // +0x314
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x1416dc480
hknpContactSolverType::Enum hknpWorld::getContactSolverType() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_contactSolverType;
}
}   // namespace ns_hknpWorld_getContactSolverType
