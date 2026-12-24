// Functions of bshavok/bhkCharacterRigidBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "NiObject.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141e1e1a0
namespace ns_hknpBSCharacterRigidBody_addWorldSubscriptions {
uint64_t hkSignal2_subscribe_bhkCharacterRigidBody_2(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hkSignal1_subscribe_bhkCharacterRigidBody(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(uint64_t, uint32_t, uint32_t);
uint64_t hkSignal2_subscribe_bhkCharacterRigidBody(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char string_1873[];
extern unsigned char hknpCharacterRigidBody_onPreCollideSignal[];
extern unsigned char hknpCharacterRigidBody_onPostSolveSignal[];
extern unsigned char string_2306[];
extern unsigned char hknpCharacterRigidBody_vcall_32[];

void hknpBSCharacterRigidBody_addWorldSubscriptions(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xa8);
    if (value2 != 0) {
        return;
    }
    hkSignal2_subscribe_bhkCharacterRigidBody_2((value1 + 0x578), arg1, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_onPreCollideSignal), reinterpret_cast<uintptr_t>(string_1873));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    hkSignal1_subscribe_bhkCharacterRigidBody((value4 + 0x590), arg1, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_onPostSolveSignal), reinterpret_cast<uintptr_t>(string_1873));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult3 = hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(value7, 2, value6);
    hkSignal2_subscribe_bhkCharacterRigidBody(callResult3, arg1, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_vcall_32), reinterpret_cast<uintptr_t>(string_2306));
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = 1;
    return;
}
}   // namespace ns_hknpBSCharacterRigidBody_addWorldSubscriptions

// @f4 0x141e1e240
namespace ns_hknpBSCharacterRigidBody_removeWorldSubscriptions {
uint64_t hkSignal_unsubscribeAll(uint64_t, uint64_t);
uint64_t hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(uint64_t, uint32_t, uint32_t);

void hknpBSCharacterRigidBody_removeWorldSubscriptions(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0xa8);
    if (value2 == 0) {
        return;
    }
    hkSignal_unsubscribeAll((value1 + 0x578), arg1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    hkSignal_unsubscribeAll((value4 + 0x590), arg1);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t callResult3 = hknpWorld_getEventSignal_hknpEventType_Enum_hknpBodyId(value7, 2, value6);
    hkSignal_unsubscribeAll(callResult3, arg1);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa8) = 0;
    return;
}
}   // namespace ns_hknpBSCharacterRigidBody_removeWorldSubscriptions

// @f4 0x141e1e560
namespace ns_hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish {
class BSTAlignedHeapArrayAllocatorBase {
public:
    void *pBuffer;
    unsigned iAllocSize;
};
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};
template<class T, class Allocator> class BSTArray : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    const T *begin() const { return empty() ? 0 : static_cast<const T *>(pBuffer); }
    const T *end() const { return empty() ? 0 : static_cast<const T *>(pBuffer) + size; }
};
class hkContactPoint {
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};
class hknpCharacterRigidBody {
public:
    void setLinearVelocity(const hkVector4f &, const hkSimdFloat32 &, hkBool);
};
class bhkCharacterController {
public:
    void HandleBumpedCharacter(bhkCharacterController &, const hkContactPoint &);
};
class bhkCharacterCollisionHandler {
public:
    virtual ~bhkCharacterCollisionHandler();
    virtual void HandleCharacterCollision(bhkCharacterController &, bhkCharacterController &) = 0;
};
extern bhkCharacterCollisionHandler *BSTSingletonExplicit_pInstanceS_27;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_3_m128_f32_0;

struct hknpManifold {
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const void *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    void *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;

    void init(const hkVector4f &normal, const hkVector4f &position, float distance) {
        hkVector4f *block = reinterpret_cast<hkVector4f *>(this);
        for (int i = sizeof(*this) / sizeof(*block) - 1; i >= 0; --i)
            *block++ = g_vectorfConstants_2_m128_f32_0;
        m_isNewSurface = m_isNewManifold = 1;
        m_shapeKeyA = m_shapeKeyB = ~0u;
        m_invInertiaAndMassFactorA = g_vectorfConstants_3_m128_f32_0;
        m_invInertiaAndMassFactorB = g_vectorfConstants_3_m128_f32_0;
        m_numPoints = 1;
        m_distances[0] = distance;
        m_distances[1] = distance;
        m_distances[2] = distance;
        m_distances[3] = distance;
        m_minimumDistance = distance;
        m_positions[0] = position;
        m_positions[1] = position;
        m_positions[2] = position;
        m_positions[3] = position;
        m_normal = normal;
    }
};
struct hknpBodyId { unsigned value; };
class hknpMaterial;
template <int N> struct hknpMxContactJacobianBase;
class hknpSolverData : public hkBaseObject {
public:
    struct SimpleMaterial {
        float m_friction, m_maxImpulse, m_fractionOfClippedImpulseToApply;
    };
    virtual void clear() = 0;
    virtual void addImmediateContactConstraint(hknpBodyId, hknpBodyId, const hknpManifold &,
        const hknpMaterial *, const hknpMaterial *, const SimpleMaterial &, hknpMxContactJacobianBase<1> **, int *) = 0;
};

class bhkCharRigidBodyManager {
public:
    typedef BSTAlignedHeapArrayAllocator<16>::Allocator Storage;
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody *pCharRb;
        hkVector4f LinearVel;
        float TimeStep;
    };
    struct AddConstraintImmediateCmd {
        hkContactPoint ContactPoint;
        hknpSolverData *pSolverData;
        hknpBodyId BodyId, OtherBodyId;
        float MaterialFriction;
    };
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;
        bhkCharacterController *pMyController, *pOtherController;
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, Storage> SetCharRBLinVelCmdA;
        BSTArray<AddConstraintImmediateCmd, Storage> AddConstraintImmCmdA;
        BSTArray<HandleBumpedCharacterCmd, Storage> HandleBumpedCharacterCmdA;
    };
};
class hknpBSCharacterRigidBody {
    typedef BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,
        bhkCharRigidBodyManager::Storage> CommandArray;
public:
    static void BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA);
};

// src: PC_PDB_2019 0x141e1e560
void hknpBSCharacterRigidBody::BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA) {
    for (const auto &commands : *apDeferredCommandsA) {
        for (const auto &cmd : commands.SetCharRBLinVelCmdA)
            cmd.pCharRb->setLinearVelocity(cmd.LinearVel, hkSimdFloat32::fromFloat(cmd.TimeStep), false);
        for (const auto &cmd : commands.AddConstraintImmCmdA) {
            hknpSolverData::SimpleMaterial material = { cmd.MaterialFriction, 3.40282e38f, 1.0f };
            hknpManifold manifold;
            manifold.init(cmd.ContactPoint.m_separatingNormal, cmd.ContactPoint.m_position,
                cmd.ContactPoint.m_separatingNormal.getComponent<3>().getReal());
            cmd.pSolverData->addImmediateContactConstraint(cmd.BodyId, cmd.OtherBodyId, manifold,
                0, 0, material, 0, 0);
        }
        for (const auto &cmd : commands.HandleBumpedCharacterCmdA) {
            cmd.pMyController->HandleBumpedCharacter(*cmd.pOtherController, cmd.ContactPoint);
            if (BSTSingletonExplicit_pInstanceS_27)
                BSTSingletonExplicit_pInstanceS_27->HandleCharacterCollision(*cmd.pMyController, *cmd.pOtherController);
        }
    }
}
}   // namespace ns_hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish

// @f4 0x141e1eae0
namespace ns_bhkCharacterRigidBody_AddContactConstraintImmediateMT {
extern const float real_3f800000;               // 1.0f, the "unclipped impulse" fraction
extern const unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];     // the allocator functor's vftable
extern const float real_7f7fffee;               // the largest usable impulse

// src: PDB 1.10.155
struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155
struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;              // w holds the distance
};

// src: PDB 1.10.155
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155
struct hknpPaddedManifold : hkcdManifold4
{
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const void* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    void* m_collisionCache;
    void* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : hknpPaddedManifold
{
};

// src: PDB 1.10.155
struct hknpCharacterRigidBody
{
    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        unsigned char m_contactType;
        unsigned char m_debugWasOtherBodyRemoved;
    };
};

// src: PDB 1.10.155
class hknpSolverData
{
public:
    struct SimpleMaterial
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual void dtr_hkBaseObject();
    virtual void firstVirtualTableFunction();
    virtual void clear();
    virtual void addImmediateContactConstraint(hknpBodyId aBodyId, hknpBodyId aOtherBodyId,
        const hknpManifold* apManifold, const void* apMaterialA, const void* apMaterialB,
        const SimpleMaterial* apSimpleMaterial, void** appJacobian, int* apiNumJacobians);
};

namespace bhkCharRigidBodyManager
{
    // One deferred character contact: the contact point, the solver to hand it to, both bodies and
    // the friction the character sees.  src: PDB 1.10.155
    struct __declspec(align(16)) AddConstraintImmediateCmd
    {
        hkContactPoint ContactPoint;
        hknpSolverData* pSolverData;
        hknpBodyId BodyId;
        hknpBodyId OtherBodyId;
        float MaterialFriction;
    };

    // The command queue of one thread; the allocator is the array's own heap block.
    // src: PDB 1.10.155
    struct AddConstraintImmediateCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct SetCharRBLinVelCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct ThreadLocalCharRBDeferredCmds
    {
        SetCharRBLinVelCmdArray SetCharRBLinVelCmdA;
        AddConstraintImmediateCmdArray AddConstraintImmCmdA;
    };
}

// Only the member this function reads is named; the rest of the character body is opaque here.
// src: PDB 1.10.155
struct hknpBSCharacterRigidBody
{
    unsigned char m_characterRigidBody[0xB0];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

class bhkCharacterRigidBody : public NiObject
{
public:
    void AddContactConstraintImmediateMT(const hknpCharacterRigidBody::ContactPointInfo& arContactPoint,
        hknpSolverData* apSolverData, hknpBodyId aBodyId);

    hkRefPtr<hkReferencedObject> spCharRigidObject;
};

// The allocator functor BSTArrayBase::AddUninitialized grows a block through: its vftable and the
// array's own heap allocator.
struct AddConstraintImmediateCmdFunctor
{
    const unsigned char* vftable;
    bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* allocator;

    AddConstraintImmediateCmdFunctor(bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* apAllocator)
        : vftable(BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable), allocator(apAllocator) {}
};

// Deferred path: the character runs inside the physics step, so the command goes into this thread's
// queue and the main thread adds it later.  Otherwise the constraint is added right away.
// src: PC_PDB_2019 0x141e1eae0
void bhkCharacterRigidBody::AddContactConstraintImmediateMT(
    const hknpCharacterRigidBody::ContactPointInfo& arContactPoint, hknpSolverData* apSolverData,
    hknpBodyId aBodyId)
{
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands =
        reinterpret_cast<hknpBSCharacterRigidBody*>(spCharRigidObject.val())->pDeferredCommands;

    if (pDeferredCommands != nullptr)
    {
        bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* pCommands =
            &pDeferredCommands->AddConstraintImmCmdA;

        AddConstraintImmediateCmdFunctor functor(pCommands);

        bhkCharRigidBodyManager::AddConstraintImmediateCmd cmd;
        cmd.ContactPoint = arContactPoint.m_contactPoint;
        cmd.pSolverData = apSolverData;
        cmd.BodyId = aBodyId;
        cmd.OtherBodyId.m_value = arContactPoint.m_otherBodyId.m_value;   // Q14: read out of the contact point up front
        cmd.MaterialFriction = 0.0f;

        uint32_t index = pCommands->AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pCommands->iAllocSize,
            sizeof(bhkCharRigidBodyManager::AddConstraintImmediateCmd));

        if (index != 0xFFFFFFFF)
        {
            bhkCharRigidBodyManager::AddConstraintImmediateCmd* pCmd =
                reinterpret_cast<bhkCharRigidBodyManager::AddConstraintImmediateCmd*>(pCommands->pBuffer) + index;

            if (pCmd != nullptr)
                *pCmd = cmd;
        }
    }
    else
    {
        hknpSolverData::SimpleMaterial material;
        hknpManifold manifold;

        const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(
            arContactPoint.m_contactPoint.m_separatingNormal.m_quad.m128_f32[3]);

        hkVector4f distances;
        distances.setAll(distance);

        hkString::memClear16(&manifold, sizeof(manifold) / sizeof(hkQuadFloat32));

        manifold.m_invInertiaAndMassFactorB = g_vectorfConstants[HK_QUADREAL_1];
        manifold.m_minimumDistance = distance;

        distances.store<4, HK_IO_SIMD_ALIGNED>(manifold.m_distances);
        manifold.m_positions[0] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[1] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[2] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[3] = arContactPoint.m_contactPoint.m_position;
        manifold.m_normal = arContactPoint.m_contactPoint.m_separatingNormal;

        manifold.m_invInertiaAndMassFactorA.setZero();
        manifold.m_isNewSurface = 1;
        manifold.m_isNewManifold = 1;

        material.m_maxImpulse = real_7f7fffee;
        material.m_fractionOfClippedImpulseToApply = real_3f800000;

        manifold.m_shapeKeyA = 0xFFFFFFFF;
        manifold.m_shapeKeyB = 0xFFFFFFFF;
        manifold.m_numPoints = 1;
        material.m_friction = 0.0f;

        apSolverData->addImmediateContactConstraint(aBodyId, arContactPoint.m_otherBodyId, &manifold,
            nullptr, nullptr, &material, nullptr, nullptr);
    }
}
}   // namespace ns_bhkCharacterRigidBody_AddContactConstraintImmediateMT

// @f4 0x141e1eca0
namespace ns_CloneCritLock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" unsigned long CloneCrit;
extern "C" volatile long CloneCrit_uiLockCount;

extern "C" void CloneCritLock()
{
    unsigned long tid = GetCurrentThreadId();
    if (CloneCrit == tid) {
        _InterlockedIncrement(&CloneCrit_uiLockCount);
        return;
    }
    unsigned int spin = 0;
    long one = 1;
    while (_InterlockedCompareExchange(&CloneCrit_uiLockCount, one, 0) != 0) {
        unsigned long ms;
        if (spin < 0x2710U) {
            ++spin;
            ms = 0;
        } else {
            ms = 1;
        }
        Sleep(ms);
    }
    CloneCrit = tid;
    _mm_mfence();
}
}   // namespace ns_CloneCritLock

// @f4 0x141e1efa0
namespace ns_BSTArray_ConstructItems_u_int_u_int_bhkCharRigidBodyManager_SetCharRBLinVelCmd {
class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpCharacterRigidBody;

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* pBuffer;              // 0x00
        uint32_t uiBufferSize;      // 0x08
    };
};

class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd
    {
        hknpCharacterRigidBody* pCharRb;    // 0x00
        hkVector4f LinearVel;               // 0x10
        float TimeStep;                     // 0x20
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);
};

// src: PC_PDB_2019 0x141e1efa0
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = (T*)this->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const bhkCharRigidBodyManager::SetCharRBLinVelCmd&>(uint32_t, uint32_t, const bhkCharRigidBodyManager::SetCharRBLinVelCmd&);
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_bhkCharRigidBodyManager_SetCharRBLinVelCmd
