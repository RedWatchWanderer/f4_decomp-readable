// Functions of Havok/behavior/behavior/utils/hkbHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14198b0e0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbHandle_getExtrapolatedWorldFromHandle {
#define g_vectorfConstants g_vectorfConstants_2

class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf &transform) const;
};
class hkbSpatialQueryInterface {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void lock();
    virtual void unlock();
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8();
    virtual void p9(); virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13();
    virtual void getRigidBodyTransformImpl(void *rigidBody, hkQsTransformf &transformOut) const;
    virtual void getRigidBodyFutureTransformImpl(void *rigidBody, hkReal timestep, hkQsTransformf &futureTransformOut) const;
};
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame *m_frame;
    void *m_rigidBody;
    hkbCharacter *m_character;
    void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                        hkReal timeStep) const;
};

// src: PC_PDB_2019 0x14198b0e0
void hkbHandle::getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                               hkReal timeStep) const {
    if (!m_rigidBody && !m_character) {
        worldFromHandle.setIdentity();
        return;
    }
    hkTransformf frameFromRoot;
    if (!m_frame) {
        frameFromRoot.setIdentity();
    } else {
        m_frame->getTransformToRoot(frameFromRoot);
    }
    if (!m_rigidBody) {
        return;
    }
    if (!physicsInterface) {
        worldFromHandle.setIdentity();
        return;
    }
    hkQsTransformf rigidBodyTransform;
    physicsInterface->lock();
    if (timeStep > 0.0f) {
        physicsInterface->getRigidBodyFutureTransformImpl(m_rigidBody, timeStep, rigidBodyTransform);
    } else {
        physicsInterface->getRigidBodyTransformImpl(m_rigidBody, rigidBodyTransform);
    }
    physicsInterface->unlock();
    worldFromHandle.setMul(rigidBodyTransform, frameFromRoot);
}
}   // namespace ns_hkbHandle_getExtrapolatedWorldFromHandle
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14198b240
namespace ns_hkbHandle_areHandlesSame {
struct CompareRecord {
    uint8_t unk00[0x10];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint16_t field28;
};

bool hkbHandle_areHandlesSame(const CompareRecord* lhs, const CompareRecord* rhs)
{
    return lhs->field10 == rhs->field10
        && lhs->field18 == rhs->field18
        && lhs->field20 == rhs->field20
        && lhs->field28 == rhs->field28;
}
}   // namespace ns_hkbHandle_areHandlesSame
