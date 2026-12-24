// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d6c650
namespace ns_hclBSWorld_RemoveClothInstances {
struct PhysicsObject;

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
void hclWorld_removeClothInstance(void* registry, PhysicsObject* object);

struct ObjectList
{
    PhysicsObject** objects;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    PhysicsObject* const* Begin() const
    {
        return count == 0 ? 0 : objects;
    }

    PhysicsObject* const* End() const
    {
        return count == 0 ? 0 : objects + count;
    }
};

struct RegisteredObjects
{
    PhysicsObject** objects;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct ObjectRegistry
{
    const void* vtable;
    uint32_t referenceCount;
    uint32_t unk0C;
    RegisteredObjects registered;
    unsigned char pad20[0x80];
    BSSpinLock lock;
};

struct LockContext
{
    BSSpinLock* lock;
};

struct CursorContext
{
    PhysicsObject* const* current;
};

void hclBSWorld_RemoveClothInstances(ObjectRegistry* registry, const ObjectList& objects)
{
    LockContext lockContext;
    CursorContext cursor;

    lockContext.lock = &registry->lock;
    BSReadWriteLock_LockForWrite(lockContext.lock);

    cursor.current = objects.Begin();
    PhysicsObject* const* end = objects.End();
    for (; cursor.current != end; ++cursor.current)
    {
        PhysicsObject* object = *cursor.current;
        int32_t index = -1;
        for (int32_t scan = 0; scan < registry->registered.count; ++scan)
        {
            if (registry->registered.objects[scan] == object)
            {
                index = scan;
                break;
            }
        }
        if (index != -1)
        {
            hclWorld_removeClothInstance(registry, object);
        }
    }

    if (lockContext.lock)
    {
        BSReadWriteLock_UnlockWrite(lockContext.lock);
    }
}
}   // namespace ns_hclBSWorld_RemoveClothInstances

// @f4 0x141d6c710
namespace ns_hclBSWorld_GetReadLock {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

extern "C" void hclBSWorld_GetReadLock(void* self, void** other)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 0xA0;
    if (p != *other) {
        BSReadWriteLock_LockForRead(p);
        void* old = *other;
        if (old != nullptr) {
            BSReadWriteLock_UnlockRead(old);
        }
        *other = p;
    }
}
}   // namespace ns_hclBSWorld_GetReadLock

// @f4 0x141d6c760
namespace ns_hknpBSWorld_DeferPhysicsCommands {
// Two per-thread flags that are switched together.
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Sets both of the calling thread's flags to the given value.
void hknpBSWorld_DeferPhysicsCommands(bool value)
{
    hknpBSWorld_ShouldDeferCmds = value;
    bhkAutoWorldMark_UseEmptyMarks = value;
}
}   // namespace ns_hknpBSWorld_DeferPhysicsCommands

// @f4 0x141d6c790
namespace ns_hknpBSWorld_RegisterDeferredCommandThread {
// The per-thread busy flag.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS_2;
// The per-thread registry index.  src: reasoned name
extern "C" __declspec(thread) int32_t DeferredPhysicsWorld_ThreadIdx;

// The global registry count.  src: reasoned name
extern "C" int32_t DeferredPhysicsWorld_CommandA_iSize;
// The registry's spin lock.  src: reasoned name
extern "C" BSSpinLock DeferredPhysicsWorld_ThreadRegisterationLock;
// The registry object.  src: reasoned name
extern "C" char DeferredPhysicsWorld_CommandA;

// Recursive spin lock acquire.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
// Resizes the registry.  src: reasoned name
extern "C" void BSTArray_SetSize_bhkWorld(void* container, uint32_t count);

// The saved thread flag.  src: reasoned name
struct TlsState
{
    uint32_t m_saved;   // +0x00
};

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Registers the current thread's index in the global registry.  src: reasoned name
void hknpBSWorld_RegisterDeferredCommandThread()
{
    TlsState state;
    state.m_saved = etMemContextS_2;
    etMemContextS_2 = 0x33;

    BSSpinLock* lock = &DeferredPhysicsWorld_ThreadRegisterationLock;
    BSSpinLock_Lock(lock, 0);

    int32_t index = DeferredPhysicsWorld_CommandA_iSize;
    DeferredPhysicsWorld_ThreadIdx = index;
    BSTArray_SetSize_bhkWorld(&DeferredPhysicsWorld_CommandA, index + 1);

    if (lock != NULL)
        Unlock(lock);

    etMemContextS_2 = state.m_saved;
}
}   // namespace ns_hknpBSWorld_RegisterDeferredCommandThread

// @f4 0x141d6ced0
namespace ns_hknpBSWorld_setBodyTransform {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;

struct hknpBodyId
{
    int m_value;
};

class hknpActivationBehavior
{
public:
    enum Enum
    {
        ACTIVATE = 0,
        DEACTIVATE = 1
    };
};

struct hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class __declspec(align(16)) hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};

class hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 0x141d6ced0
void hknpBSWorld::setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
    {
        hknpWorld::setBodyTransform(bodyId, transform, activationBehavior);
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0006;
    command.m_size = 0x50;
    command.m_bodyId = bodyId;
    command.m_activationBehavior = activationBehavior;
    command.m_transform = transform;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace ns_hknpBSWorld_setBodyTransform

// @f4 0x141d6cf60
namespace ns_hknpBSWorld_setBodyPosition {
// src: PC_PDB_2019 0x141d6cf60
// hknpBSWorld::setBodyPosition (BSHavok/bhkWorld.cpp): while the thread defers physics changes the move is queued
// as a set-body-position command, otherwise it goes straight to the world.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hknpActivationBehavior)
struct hknpActivationBehavior
{
    enum Enum
    {
        KEEP_DEACTIVATED,
        ACTIVATE,
        ACTIVATE_NEIGHBORS
    };
};

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: Havok (hkCommand header: padded size, filter bits, primary and secondary type)
class hkCommand
{
public:
    hkCommand(uint8_t primaryType, uint16_t secondaryType, uint16_t sizeInBytes)
    {
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
        m_sizePaddedTo16 = sizeInBytes;
    }

    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

// src: Havok (hknpApiCommand: primary type 1)
class hknpApiCommand : public hkCommand
{
public:
    hknpApiCommand(uint16_t secondaryType, uint16_t sizeInBytes) : hkCommand(1, secondaryType, sizeInBytes) {}
};

// src: PC_PDB_2019 (hknpSetBodyPositionCommand)
struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    hknpSetBodyPositionCommand(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior)
        : hknpApiCommand(7, sizeof(hknpSetBodyPositionCommand))
    {
        m_bodyId = bodyId;
        m_activation = activationBehavior;
        m_position.m_quad = position.m_quad;
    }

    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activation;
    hkVector4f m_position;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

// the thread queues physics changes instead of applying them
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;

void hknpBSWorld::setBodyPosition(hknpBodyId bodyId, const hkVector4f& position,
                                  hknpActivationBehavior::Enum activationBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
        hknpWorld::setBodyPosition(bodyId, position, activationBehavior);
    else
        DeferredPhysicsWorld::AddCommand(hknpSetBodyPositionCommand(bodyId, position, activationBehavior), this);
}
}   // namespace ns_hknpBSWorld_setBodyPosition

// @f4 0x141d6cfd0
namespace ns_hknpBSWorld_setBodyVelocity {
struct hknpBodyId
{
    unsigned int m_value;
};

class hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);
};

class hknpBSWorld;

class hknpApiCommand
{
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
    hknpBodyId m_bodyId;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

extern "C" __declspec(thread) unsigned char hknpBSWorld_ShouldDeferCmds;
extern "C" hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" hkSimdFloat32 g_vectorfConstants_35_m128_f32_0;

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141d6cfd0
void hknpBSWorld::setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity)
{
    if (hknpBSWorld_ShouldDeferCmds == 0)
    {
        hknpWorld::setBodyVelocity(bodyId, linearVelocity, angularVelocity);
    }
    else
    {
        hknpApiCommand command;
        command.m_sizePaddedTo16 = 48;
        command.m_filterBits = 0;
        command.m_primaryType = 1;
        command.m_secondaryType = 9;
        command.m_bodyId = bodyId;
        command.m_linearVelocity = linearVelocity.m_quad;
        command.m_angularVelocity = angularVelocity.m_quad;
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!linearVelocity.allEqual<3>(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_35_m128_f32_0) ||
        !angularVelocity.allEqual<3>(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_35_m128_f32_0))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace ns_hknpBSWorld_setBodyVelocity
