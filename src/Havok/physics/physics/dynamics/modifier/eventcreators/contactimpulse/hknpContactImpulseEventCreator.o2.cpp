// Functions of Havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpContactImpulseEventCreator in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14177e690
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpContactImpulseEventCreator_postContactSolve {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
    hkUint32 m_serialAndIndex;
};

struct hknpContactJacobian;

namespace hknpContactSolverType
{
    enum Enum { };
}

int hknpContactJacobianUtil_getNumContactPoints(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId hknpContactJacobianUtil_getBodyIdA(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
hknpBodyId hknpContactJacobianUtil_getBodyIdB(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);
int hknpContactJacobianUtil_getManifoldType(hknpContactSolverType::Enum type, const hknpContactJacobian* jac);

struct hkCommand
{
    hkCommand(hkUint8 primaryType, hkUint16 secondaryType, int sizeInBytes)
        : m_sizePaddedTo16(hkUint16(sizeInBytes)), m_filterBits(0), m_primaryType(primaryType),
          m_secondaryType(secondaryType)
    {
    }
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hkSecondaryCommandDispatcher
{
    virtual ~hkSecondaryCommandDispatcher();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void exec(const hkCommand& command);
};

struct hknpManifoldCollisionCache
{
    char pad0[0x23];
    hkUint8 m_bodyAndMaterialFlags;
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x40];
    hknpContactSolverType::Enum m_contactSolverType;
    char pad44[0x3a0 - 0x44];
    hkSecondaryCommandDispatcher* m_commandDispatcher;

    void execCommand(const hkCommand& command) const { m_commandDispatcher->exec(command); }
};

struct hknpContactJacobianInfo
{
    const hknpContactJacobian* m_contactJacobian;
    hkUint8 m_manifoldIndex;
    hkUint8 m_contactSolverType;
};

struct hknpContactImpulseEvent : public hkCommand
{
    enum Status { STATUS_STARTED = 1, STATUS_FINISHED = 2, STATUS_CONTINUED = 3, STATUS_NONE = 4 };

    hknpContactImpulseEvent(hknpBodyId idA, hknpBodyId idB)
        : hkCommand(3, 3, sizeof(hknpContactImpulseEvent))
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }
    hknpBodyId m_bodyIds[2];
    hknpContactJacobianInfo m_jacobianInfo;
    hkUint8 m_status;
    float m_frictionFactor;
    hkVector4f m_contactImpulses;
};

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpContactJacobian* m_contactJacobian;
        const hknpContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };
    virtual ~hknpModifier() {}
};

class hknpContactImpulseEventCreator : public hknpModifier
{
public:
    virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input,
        const hkVector4f& contactImpulses, float frictionFactor);
};

// src: PC_PDB_2019 0x14177e690
void hknpContactImpulseEventCreator::postContactSolve(const hknpSimulationThreadContext& tl,
    const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFactor)
{
    hknpManifoldCollisionCache* cache = input.m_collisionCache;
    const int numPoints = hknpContactJacobianUtil_getNumContactPoints(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdA = hknpContactJacobianUtil_getBodyIdA(tl.m_contactSolverType, input.m_contactJacobian);
    hknpBodyId bodyIdB = hknpContactJacobianUtil_getBodyIdB(tl.m_contactSolverType, input.m_contactJacobian);
    if (hknpContactJacobianUtil_getManifoldType(tl.m_contactSolverType, input.m_contactJacobian) == 0)
    {
        const hkVector4f impulses = contactImpulses;
        const int isImpulseApplied = impulses.greaterZero().anyIsSet(hkVector4fComparison::Mask((1 << numPoints) - 1)) ? 1 : 0;

        if (cache)
        {
            const int wasImpulseApplied = cache->m_bodyAndMaterialFlags & 1;
            if (isImpulseApplied)
            {
                cache->m_bodyAndMaterialFlags |= 1;
            }
            else
            {
                cache->m_bodyAndMaterialFlags &= ~1;
            }

            const int status = (wasImpulseApplied << 1) | isImpulseApplied;
            if (status == 0)
            {
                return;
            }
            if (status == hknpContactImpulseEvent::STATUS_CONTINUED)
            {
                if (!(cache->m_bodyAndMaterialFlags & 2))
                {
                    return;
                }
            }
            else if (status == hknpContactImpulseEvent::STATUS_FINISHED)
            {
                if (!(cache->m_bodyAndMaterialFlags & 4))
                {
                    return;
                }
            }
            else if (status == hknpContactImpulseEvent::STATUS_STARTED)
            {
                cache->m_bodyAndMaterialFlags &= ~6;
            }

            hknpContactImpulseEvent event(bodyIdA, bodyIdB);
            event.m_status = hkUint8(status);
            event.m_contactImpulses = impulses;
            event.m_frictionFactor = frictionFactor;
            event.m_jacobianInfo.m_contactJacobian = input.m_contactJacobian;
            event.m_jacobianInfo.m_manifoldIndex = hkUint8(input.m_manifoldIndex);
            event.m_jacobianInfo.m_contactSolverType = hkUint8(tl.m_contactSolverType);
            tl.execCommand(event);
        }
        else if (isImpulseApplied)
        {
            hknpContactImpulseEvent event(bodyIdA, bodyIdB);
            event.m_status = hknpContactImpulseEvent::STATUS_NONE;
            event.m_contactImpulses = impulses;
            event.m_frictionFactor = frictionFactor;
            event.m_jacobianInfo.m_contactJacobian = input.m_contactJacobian;
            event.m_jacobianInfo.m_manifoldIndex = hkUint8(input.m_manifoldIndex);
            event.m_jacobianInfo.m_contactSolverType = hkUint8(tl.m_contactSolverType);
            tl.execCommand(event);
        }
    }
}
}   // namespace ns_hknpContactImpulseEventCreator_postContactSolve
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
