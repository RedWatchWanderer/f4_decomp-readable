// Functions of Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141735f50
namespace ns_hkbnpRagdollInterface_ctor_hkbnpPhysicsInterface_hknpRagdollData {
// Private types: not yet in the shared headers.
class hknpRagdollData;

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode {
        DO_NOT_ADD_BODY,
        ADD_BODY_NOW,
        ADD_BODY_IN_NEXT_STEP
    };

    enum AdditionFlagsEnum {
        DEFAULT_ADDITION_FLAGS = 0
    };

    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;
};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    enum Flags {
        FLAG_NONE = 0
    };

protected:
    hkUint8 m_storage[0x40];
};

class hknpRagdoll : public hknpPhysicsSystem {
public:
    hknpRagdoll(const hknpRagdollData* ragdollData, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode additionMode, hknpWorld::AdditionFlags additionFlags,
                hknpPhysicsSystem::Flags flags);

protected:
    hkUint8 m_ragdollStorage[8];
};

class hkbPhysicsInterface : public hkReferencedObject {
protected:
    void* m_userData;
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    hkRefPtr<hknpWorld> m_world;
};

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual ~hkbRagdollInterface();
};

class hkbnpBitField {
public:
    hkbnpBitField() : m_numBits(0) {}

    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdollData* ragdollData);

protected:
    void cacheRigidBodyHandles();

    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;
    hkbnpBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

// src: PC_PDB_2019 0x141735f50
hkbnpRagdollInterface::hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdollData* ragdollData)
    : m_physicsInterface(physicsInterface), m_addedToWorld(false)
{
    m_ragdoll.setAndDontIncrementRefCount(new hknpRagdoll(ragdollData, m_physicsInterface->m_world,
                                                          hkTransformf::getIdentity(), hknpWorld::DO_NOT_ADD_BODY,
                                                          hknpWorld::DEFAULT_ADDITION_FLAGS,
                                                          (hknpPhysicsSystem::Flags)5));
    cacheRigidBodyHandles();
}
}   // namespace ns_hkbnpRagdollInterface_ctor_hkbnpPhysicsInterface_hknpRagdollData
