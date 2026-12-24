// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1414b47e0
namespace ns_hknpWorld_applyHardKeyFrame {
struct hknpBodyId
{
    int m_value;
};

class hkVector4f
{
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkQuaternionf
{
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime, hkVector4f& angularVelocity, hkVector4f& linearVelocity) const;
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime);
};

// src: PC_PDB_2019 0x1414b47e0
void hknpWorld::applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    hkVector4f angularVelocity;
    hkVector4f linearVelocity;
    computeHardKeyFrame(bodyId, targetPosition, targetOrientation, deltaTime, angularVelocity, linearVelocity);
    setBodyVelocity(bodyId, angularVelocity, linearVelocity);
}
}   // namespace ns_hknpWorld_applyHardKeyFrame

// @f4 0x1414b4b10
namespace ns_hknpWorld_setBodyCollisionFilterInfo {
struct hknpBodyId
{
    int m_value;
};

struct hknpBody
{
    unsigned char m_padding00_40[0x40];
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned char m_padding48_68[0x68 - 0x48];
    int m_motionId;
    unsigned int m_broadPhaseId;
    unsigned char m_padding70_90[0x90 - 0x70];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x538 - 0x10 - sizeof(hknpBodyManager)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid2[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void setBodyCollisionFilterInfo(hknpBodyId bodyId, unsigned int collisionFilterInfo, RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b4b10
void hknpWorld::setBodyCollisionFilterInfo(hknpBodyId bodyId, unsigned int collisionFilterInfo, RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    hknpBody* body;
    {
        hknpWriteAccessGuard bodyGuard(m_threadSafetyCheck);
        body = &m_bodyManager.m_bodies[bodyId.m_value];
    }
    if (body->m_collisionFilterInfo != collisionFilterInfo)
    {
        body->m_collisionFilterInfo = collisionFilterInfo;
        if (cacheBehavior == REBUILD_CACHES && body->m_broadPhaseId + 1 != 0)
            rebuildBodyCollisionCaches(bodyId);
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_setBodyCollisionFilterInfo

// @f4 0x1414b4bd0
namespace ns_hknpWorld_setBodyMaterial {
struct hknpBodyId
{
    int m_value;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpBody
{
    unsigned char m_padding00_70[0x70];
    unsigned short m_materialId;
    unsigned char m_padding72_90[0x90 - 0x72];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x538 - 0x10 - sizeof(hknpBodyManager)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid2[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void setBodyMaterial(hknpBodyId bodyId, hknpMaterialId materialId, RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b4bd0
void hknpWorld::setBodyMaterial(hknpBodyId bodyId, hknpMaterialId materialId, RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    hknpBody* pBody;
    {
        hknpWriteAccessGuard bodyGuard(m_threadSafetyCheck);
        pBody = &m_bodyManager.m_bodies[bodyId.m_value];
    }
    if (pBody->m_materialId != materialId.m_value)
    {
        pBody->m_materialId = materialId.m_value;
        if (cacheBehavior == REBUILD_CACHES)
            rebuildBodyCollisionCaches(bodyId);
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_setBodyMaterial

// @f4 0x1414b4c80
namespace ns_hknpWorld_setBodyQuality {
struct hknpBodyId
{
    int m_value;
};

struct hknpBodyQualityId
{
    unsigned char m_value;
};

struct hknpBody
{
    unsigned char m_padding00_72[0x72];
    unsigned char m_qualityId;
    unsigned char m_padding73_90[0x90 - 0x73];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x538 - 0x10 - sizeof(hknpBodyManager)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid2[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void setBodyQuality(hknpBodyId bodyId, hknpBodyQualityId qualityId, RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b4c80
void hknpWorld::setBodyQuality(hknpBodyId bodyId, hknpBodyQualityId qualityId, RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    hknpBody* pBody;
    {
        hknpWriteAccessGuard bodyGuard(m_threadSafetyCheck);
        pBody = &m_bodyManager.m_bodies[bodyId.m_value];
    }
    if (pBody->m_qualityId != qualityId.m_value)
    {
        pBody->m_qualityId = qualityId.m_value;
        if (cacheBehavior == REBUILD_CACHES)
            rebuildBodyCollisionCaches(bodyId);
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_setBodyQuality

// @f4 0x1414b4f00
namespace ns_hknpWorld_setBodyMotionProperties {
struct hknpBodyId
{
    int m_value;
};

struct hknpMotionPropertiesId
{
    unsigned short m_value;
};

struct hknpMotionId
{
    int m_value;
};

struct hknpBody
{
    unsigned char m_padding00_68[0x68];
    hknpMotionId m_motionId;
    unsigned char m_padding6c_90[0x90 - 0x6c];
};

struct hknpMotion
{
    unsigned char m_padding00_38[0x38];
    hknpMotionPropertiesId m_motionPropertiesId;
    unsigned char m_padding3a_80[0x80 - 0x3a];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpMotion* m_motions;
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0xd8 - 0x10 - sizeof(hknpBodyManager)];
    hknpMotionManager m_motionManager;
    unsigned char m_mid2[0x538 - 0xd8 - sizeof(hknpMotionManager)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid3[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotionProperties(hknpBodyId bodyId, hknpMotionPropertiesId motionPropertiesId);
};

// src: PC_PDB_2019 0x1414b4f00
void hknpWorld::setBodyMotionProperties(hknpBodyId bodyId, hknpMotionPropertiesId motionPropertiesId)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    hknpBody* body;
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
        body = &m_bodyManager.m_bodies[bodyId.m_value];
    }
    hknpMotionId motionId = body->m_motionId;
    hknpMotion* motion;
    {
        hknpWriteAccessGuard motionGuard(m_threadSafetyCheck);
        motion = &m_motionManager.m_motions[motionId.m_value];
    }
    if (motion->m_motionPropertiesId.m_value != motionPropertiesId.m_value)
    {
        motion->m_motionPropertiesId = motionPropertiesId;
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_setBodyMotionProperties

// @f4 0x1414b5ca0
namespace ns_hknpWorld_enableBodyFlags {
struct hknpBodyId
{
    int m_value;
};

struct hknpCollisionFlags
{
    unsigned int m_value;

    unsigned int get() { m_value &= 0xfffffff0u; return m_value; }
};

struct hknpBody
{
    unsigned char m_padding00_40[0x40];
    unsigned int m_collisionFlags;
    unsigned char m_padding44_90[0x90 - 0x44];
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class SignalBase
{
public:
    virtual ~SignalBase();
    virtual void op1();
    virtual void op2();
    virtual void fire(hknpBodyId* bodyId, int value);
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x178 - 0x10 - sizeof(hknpBodyManager)];
    SignalBase* m_signal;
    unsigned char m_mid2[0x538 - 0x178 - sizeof(SignalBase*)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid3[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags enabledFlags, RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b5ca0
void hknpWorld::enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags enabledFlags, RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    unsigned int enabled = enabledFlags.get();
    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    unsigned int oldFlags = body.m_collisionFlags;
    if ((oldFlags & enabled) != enabled)
    {
        body.m_collisionFlags = oldFlags | enabled;
        m_signal->fire(&bodyId, 1);
        if (cacheBehavior == REBUILD_CACHES)
            rebuildBodyCollisionCaches(bodyId);
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_enableBodyFlags

// @f4 0x1414b5d60
namespace ns_hknpWorld_disableBodyFlags {
struct hknpBodyId
{
    int m_value;
};

struct hknpCollisionFlags
{
    unsigned int m_value;

    unsigned int get() { m_value &= 0xfffffff0u; return m_value; }
};

struct hknpBody
{
    unsigned char m_padding00_40[0x40];
    unsigned int m_collisionFlags;
    unsigned char m_padding44_90[0x90 - 0x44];
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class SignalBase
{
public:
    virtual ~SignalBase();
    virtual void op1();
    virtual void op2();
    virtual void fire(hknpBodyId* bodyId, int value);
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x178 - 0x10 - sizeof(hknpBodyManager)];
    SignalBase* m_signal;
    unsigned char m_mid2[0x538 - 0x178 - sizeof(SignalBase*)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid3[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags disabledFlags, RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b5d60
void hknpWorld::disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags disabledFlags, RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    unsigned int disabled = disabledFlags.get();
    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    unsigned int oldFlags = body.m_collisionFlags;
    if (oldFlags & disabled)
    {
        body.m_collisionFlags = oldFlags & ~disabled;
        m_signal->fire(&bodyId, 1);
        if (cacheBehavior == REBUILD_CACHES)
            rebuildBodyCollisionCaches(bodyId);
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_disableBodyFlags

// @f4 0x1414b5e20
namespace ns_hknpWorld_enableBodySpuFlags {
struct hknpBodyId
{
    int m_value;
};

struct hknpBody
{
    enum SpuFlagsEnum
    {
    };

    unsigned char m_padding00_7E[0x7e];
    unsigned char m_spuFlags;
    unsigned char m_padding7F_90[0x90 - 0x7f];
};

template <typename ENUM, typename STORAGE>
struct hkFlags
{
    STORAGE m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

enum hknpWorld_RebuildCachesMode
{
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x538 - 0x10 - sizeof(hknpBodyManager)];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodySpuFlagsChangedSignal;
    unsigned char m_mid2[0x690 - 0x538 - sizeof(hkSignal2<hknpWorld*, hknpBodyId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void enableBodySpuFlags(hknpBodyId bodyId,
                            hkFlags<hknpBody::SpuFlagsEnum, unsigned char> enabledFlags,
                            RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x1414b5e20
void hknpWorld::enableBodySpuFlags(hknpBodyId bodyId,
                                   hkFlags<hknpBody::SpuFlagsEnum, unsigned char> enabledFlags,
                                   RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);

    hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
    unsigned char oldFlags = body.m_spuFlags;
    unsigned char enabled = enabledFlags.m_value;
    if ((oldFlags & enabled) != enabled)
    {
        body.m_spuFlags = oldFlags | enabled;
        if (cacheBehavior == REBUILD_CACHES)
        {
            rebuildBodyCollisionCaches(bodyId);
        }
        m_bodySpuFlagsChangedSignal.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_enableBodySpuFlags

// @f4 0x1414b5ec0
namespace ns_hknpWorld_disableBodySpuFlags {
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, int INVALID, class D>
struct hkHandle
{
    T m_value;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

struct hknpBody
{
    enum SpuFlagsEnum { SPU_DUMMY = 0 };
    char pad00[0x7e];
    unsigned char m_spuFlags;       // 0x7e
    char pad7f[0x90 - 0x7f];
};

template <class E, class S>
struct hkFlags
{
    S m_storage;
    bool anyIsSet(hkFlags o) const { return (m_storage & o.m_storage) != 0; }
};

class hknpWorld;

template <class A, class B>
class hkSignal2
{
public:
    void fire(A a, B b);
};

class hknpBodyManager
{
public:
    char pad00[0x10];
    hknpBody* m_bodies;             // 0x10
    char pad18[0xd8 - 0x18];
};

class hknpWorld
{
public:
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES, DONT_REBUILD_COLLISION_CACHES };
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void disableBodySpuFlags(hknpBodyId bodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char> disabledFlags, RebuildCachesMode cacheBehavior);

    char pad00[0x10];
    hknpBodyManager m_bodyManager;  // 0x10
    char padE8[0x4b0 - 0xe8];
    char padSig[0x538 - 0x4b0];
    hkSignal2<hknpWorld*, hknpBodyId> m_sig;    // 0x538
    char pad539[0x690 - 0x539];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414b5ec0
void hknpWorld::disableBodySpuFlags(hknpBodyId bodyId, hkFlags<hknpBody::SpuFlagsEnum, unsigned char> disabledFlags, RebuildCachesMode cacheBehavior)
{
    WriteAccessGuard guard(m_threadSafetyCheck);
    hknpBody& body = m_bodyManager.m_bodies[(int)bodyId.m_value];
    if (body.m_spuFlags & disabledFlags.m_storage)
    {
        body.m_spuFlags = body.m_spuFlags & ~disabledFlags.m_storage;
        if (cacheBehavior == REBUILD_COLLISION_CACHES)
        {
            rebuildBodyCollisionCaches(bodyId);
        }
        m_sig.fire(this, bodyId);
    }
}
}   // namespace ns_hknpWorld_disableBodySpuFlags
