// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14063bfc0
namespace ns_TESHavokUtilities_SetTelekinesisObject {
struct hknpBodyId
{
    int m_serialAndIndex;
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
};

namespace bhkTelekinesisListener
{
    void SubscribeForContacts(bhkNPCollisionObject* apBody);
}

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063bfc0
    void SetTelekinesisObject(bhkNPCollisionObject* apBody, float afValue)
    {
        if (apBody && !apBody->HasProperty<float>(0xcb2f))
        {
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<float>(bodyId, 0xcb2f, afValue);
            bhkTelekinesisListener::SubscribeForContacts(apBody);
        }
    }
}
}   // namespace ns_TESHavokUtilities_SetTelekinesisObject

// @f4 0x14063c150
namespace ns_TESHavokUtilities_PushTemporaryMass {
struct hknpBodyId
{
    int m_serialAndIndex;
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
    float GetMass() const;
    bool SetMass(float afMass);
};

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063c150
    void PushTemporaryMass(bhkNPCollisionObject* apBody, float afTemporaryMass)
    {
        if (apBody && !apBody->HasProperty<float>(0xcb30))
        {
            float fOldMass = apBody->GetMass();
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<float>(bodyId, 0xcb30, fOldMass);
            apBody->SetMass(afTemporaryMass);
        }
    }
}
}   // namespace ns_TESHavokUtilities_PushTemporaryMass

// @f4 0x14063c280
namespace ns_TESHavokUtilities_SetNonSelfDamagingThrownObject {
struct hknpBodyId
{
    int m_serialAndIndex;
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
};

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063c280
    void SetNonSelfDamagingThrownObject(bhkNPCollisionObject* apBody, unsigned int aiSourceFormID)
    {
        if (apBody && !apBody->HasProperty<unsigned int>(0xcb31))
        {
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<unsigned int>(bodyId, 0xcb31, aiSourceFormID);
        }
    }
}
}   // namespace ns_TESHavokUtilities_SetNonSelfDamagingThrownObject

// @f4 0x14063c3e0
namespace ns_TESHavokUtilities_SetPlayerGrabThrownObject {
struct hknpBodyId
{
    int m_serialAndIndex;
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
};

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063c3e0
    void SetPlayerGrabThrownObject(bhkNPCollisionObject* apBody)
    {
        if (apBody && !apBody->HasProperty<bool>(0xcb32))
        {
            bool bThrown = true;
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<bool>(bodyId, 0xcb32, bThrown);
        }
    }
}
}   // namespace ns_TESHavokUtilities_SetPlayerGrabThrownObject
