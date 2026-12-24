// Functions of Havok/behavior/physicsbridge/hkbnpPhysicsInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d78d0
namespace ns_hkbnpPhysicsInterface_removeConstraintImpl {
struct Element
{
    uint32_t index;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Manager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    Element* elements;
    uint32_t count;
};

struct Request
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t index;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Manager* manager;
};

void hknpWorld_destroyConstraints(Manager* manager, uint32_t* index, int flag);

void hkbnpPhysicsInterface_removeConstraintImpl(Source* source, const Request* request)
{
    Manager* manager = source->manager;
    if (manager == 0)
        return;

    uint32_t index = request->index;
    if (index == 0x7fffffff)
        return;

    if (index >= manager->count)
        return;

    if (manager->elements[index].index == 0x7fffffff)
        return;

    hknpWorld_destroyConstraints(manager, &index, 1);
}
}   // namespace ns_hkbnpPhysicsInterface_removeConstraintImpl

// @f4 0x1418d7930
namespace ns_hkbnpPhysicsInterface_lock {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbnpPhysicsInterface
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x28];
    CRITICAL_SECTION* m_criticalSection;
};

void hkbnpPhysicsInterface_lock(hkbnpPhysicsInterface* const object)
{
    if (object->unknown008 != 0)
        EnterCriticalSection(object->m_criticalSection);
}
}   // namespace ns_hkbnpPhysicsInterface_lock

// @f4 0x1418d7950
namespace ns_hkbnpPhysicsInterface_unlock {
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void hkbnpPhysicsInterface_unlock(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 8) == 0) {
    return;
  }
                     LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x38)));
  return;
}
}   // namespace ns_hkbnpPhysicsInterface_unlock

// @f4 0x1418d7970
namespace ns_hkbnpPhysicsInterface_addEntity {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    enum AdditionMode {
        START_DEACTIVATED = 0,
        ADD_ACTIVE = 1,
    };
    enum AdditionFlagsEnum {
        ADDITION_FLAGS_NONE = 0,
    };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* bodyIds, int numIds, AdditionMode additionMode, AdditionFlags additionFlags);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void addEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7970
void hkbnpPhysicsInterface::addEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && world->isBodyAdded(bodyId))
            m_world->addBodies(&bodyId, 1, hknpWorld::ADD_ACTIVE, hknpWorld::AdditionFlags(hknpWorld::ADDITION_FLAGS_NONE));
    }
}
}   // namespace ns_hkbnpPhysicsInterface_addEntity

// @f4 0x1418d7a30
namespace ns_hkbnpPhysicsInterface_removeEntity {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void removeBodies(const hknpBodyId* bodyIds, int numIds, hknpActivationMode::Enum activationMode);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void removeEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7a30
void hkbnpPhysicsInterface::removeEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && world->isBodyAdded(bodyId))
            m_world->removeBodies(&bodyId, 1, hknpActivationMode::ACTIVATE);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_removeEntity

// @f4 0x1418d7af0
namespace ns_hkbnpPhysicsInterface_destroyEntity {
namespace hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void destroyBodies(const hknpBodyId* bodyIds, int numIds, hknpActivationMode::Enum activationMode);

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void destroyEntity(hkReferencedObject* handle);

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7af0
void hkbnpPhysicsInterface::destroyEntity(hkReferencedObject* handle)
{
    hknpWorld* world = m_world;
    if (world && handle) {
        hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && world->isBodyAdded(bodyId))
            m_world->destroyBodies(&bodyId, 1, hknpActivationMode::ACTIVATE);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_destroyEntity

// @f4 0x1418d7f10
namespace ns_hkbnpPhysicsInterface_cleanUpHandles {
class hknpBodyId;
class hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant>
    hknpConstraintId;
template <class T> class hkbnpRefCountedId : public hkReferencedObject {};

class hkbnpPhysicsInterface {
  char physicsState[0x50];
  typedef hkbnpRefCountedId<hknpBodyId> RbHandle;
  typedef hkbnpRefCountedId<hknpConstraintId> ConstraintHandle;
  hkArray<RbHandle *> m_newRbHandles;
  hkArray<ConstraintHandle *> m_newConstraintHandles;
  hkArray<RbHandle *> m_referencedRbHandles;
  hkArray<ConstraintHandle *> m_referencedConstraintHandles;

protected:
  void cleanUpHandles();
};

namespace {
template <class T>
__forceinline void cleanUpHandlesInternal(hkArray<T *> &referencedHandles,
                                          hkArray<T *> &newHandles) {
  for (int i = 0; i < newHandles.getSize(); ++i) {
    if (newHandles[i]->getReferenceCount() > 1) {
      newHandles[i]->addReference();
      referencedHandles.pushBack(newHandles[i]);
    }
  }
  hkReferencedObject::removeReferences(newHandles.begin(),
                                       newHandles.getSize());
  newHandles.clear();
  for (int i = referencedHandles.getSize() - 1; i >= 0; --i) {
    if (referencedHandles[i]->getReferenceCount() <= 1) {
      referencedHandles[i]->removeReference();
      referencedHandles.removeAt(i);
    }
  }
}
} // namespace

// src: PC_PDB_2019 0x1418d7f10
void hkbnpPhysicsInterface::cleanUpHandles() {
  hkReferencedObject::lockAll();
  cleanUpHandlesInternal(m_referencedRbHandles, m_newRbHandles);
  cleanUpHandlesInternal(m_referencedConstraintHandles, m_newConstraintHandles);
  hkReferencedObject::unlockAll();
}
}   // namespace ns_hkbnpPhysicsInterface_cleanUpHandles
