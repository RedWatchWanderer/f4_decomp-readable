// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141d72080
namespace ns_bhkWorld_SetPickCountOverride {
// mov byte ptr [rip -> bhkWorld_bPickCountOverride], cl. // src: reasoned name

extern "C" { extern unsigned char bhkWorld_bPickCountOverride; }

void bhkWorld_SetPickCountOverride(char v)
{
    bhkWorld_bPickCountOverride = v;
}
}   // namespace ns_bhkWorld_SetPickCountOverride

// @f4 0x141d722a0
namespace ns_bhkWorld_RegisterCharacterForNextUpdate {
// src: PC_PDB_2019 0x141d722a0
extern __declspec(thread) uint32_t etMemContextS_2; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool RegisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::RegisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.RegisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.RegisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace ns_bhkWorld_RegisterCharacterForNextUpdate

// @f4 0x141d72370
namespace ns_bhkWorld_UnregisterCharacterForNextUpdate {
// src: PC_PDB_2019 0x141d72370
extern __declspec(thread) uint32_t etMemContextS_2; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool UnregisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool UnregisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::UnregisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.UnregisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.UnregisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace ns_bhkWorld_UnregisterCharacterForNextUpdate

// @f4 0x141d72440
namespace ns_bhkWorld_IsCharacterRegisteredForNextUpdate {
// src: PC_PDB_2019 0x141d72440
extern __declspec(thread) uint32_t etMemContextS_2; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool IsCharProxyControllerRegistered(bhkCharProxyController* apController) const throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.IsCharRigidBodyControllerRegistered(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.IsCharProxyControllerRegistered(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace ns_bhkWorld_IsCharacterRegisteredForNextUpdate

// @f4 0x141d725e0
namespace ns_bhkWorld_RemovePhysicsSystem {
// bhkWorld_RemovePhysicsSystem - bhkWorld::RemovePhysicsSystem (context only)

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

struct hknpPhysicsSystem {
    void removeFromWorld();
};

struct hknpWorld {
    unsigned char reserved[0x6d8];
    BSReadWriteLock m_lock;
};

struct bhkWorld {
    unsigned char reserved[0x60];
    hknpWorld* m_world;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

void bhkWorld_RemovePhysicsSystem(bhkWorld* self, hknpPhysicsSystem* system) {
    hknpWorld* world = self->m_world;
    int mode = 1;
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (world) {
            world->m_lock.LockForWrite();
        }
    } else {
        world = 0;
        mode = 2;
    }
    hknpPhysicsSystem* sys = system;
    sys->removeFromWorld();
    if (world) {
        if (!mode) {
            world->m_lock.UnlockRead();
            return;
        }
        world->m_lock.UnlockWrite();
    }
}
}   // namespace ns_bhkWorld_RemovePhysicsSystem

// @f4 0x141d72680
namespace ns_bhkWorld_CreatePhysicsSystemInstance {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct Allocator
{
    virtual void Release();
    virtual void* Allocate(size_t bytes);
};

struct ThreadData
{
    void* allocatorSlots[11];
    Allocator* allocator;
};

struct WorldLock
{
    uint32_t ownerThread;
    uint32_t state;
};
struct PhysicsWorld
{
    uint8_t worldState[0x6d8];
    WorldLock lock;
};

void BSReadWriteLock_LockForWrite(WorldLock*);
void BSReadWriteLock_UnlockRead(WorldLock*);
void BSReadWriteLock_UnlockWrite(WorldLock*);

struct WorldLockScope
{
    PhysicsWorld* world;
    enum Mode { kRead, kWrite, kBypass } mode;

    void Enter(PhysicsWorld* target)
    {
        world = target;
        mode = kWrite;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
                BSReadWriteLock_LockForWrite(&world->lock);
        }
        else
        {
            world = 0;
            mode = kBypass;
        }
    }

    void Leave()
    {
        if (world)
        {
            if (mode == kRead)
                BSReadWriteLock_UnlockRead(&world->lock);
            else
                BSReadWriteLock_UnlockWrite(&world->lock);
        }
    }
};

struct PhysicsSystemData;
struct PhysicsTransform;
struct PhysicsSystem
{
    const void* dispatch;
    uint32_t references;
    PhysicsSystemData* data;
    PhysicsWorld* world;
    struct IndexArray
    {
        uint32_t* entries;
        int32_t count;
        int32_t capacityAndFlags;
    };
    IndexArray bodies;
    IndexArray constraints;
};

PhysicsSystem* hknpPhysicsSystem_ctor(void* storage, PhysicsSystemData* data, PhysicsWorld* world,
    const PhysicsTransform* transform, uint32_t collisionFilter, bool activate, uint32_t options);

struct PhysicsContext
{
    uint8_t contextState[0x60];
    PhysicsWorld* world;

    PhysicsSystem* bhkWorld_CreatePhysicsSystemInstance(PhysicsSystemData* data, const PhysicsTransform* transform);
};

PhysicsSystem* PhysicsContext::bhkWorld_CreatePhysicsSystemInstance(PhysicsSystemData* data, const PhysicsTransform* transform)
{
    WorldLockScope scope;
    scope.Enter(world);
    ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* storage = thread->allocator->Allocate(sizeof(PhysicsSystem));
    PhysicsSystem* system = storage ? hknpPhysicsSystem_ctor(storage, data, world, transform, 0, false, 5) : 0;
    scope.Leave();
    return system;
}
}   // namespace ns_bhkWorld_CreatePhysicsSystemInstance

// @f4 0x141d72860
namespace ns_bhkWorld_GetRandomWindActionFromPool {
uint64_t BSRandom_UnsignedInt_u_int(uint32_t, uint64_t, uint64_t, uint64_t);

extern uint32_t bhkWorld_uiactionPoolSize;
extern uint64_t bhkWorld_WindActionPoolA;

uint64_t bhkWorld_GetRandomWindActionFromPool(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = bhkWorld_uiactionPoolSize;
    const uint64_t value2 = BSRandom_UnsignedInt_u_int(value1, arg2, arg3, arg4);
    const uint64_t value3 = bhkWorld_WindActionPoolA;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 8));
    return value4;
}
}   // namespace ns_bhkWorld_GetRandomWindActionFromPool

// @f4 0x141d729e0
namespace ns_bhkWorld_SetGlobalWindActivated {
extern "C" uint32_t bhkWorld_uiactionPoolSize;
extern "C" void** bhkWorld_WindActionPoolA;

extern "C" void bhkWorld_SetGlobalWindActivated(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (value == p[0x170]) {
        return;
    }
    p[0x170] = value;
    uint32_t count = bhkWorld_uiactionPoolSize;
    uint32_t i = 0;
    if (count == 0) {
        return;
    }
    do {
        void* entry = bhkWorld_WindActionPoolA[i];
        if (entry != nullptr) {
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(entry) + 0x58) = value;
            count = bhkWorld_uiactionPoolSize;
        }
        ++i;
    } while (i < count);
}
}   // namespace ns_bhkWorld_SetGlobalWindActivated

// @f4 0x141d72a30
namespace ns_bhkWorld_ScaleSolverInfo {
// src: PC_PDB_2019, class and lock methods
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void LockForWrite() throw();
    void UnlockRead() throw();
    void UnlockWrite() throw();

private:
    uint32_t writerThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019, solver type and method; reasoned name for the step count
struct hknpSolverInfo
{
    void setTauAndDamping(float tau, float damping) throw();

    std::aligned_storage<0xb4, 4>::type solverParameters;
    uint32_t m_numSteps;
};

// src: PC_PDB_2019, class; reasoned names for the partially reconstructed layouts
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<0x320, 8>::type simulationState;
    hknpSolverInfo m_solverInfo;
    std::aligned_storage<0x2f0, 8>::type worldState;
};

class hknpBSWorld : public hknpWorld
{
public:
    BSReadWriteLock worldLock;
};

class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkIWorldStepListener;

// src: PC_PDB_2019, array specialization and member layout
template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase
{
};

class bhkWorld : public NiObject
{
protected:
    void ScaleSolverInfo();

private:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

extern const float real_3c888889;
extern const float real_40800000;
extern const float real_3f800000;
extern float bhkWorld_fStepTimeS;
extern const float real_3f7fbe77;
extern const float real_3f19999a;
extern const float real_3e800000;

// src: reasoned name for the scoped physics world lock
class ScopedPhysicsWorldLock
{
public:
    enum Mode
    {
        Read,
        Write,
        Unlocked
    };

    ScopedPhysicsWorldLock(hknpBSWorld* world, Mode mode) throw() :
        world(world), mode(mode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                if (mode == Read)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            this->world = nullptr;
            this->mode = Unlocked;
        }
    }

    ~ScopedPhysicsWorldLock() throw()
    {
        if (world)
        {
            if (mode == Read)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: PC_PDB_2019 0x141d72a30
void bhkWorld::ScaleSolverInfo()
{
    hknpBSWorld* world = spWorldNP.val();
    ScopedPhysicsWorldLock lock(world, ScopedPhysicsWorldLock::Write);

    const float baseStep = real_3c888889;
    const float targetTime = real_40800000;
    const float damping = real_3f800000;
    const uint32_t minSteps = 4;
    const float stepTime = baseStep / bhkWorld_fStepTimeS;
    const float targetSteps = targetTime / stepTime + real_3f7fbe77;
    uint32_t numSteps = static_cast<uint32_t>(targetSteps);
    if (numSteps < minSteps)
        numSteps = minSteps;

    hknpSolverInfo& solverInfo = world->m_solverInfo;
    const float simulatedTime = static_cast<float>(numSteps) * stepTime;
    const float tau = real_3f19999a / (simulatedTime * real_3e800000);
    solverInfo.setTauAndDamping(tau, damping);
    solverInfo.m_numSteps = numSteps;
}
}   // namespace ns_bhkWorld_ScaleSolverInfo

// @f4 0x141d72b30
namespace ns_bhkWorld_ResizeClothBuffer {
struct Object;
struct Result1;
struct Result3;

struct Object
{
	char pad00[0x148];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
};

struct Result1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result3
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
unsigned int hclWorld_calcStepBufferSize(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_alignedFree(unsigned __int64, unsigned __int64);
unsigned __int64 hkMemoryRouter_alignedAlloc(unsigned __int64, unsigned int, unsigned int);

void bhkWorld_ResizeClothBuffer(Object* apThis)
{
	unsigned int r0 = hclWorld_calcStepBufferSize(apThis->u148);
	unsigned int v0 = (unsigned int)r0;
	if ((int)((unsigned int)r0) > (int)apThis->u158)
	{
	unsigned __int64 v1 = apThis->u150;
	if (v1)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r1->u58, v1);
	}
	Result3* r3 = (Result3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	unsigned __int64 r4 = hkMemoryRouter_alignedAlloc(r3->u58, v0, 0x10);
	apThis->u158 = v0;
	apThis->u150 = r4;
	}
}
}   // namespace ns_bhkWorld_ResizeClothBuffer

// @f4 0x141d72be0
namespace ns_bhkPickData_Reset {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
    unsigned short m8c; // +0x8c
    uint8_t pad8e[0x2];
    unsigned int m90; // +0x90
    int m94; // +0x94
    void* m98; // +0x98
    int ma0; // +0xa0
    unsigned short ma4; // +0xa4
    uint8_t pada6[0x2];
    unsigned int ma8; // +0xa8
    int mac; // +0xac
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    uint8_t padc0[0x10];
    Object2* md0; // +0xd0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual int vf2(int);
};

void bhkPickData_Reset(Object* apArg1)
{
    apArg1->m80 = 0x7f7fffee;
    (&apArg1->mb8)[0] = 0;
    apArg1->m60 = _mm_setzero_ps();
    apArg1->m70 = _mm_setzero_ps();
    (&apArg1->m88)[0] = 0x7fffffff;
    apArg1->m90 = 0xffffffff;
    apArg1->m8c = 0xffff;
    apArg1->m94 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0x7fffffff;
    apArg1->ma8 = 0xffffffff;
    apArg1->ma4 = 0xffff;
    apArg1->mac = 0;
    apArg1->mb0 = 0;
    if (apArg1->md0 != 0)
    {
        apArg1->md0->vf2(0); return;
    }
}
}   // namespace ns_bhkPickData_Reset

// @f4 0x141d72c70
namespace ns_bhkPickData_GetBody {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpAutoReadAccess
{
public:
    explicit hknpAutoReadAccess(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
    ~hknpAutoReadAccess() { check->releaseReadAccess(); }
    hknpThreadSafetyCheck* check;
};

class hknpBody { public: uint8_t data[0x90]; };

class hknpBSWorld
{
public:
    uint8_t pad00[0x20];
    hknpBody* m_bodies;                      // 0x20
    uint8_t pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_check;           // 0x690
};

class bhkPickData
{
public:
    const hknpBody* GetBody() const;

    uint8_t npCastQuery[0xa0];
    int bodyId;                              // 0xa0
    uint8_t pad[0x1c];
    hknpBSWorld* spCastWorld;          // 0xc0
};

// src: PC_PDB_2019 0x141d72c70
const hknpBody* bhkPickData::GetBody() const
{
    const hknpBody* body = 0;
    hknpBSWorld* world = spCastWorld;
    if (world) {
        int id = bodyId;
        if (id != 0x7fffffff) {
            hknpAutoReadAccess access(&world->m_check);
            body = &world->m_bodies[id];
        }
    }
    return body;
}
}   // namespace ns_bhkPickData_GetBody

// @f4 0x141d72d10
namespace ns_bhkPickData_GetNiAVObject_void {
uint64_t bhkUtilFunctions_GetAVObjectFromBodyID(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t bhkPickData_GetNiAVObject_void(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xbc);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa0);
            return bhkUtilFunctions_GetAVObjectFromBodyID(value2, value3, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_bhkPickData_GetNiAVObject_void

// @f4 0x141d72d40
namespace ns_bhkPickData_GetNiAVObject_hknpRayCastQueryResult {
class NiAVObject;

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpBody
{
public:
    unsigned char pad00[0x40];
    unsigned int m_flags;
    unsigned char pad44[0x4c];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    unsigned char pad00[0x20];
    hknpBody* m_bodies;
    unsigned int m_bodiesSize;
    unsigned int m_bodiesCapacityAndFlags;
    unsigned char pad30[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    unsigned char pad00[0x40];
    hknpBodyId m_bodyId;
    unsigned char pad44[0x1c];
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x10];
    NiAVObject* m_pkSceneObject;

    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

class bhkPickData
{
public:
    unsigned char pad00[0xc0];
    const hknpBSWorld* spCastWorld;

    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& arResult) const;
};

// src: PC_PDB_2019 0x141d72d40
NiAVObject* bhkPickData::GetNiAVObject(const hknpRayCastQueryResult& arResult) const
{
    NiAVObject* pResult = 0;
    if (spCastWorld)
    {
        unsigned int bValid;
        {
            const hknpBSWorld* pWorld = spCastWorld;
            hknpBodyId bodyId = arResult.m_bodyId;
            hknpWorld::ReadGuard g(&pWorld->m_threadSafetyCheck);
            bValid = bodyId.m_serialAndIndex != 0x7fffffff
                && static_cast<unsigned int>(bodyId.m_serialAndIndex) < (pWorld->m_bodiesCapacityAndFlags & 0x3fffffff)
                && (pWorld->m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0;
        }
        if (bValid)
        {
            const hknpBody& body = spCastWorld->getBody(arResult.m_bodyId);
            bhkNPCollisionObject* pCol = bhkNPCollisionObject::Getbhk(body);
            if (pCol)
                pResult = pCol->m_pkSceneObject;
        }
    }
    return pResult;
}
}   // namespace ns_bhkPickData_GetNiAVObject_hknpRayCastQueryResult

// @f4 0x141d72e40
namespace ns_bhkPickData_GetAllCollectorRayHitSize {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void* Slot05();
};

struct Object {
    char unk00[0xd0];
    Target* target;  // d0
    int disabled;              // d8
};

// src: reasoned; slot 5 of the target unless disabled (then null). Name unknown.
void* bhkPickData_GetAllCollectorRayHitSize(const Object* object)
{
    if (object->disabled == 0) {
        return object->target->Slot05();
    }
    return 0;
}
}   // namespace ns_bhkPickData_GetAllCollectorRayHitSize

// @f4 0x141d72e60
namespace ns_bhkPickData_GetAllCollectorRayHitAt {
struct hknpBodyIdDiscriminant;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpCollisionQueryType {
    enum Enum : int;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkUint32 m_hitFlags;
};

struct hknpRayCastQueryResult : hknpCollisionResult {};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {};

class bhkPickData {
public:
    bool GetAllCollectorRayHitAt(unsigned int index, hknpRayCastQueryResult& hit) const;

private:
    enum CollectorType { ALL_HITS };

    unsigned char m_queryState[0xd0];
    hknpAllHitsCollector* m_allHitsCollector;
    CollectorType m_collectorType;
};

// src: PC_PDB_2019 0x141d72e60
bool bhkPickData::GetAllCollectorRayHitAt(unsigned int index, hknpRayCastQueryResult& hit) const
{
    bool found = false;
    if (m_collectorType == ALL_HITS && m_allHitsCollector &&
        m_allHitsCollector->getNumHits() > static_cast<int>(index)) {
        found = true;
        static_cast<hknpCollisionResult&>(hit) = m_allHitsCollector->getHits()[index];
    }
    return found;
}
}   // namespace ns_bhkPickData_GetAllCollectorRayHitAt

// @f4 0x141d72f60
namespace ns_bhkPickData_SortAllCollectorHits {
void hknpAllHitsCollector_sortHits(void* target);

struct Object {
    char unk00[0xd0];
    void* target;   // d0
    int disabled;   // d8
};

// src: reasoned; hknpAllHitsCollector_sortHits on the target unless disabled. Name unknown.
void bhkPickData_SortAllCollectorHits(const Object* object)
{
    if (object->disabled == 0) {
        hknpAllHitsCollector_sortHits(object->target);
    }
}
}   // namespace ns_bhkPickData_SortAllCollectorHits

// @f4 0x141d72f80
namespace ns_bhkPickData_AddAllCollectorRayHit {
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
};

struct Object {
    char unk00[0xd0];
    Target* target;  // d0
    int disabled;              // d8
};

// src: reasoned; slot 3 of the target unless disabled or missing. Name unknown.
void bhkPickData_AddAllCollectorRayHit(const Object* object)
{
    if (object->disabled == 0) {
        Target* target = object->target;
        if (target) {
            target->Slot03();
        }
    }
}
}   // namespace ns_bhkPickData_AddAllCollectorRayHit

// @f4 0x141d72fb0
namespace ns_bhkPickData_SetHitFraction {
float bhkPickData_SetHitFraction(uint64_t arg1, float arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x3c);
    *reinterpret_cast<float*>(arg1 + 0x80) = (value1 * arg2);
    return (value1 * arg2);
}
}   // namespace ns_bhkPickData_SetHitFraction

// @f4 0x141d72fd0
namespace ns_bhkPickData_HasHit {
// bhkPickData_HasHit: whether the 32-bit value at +0xBC is not zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t unkB8;  // B8
    uint32_t value;  // BC

    bool bhkPickData_HasHit();
};

bool Object::bhkPickData_HasHit()
{
    return value != 0;
}
}   // namespace ns_bhkPickData_HasHit

// @f4 0x141d72ff0
namespace ns_bhkPickData_GetHitFraction_void {
extern "C" __m128 hkMath_hkSse_floatTwo;

struct QuaternionSource
{
    uint8_t unknown000[0x30];
    __m128 components;
    uint8_t unknown040[0x40];
    float scalar;
};

extern "C" __m128 bhkPickData_GetHitFraction_void(QuaternionSource* object)
{
    float scalar = object->scalar;
    __m128 components = object->components;
    __m128 scalarVector = _mm_load_ss(&scalar);
    __m128 zero = _mm_setzero_ps();
    __m128 wComponent = _mm_shuffle_ps(components, components, 0xff);
    scalarVector = _mm_shuffle_ps(scalarVector, scalarVector, 0);
    __m128 reciprocal = _mm_rcp_ps(wComponent);
    __m128 zeroMask = _mm_cmpeq_ps(wComponent, zero);
    __m128 product = _mm_mul_ps(reciprocal, wComponent);
    __m128 result = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    result = _mm_mul_ps(result, reciprocal);
    result = _mm_mul_ps(result, scalarVector);
    return _mm_andnot_ps(zeroMask, result);
}
}   // namespace ns_bhkPickData_GetHitFraction_void
