// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPointer.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"

// @f4 0x140f12200
namespace ns_ActorRelativeToPlayer_Find {
struct Entry
{
    uint32_t id;
    float distSq;
};

extern uint32_t ActorRelativeToPlayer_uiFront;
extern uint32_t ActorRelativeToPlayer_uiCount[];
extern Entry ActorRelativeToPlayer_ActorsA[][64];

bool ActorRelativeToPlayer_Find(const uint32_t* id, uint32_t limit, float radius, bool (*pred)(uint32_t*))
{
    uint32_t buf = ActorRelativeToPlayer_uiFront;
    float r2 = radius * radius;
    Entry* e = ActorRelativeToPlayer_ActorsA[buf];
    uint32_t count = ActorRelativeToPlayer_uiCount[buf];
    uint32_t i = 0;
    while (count != 0) {
        --count;
        if (i >= limit || !(r2 >= e->distSq)) break;
        bool ok = true;
        if (pred) {
            uint32_t tmp = e->id;
            ok = pred(&tmp);
        }
        if (ok) {
            if (e->id == *id) return true;
            ++i;
        }
        ++e;
    }
    return false;
}
}   // namespace ns_ActorRelativeToPlayer_Find

// @f4 0x140f123b0
namespace ns_TestVisibility {
// src: PC_PDB_2019 0x140f123b0

// The node classes this visibility test walks are not part of the shared headers, so the part
// of them it needs is declared here.

class NiNode;

// The room-visibility service the test falls back to.
extern void* appMain_2;

// A global switch that turns the fade check off while the game is loading.
extern bool BSFadeNode_bFadeEnabled;

class Main
{
public:
    bool IsRoomVisible(NiNode* apNode);

    static Main* GetSingleton()
    {
        return (Main*)appMain_2;
    }
};

// A scene object: the virtual table, the parent link, the transforms and the flag word.
class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();

    // The object this one belongs to, or null for the root of the scene.
    virtual NiAVObject* GetOwner();

    unsigned __int64 m_reserved[4];       // 0x08, the name and property block
    NiNode* m_pkParent;                   // 0x28
    unsigned char m_transform[0xd8];      // 0x30, the transforms and the world bound
    unsigned __int64 m_uFlags;            // 0x108
    unsigned char m_tail[0x90];           // 0x110, the render state of derived objects
    float m_fFadeAmount;                  // 0x1a0
};

// An object is visible when it is not switched off, when the object owning it is not fading in
// and when the owning object's fade has not finished; otherwise the room test decides.
bool TestVisibility(NiAVObject* apObject)
{
    if (apObject)
    {
        bool isSwitchedOn = ((apObject->m_uFlags >> 14) & 1) == 1;
        if (isSwitchedOn)
        {
            NiAVObject* pOwner = apObject->GetOwner();
            if (pOwner)
            {
                bool ownerIsFadingIn = ((pOwner->m_uFlags >> 15) & 1) == 1;
                if (!ownerIsFadingIn && BSFadeNode_bFadeEnabled && pOwner->m_fFadeAmount <= 0.0f)
                    return false;
            }
        }
        return Main::GetSingleton()->IsRoomVisible(apObject->m_pkParent);
    }
    return false;
}
}   // namespace ns_TestVisibility

// @f4 0x140f12420
namespace ns_ProcessListJobs_Clear {
namespace ProcessListJobs { void Clear(bool abTF); }

extern uint64_t ProcessListJobs_ActorProcessDataA;
extern uint32_t ProcessListJobs_ActorProcessDataA_iSize;
extern uint64_t ProcessListJobs_MFJobDataA;
extern uint32_t ProcessListJobs_MFJobDataA_iSize;
extern uint64_t ProcessListJobs_RagdollVelUpdateDataA;
extern uint32_t ProcessListJobs_RagdollVelUpdateDataA_iSize;
void BSTArrayHeapAllocator_Deallocate(uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint32_t decref_38(int64_t * v2, int64_t * v5)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v5 + 8))(v5);
    }
    return count;
}

// src: PC_PDB_2019 0x140f12420
void ProcessListJobs::Clear(bool abTF)
{
    int64_t *v2;
    int64_t v4;
    int64_t *v5;
    int64_t *v6;
    uint64_t v7;

    if (ProcessListJobs_ActorProcessDataA != (uint64_t)((int64_t *)0x0)) {
        if (ProcessListJobs_ActorProcessDataA_iSize != 0) {
            v7 = (uint64_t)ProcessListJobs_ActorProcessDataA_iSize;
            v6 = (int64_t *)(ProcessListJobs_ActorProcessDataA);
            do {
                v4 = *v6;
                if (v4 != 0) {
                    DecRefCount((uint8_t *)(v4 + 0x20));
                }
                v6 = v6 + 2;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_ActorProcessDataA);
        }
        ProcessListJobs_ActorProcessDataA_iSize = 0;
    }
    if (ProcessListJobs_MFJobDataA != 0) {
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_MFJobDataA);
        }
        ProcessListJobs_MFJobDataA_iSize = 0;
    }
    if (ProcessListJobs_RagdollVelUpdateDataA != (uint64_t)((int64_t *)0x0)) {
        if (ProcessListJobs_RagdollVelUpdateDataA_iSize != 0) {
            v7 = (uint64_t)ProcessListJobs_RagdollVelUpdateDataA_iSize;
            v6 = (int64_t *)(ProcessListJobs_RagdollVelUpdateDataA);
            do {
                v5 = (int64_t *)*v6;
                if (v5 != (int64_t *)0x0) {
                    v2 = v5 + 1;
                    decref_38(v2, v5);
                }
                v6 = v6 + 1;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_RagdollVelUpdateDataA);
        }
        ProcessListJobs_RagdollVelUpdateDataA_iSize = 0;
    }
    return;
}
}   // namespace ns_ProcessListJobs_Clear

// @f4 0x140f12530
namespace ns_ProcessListJobs_ActorProcessJob {
struct ActorUpdateJob
{
    void* actor;        // 0x00
    float timeStep;     // 0x08
    bool moves;         // 0x0c
};
extern ActorUpdateJob* ProcessListJobs_ActorProcessDataA;       // the job data, one entry per actor
void ProcessListJobs_ActorProcessData_Process(ActorUpdateJob* job);

// Job function: the argument is the index of the job data.
void ProcessListJobs_ActorProcessJob(void* jobIndex)
{
    ProcessListJobs_ActorProcessData_Process(&ProcessListJobs_ActorProcessDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))]);
}
}   // namespace ns_ProcessListJobs_ActorProcessJob

// @f4 0x140f12550
namespace ns_ProcessListJobs_ActorSGUpdateJob {
class Actor
{
public:
    void IncRefCount();
    void DecRefCount();
};
class ProcessLists
{
public:
    static void UpdateActorAnimScenegraph(const NiPointer<Actor>& actor);
};
struct ActorUpdateJob
{
    NiPointer<Actor> actor;     // 0x00
    float timeStep;             // 0x08
    bool moves;                 // 0x0c
};
extern ActorUpdateJob* ProcessListJobs_ActorProcessDataA;       // the job data, one entry per actor

// Job function: the argument is the index of the job data.
void ProcessListJobs_ActorSGUpdateJob(void* jobIndex)
{
    ProcessLists::UpdateActorAnimScenegraph(ProcessListJobs_ActorProcessDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))].actor);
}
}   // namespace ns_ProcessListJobs_ActorSGUpdateJob

// @f4 0x140f12570
namespace ns_ProcessListJobs_MuzzleFlashJob {
class MuzzleFlash;
namespace ProcessListJobs {
class MFJobData
{
public:
    void Process();

    MuzzleFlash* muzzleFlash;   // 0x00
    float timeStep;             // 0x08
    bool visible;               // 0x0c
};
}
extern ProcessListJobs::MFJobData* ProcessListJobs_MFJobDataA;       // the job data, one entry per muzzle flash

// Job function of ProcessListJobs::AddMuzzleFlashJob: the argument is the index of the job data.
void ProcessListJobs_MuzzleFlashJob(void* jobIndex)
{
    ProcessListJobs_MFJobDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))].Process();
}
}   // namespace ns_ProcessListJobs_MuzzleFlashJob

// @f4 0x140f12590
namespace ns_ProcessListJobs_RagdollVelocityUpdateJob {
uint64_t hknpBSWorld_DeferPhysicsCommands(uint8_t);
uint64_t bhkUtilFunctions_UpdateBodyVelocities(uint64_t, uint32_t);

extern uint64_t ProcessListJobs_RagdollVelUpdateDataA;

uint64_t ProcessListJobs_RagdollVelocityUpdateJob(uint64_t arg1)
{
    hknpBSWorld_DeferPhysicsCommands(1);
    const uint64_t value161 = ProcessListJobs_RagdollVelUpdateDataA;
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value161 + (static_cast<uint64_t>(static_cast<uint32_t>(arg1)) * 8));
    bhkUtilFunctions_UpdateBodyVelocities(value251, 0);
    return hknpBSWorld_DeferPhysicsCommands(static_cast<uint8_t>(0));
}
}   // namespace ns_ProcessListJobs_RagdollVelocityUpdateJob

// @f4 0x140f125d0
namespace ns_ProcessListJobs_AddMuzzleFlashJob {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class MuzzleFlash;

// What a queued muzzle flash job works on.
struct Unknown_JobData {
    Unknown_JobData(MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
        : pFlash(apFlash), fDeltaTime(afDeltaTime), bRemoved(abRemoved)
    {
    }

    MuzzleFlash* pFlash;
    float fDeltaTime;
    bool bRemoved;
};

// A BSTArray of muzzle flash job data on the heap allocator.
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The muzzle flashes the queued jobs update.
extern Unknown_Array ProcessListJobs_MFJobDataA;

// Updates the muzzle flash queued at the index it is given.
void ProcessListJobs_MuzzleFlashJob(void* apData);

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved);

// Queues apFlash and adds a job that updates it.  src: PC_PDB_2019 0x140f125d0
void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &ProcessListJobs_MFJobDataA.allocator;
    uint32_t index = ProcessListJobs_MFJobDataA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         ProcessListJobs_MFJobDataA.allocator.capacity, sizeof(Unknown_JobData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_JobData*>(ProcessListJobs_MFJobDataA.allocator.data) + index) Unknown_JobData(apFlash, afDeltaTime, abRemoved);
    }
    arJobList.AddJob(ProcessListJobs_MuzzleFlashJob, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace ns_ProcessListJobs_AddMuzzleFlashJob

// @f4 0x140f12690
namespace ns_ProcessListJobs_AddRagdollVelocityUpdateJob {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A scene graph object; its reference count sits at 0x08.  src: PC_PDB_2019 NiAVObject (NiRefObject base)
class NiAVObject {
public:
    virtual ~NiAVObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    T* m_pObject;
};

// A BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>.
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The objects whose ragdoll velocities the queued jobs update.
extern Unknown_Array ProcessListJobs_RagdollVelUpdateDataA;

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void RagdollVelocityUpdateJob(void* apData);
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj);

// Queues apObj and adds a job for it that updates its ragdoll velocity.  src: PC_PDB_2019 0x140f12690
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &ProcessListJobs_RagdollVelUpdateDataA.allocator;
    uint32_t index = ProcessListJobs_RagdollVelUpdateDataA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         ProcessListJobs_RagdollVelUpdateDataA.allocator.capacity, sizeof(NiPointer<NiAVObject>));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<NiPointer<NiAVObject>*>(ProcessListJobs_RagdollVelUpdateDataA.allocator.data) + index) NiPointer<NiAVObject>(apObj);
    }
    arJobList.AddJob(RagdollVelocityUpdateJob, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace ns_ProcessListJobs_AddRagdollVelocityUpdateJob

// @f4 0x140f12780
namespace ns_lambda_50f535b0_operator_call {
// Vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
// Vtable of BSTArrayBase::IAllocatorFunctor.  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

struct TESObjectREFR;

// Actor: reference-count field at +0x28 (lock inc dword ptr [actor+0x28]).  // src: PDB 1.10.155
struct Actor
{
    char pad[0x28];
    long m_uiRefCount;
};

// BSHandleRefObject embedded at TESObjectREFR+0x20.  // src: CommonLibF4
struct BSHandleRefObject
{
    void* vftable;
    long m_uiRefCount; // +8
};

struct TESObjectREFRWithRef
{
    char pad[0x20];
    BSHandleRefObject refObject;
};

// ProcessListJobs::ActorProcessData  // src: PDB 1.10.155
struct ActorProcessData
{
    TESObjectREFR* spActor;         // +0
    float fDelta;                   // +8
    unsigned char bRunMovement;     // +0xc
};

// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern "C" ActorProcessData* ProcessListJobs_ActorProcessDataA; // pBuffer
extern "C" unsigned ProcessListJobs_ActorProcessDataA_iAllocSize;          // iAllocSize
extern "C" BSTArrayBase ProcessListJobs_ActorProcessDataA_iSize;      // BSTArrayBase subobject

// Allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    ActorProcessData** owner;
};

struct VATS;
extern "C" VATS* BSTSingletonSDMBase_pinstanceS_57;         // src: PDB 1.10.155
extern "C" float appTimer_fDelta;         // appTimer.fDelta, src: PDB 1.10.155

struct JobListSlot
{
    void* m_pObject;
};

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize);
// ProcessListJobs::ActorProcessJob / ActorSGUpdateJob  // src: PDB 1.10.155
extern "C" void ProcessListJobs_ActorProcessJob();
extern "C" void ProcessListJobs_ActorSGUpdateJob();
// VATS::GetUpdateMult  // src: PDB 1.10.155
extern "C" float VATS_GetUpdateMult(VATS* vats, const TESObjectREFR* refr);
// BSJobs::JobList::AddJob  // src: PDB 1.10.155
extern "C" void BSJobs_JobList_AddJob(void* jobList, void* job, uint64_t index, void* arg);

// <lambda>::operator()  // src: PDB 1.10.155
void lambda_50f535b0_operator_call(JobListSlot* arActor, const TESObjectREFR** a2)
{
    AllocatorFunctorStorage functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = &ProcessListJobs_ActorProcessDataA;

    unsigned int index = BSTArrayBase_AddUninitialized(&ProcessListJobs_ActorProcessDataA_iSize, &functor, ProcessListJobs_ActorProcessDataA_iAllocSize, 0x10u);

    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFFu)
    {
        ActorProcessData* fresh = &ProcessListJobs_ActorProcessDataA[index];
        if (fresh != nullptr)
        {
            fresh->spActor = nullptr;
            fresh->fDelta = 0.0f;
            fresh->bRunMovement = 0;
        }
    }

    ActorProcessData* data = &ProcessListJobs_ActorProcessDataA[index];
    TESObjectREFR* newActor = (TESObjectREFR*)*a2;
    TESObjectREFR* oldActor = data->spActor;

    if (oldActor != newActor)
    {
        if (newActor != nullptr)
            _InterlockedIncrement(&((Actor*)newActor)->m_uiRefCount);
        data->spActor = newActor;

        if (oldActor != nullptr)
        {
            BSHandleRefObject* ref = &((TESObjectREFRWithRef*)oldActor)->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            {
                typedef void (*ReleaseFn)(BSHandleRefObject*);
                ((ReleaseFn)((void**)ref->vftable)[1])(ref);
            }
        }
    }

    float scale = appTimer_fDelta;
    float result = scale * VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_57, *a2);
    data->fDelta = result;

    Actor* actor = (Actor*)arActor[0].m_pObject;
    data->bRunMovement = *(unsigned char*)((char*)actor + 0x215);

    BSJobs_JobList_AddJob(arActor[1].m_pObject, (void*)&ProcessListJobs_ActorProcessJob, index, nullptr);
    BSJobs_JobList_AddJob(arActor[2].m_pObject, (void*)&ProcessListJobs_ActorSGUpdateJob, index, nullptr);
}
}   // namespace ns_lambda_50f535b0_operator_call

// @f4 0x140f128f0
namespace ns_lambda_8375d86d_operator_call {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct TESObjectCELL {
    uint8_t unk00[0x44];
    uint8_t cellState;
};

struct ProcessData {
    uint8_t unk00[0x28];
    void* target;
};

class TESForm {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (flags >> 5) & 1; }
    bool IsDisabled() const { return (flags >> 11) & 1; }
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual ProcessData* GetProcessData();

    BSHandleRefObject handleRefObject;
    uint8_t unk30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class Actor : public TESObjectREFR {
public:
    uint8_t unkC0[0x300 - 0xc0];
    void* currentProcess;
};

struct SmartPtr {
    TESObjectREFR* ptr;
};

template <class T> struct NiPointer {
    T* ptr;
};

struct ActorCollector {
    void Collect(Actor* actor);

    void* handleList;
    void* actors;
};

struct FlagSetter {
    bool* result;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

__declspec(noalias) bool ResolveHandle(const uint32_t* handle, SmartPtr& result);
bool Actor_ShouldAIProcessActor(Actor* actor);
bool TESObjectREFR_GetEditorDead(Actor* actor);
int Actor_GetProcessLevel(Actor* actor);
bool Actor_IsOnMount(Actor* actor);
const uint32_t* AIProcess_GetFollowTarget(void* process, uint32_t* handle);
const uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
void BSTObjectArena_Add_Main(void* list, const uint32_t* handle);
void lambda_50f535b0_operator_call(void* array, const NiPointer<Actor>& actor);
bool Actor_IsBeingRidden(Actor* actor);
void TESObjectREFR_ForEachInteraction_lambda_4ce17ca0(Actor* actor, void* list);
bool AIProcess_QUpdateEditorDeadActorModel(void* process);
bool AIProcess_QEditorDeadActorActive(void* process);
void* AIProcess_GetClothExtraDataCache(void* process, Actor* actor);
void BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a(void* group, FlagSetter* setter);

__forceinline void ActorCollector::Collect(Actor* actor)
{
    if (!TESObjectREFR_GetEditorDead(actor)) {
        bool handled = false;
        if (Actor_GetProcessLevel(actor) == 0) {
            if (Actor_IsOnMount(actor)) {
                return;
            }
            if (actor->currentProcess) {
                uint32_t handle;
                const uint32_t* processHandle = AIProcess_GetFollowTarget(actor->currentProcess, &handle);
                SmartPtr ref;
                ref.ptr = 0;
                ResolveHandle(processHandle, ref);
                TESObjectREFR* refr = ref.ptr;
                if (refr) {
                    Actor* other = refr->formType == 0x41 ? static_cast<Actor*>(refr) : 0;
                    if (other && Actor_GetProcessLevel(other) == 0) {
                        handled = true;
                        uint32_t actorHandle;
                        BSTObjectArena_Add_Main(this->handleList, Actor_GetActorHandle(actor, &actorHandle));
                    }
                    refr->handleRefObject.DecRef();
                }
            }
            if (handled) {
                return;
            }
        }
        NiPointer<Actor> pointer;
        pointer.ptr = actor;
        actor->handleRefObject.IncRef();
        lambda_50f535b0_operator_call(this->actors, pointer);
        actor->handleRefObject.DecRef();
        if (Actor_IsBeingRidden(actor)) {
            TESObjectREFR_ForEachInteraction_lambda_4ce17ca0(actor, this->handleList);
        }
    } else {
        if (actor->currentProcess) {
            bool add;
            if (AIProcess_QUpdateEditorDeadActorModel(actor->currentProcess) || AIProcess_QEditorDeadActorActive(actor->currentProcess)) {
                add = true;
            } else {
                add = false;
                void* group = AIProcess_GetClothExtraDataCache(actor->currentProcess, actor);
                if (group) {
                    FlagSetter setter;
                    setter.result = &add;
                    BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a(group, &setter);
                }
                if (!add) {
                    return;
                }
            }
            NiPointer<Actor> pointer;
            pointer.ptr = actor;
            actor->handleRefObject.IncRef();
            lambda_50f535b0_operator_call(this->actors, pointer);
            actor->handleRefObject.DecRef();
        }
    }
}

uint32_t lambda_8375d86d_operator_call(ActorCollector* collector, TESForm* form)
{
    Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
    if (actor->parentCell && actor->parentCell->cellState == 8 && !actor->IsDeleted() &&
        !actor->IsDisabled() && actor != TESObjectREFR_pPlayerRefr && Actor_ShouldAIProcessActor(actor) &&
        actor->GetProcessData() && actor->GetProcessData()->target) {
        collector->Collect(actor);
    }
    return 1;
}
}   // namespace ns_lambda_8375d86d_operator_call

// @f4 0x140f12be0
namespace ns_lambda_6a25d20a_operator_call {
uint64_t BSClothExtraData_HasWorld(uint64_t);

bool lambda_6a25d20a_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult171 = BSClothExtraData_HasWorld(arg2);
        if (!(static_cast<uint8_t>(callResult171) == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value261) = 1;
        }
    }
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value321);
    return value371 == static_cast<uint8_t>(0);
}
}   // namespace ns_lambda_6a25d20a_operator_call

// @f4 0x140f12ee0
namespace ns_lambda_bd804c1c_operator_call {
// Bounding-volume types of the physics library.  src: PDB 1.10.155
struct hkVector4f
{
    __m128 m_quad;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

// Collision filter information of one rigid body.  src: PDB 1.10.155
struct CFilter
{
    unsigned int uiFilter;
};

struct bhkNPCollisionObject;

// bhkNPCollisionObject::GetCollisionFilterInfo / bhkNPCollisionObject::GetAabb
// src: PDB 1.10.155
CFilter* bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* apCollisionObject, CFilter* apFilter);
void bhkNPCollisionObject_GetAabb(bhkNPCollisionObject* apCollisionObject, hkAabb* apAabb);

// Visitor that merges the bounds of a collision object into an accumulated box.
// src: PDB 1.10.155
struct NPBoundsUnionVisitor
{
    hkAabb* m_pBounds;

    int operator()(bhkNPCollisionObject* apCollisionObject) const;
};

int NPBoundsUnionVisitor::operator()(bhkNPCollisionObject* apCollisionObject) const
{
    CFilter filter;
    if ((bhkNPCollisionObject_GetCollisionFilterInfo(apCollisionObject, &filter)->uiFilter & 0x7F) != 0x1E)
    {
        hkAabb bodyAabb;
        bhkNPCollisionObject_GetAabb(apCollisionObject, &bodyAabb);
        hkAabb* bounds = m_pBounds;
        bounds->m_min.m_quad = _mm_min_ps(bounds->m_min.m_quad, bodyAabb.m_min.m_quad);
        bounds->m_max.m_quad = _mm_max_ps(bounds->m_max.m_quad, bodyAabb.m_max.m_quad);
    }
    return 0;
}
}   // namespace ns_lambda_bd804c1c_operator_call

// @f4 0x140f12f70
namespace ns_lambda_918b3694_operator_call {
// src: PC_PDB_2019 0x140f12f70

namespace {

class TESObjectREFR;
class TESObjectCELL;
class AIProcess;
class NiAVObject;
class Actor;

struct NiPoint3
{
	NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	NiPoint3() : x(0), y(0), z(0) {}
	float x;
	float y;
	float z;

	float& operator[](int aiIndex)
	{
		return (&x)[aiIndex];
	}

	const float& operator[](int aiIndex) const
	{
		return (&x)[aiIndex];
	}
};

// src: PDB 1.10.155
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
	NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
	NiPoint3A() : NiPoint3() {}
	NiPoint3A(const NiPoint3& arOther) : NiPoint3(arOther) {}
	float SqrLength() const  // src: PDB 1.10.155 (0x140026950)
	{
		__m128 kLanes = _mm_mul_ps(*reinterpret_cast<const __m128*>(this),
			*reinterpret_cast<const __m128*>(this));
		__m128 kSwapped = _mm_shuffle_ps(kLanes, kLanes, _MM_SHUFFLE(2, 1, 2, 1));
		kLanes = _mm_add_ss(kLanes, kSwapped);
		kSwapped = _mm_shuffle_ps(kSwapped, kSwapped, _MM_SHUFFLE(1, 1, 1, 1));
		return _mm_cvtss_f32(_mm_add_ss(kLanes, kSwapped));
	}
};

class NiAVObject
{
public:
	unsigned char gap_000[0x28];
	NiAVObject* m_pkParent;
};

struct TESObjectREFR_vtbl
{
	void* gap_000[0x8c];
	NiAVObject* (__fastcall* Get3D)(TESObjectREFR* apThis);
};

class BSScrapArrayAllocator
{
public:
	void* scrapHeap;
	void* data;
	uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class TESObjectCELL
{
public:
	unsigned char gap_000[0x44];
	unsigned char cCellState;
};

class TESObjectREFR
{
public:
	TESObjectREFR_vtbl* vftable;
	const void* pSourceFileArray;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;
	unsigned char gap_01b[0xb8 - 0x1b];
	TESObjectCELL* pParentCell;
	unsigned char gap_0c0[0xd0 - 0xc0];
	NiPoint3 Location;

	bool GetEditorDead() const;  // src: PDB 1.10.155

	bool IsDeleted() const  // src: reasoned
	{
		return ((iFormFlags >> 5) & 1) != 0;
	}

	bool IsDisabled() const  // src: reasoned
	{
		return ((iFormFlags >> 11) & 1) != 0;
	}
};

class Actor : public TESObjectREFR
{
public:
	unsigned char gap_0e0[0x300 - 0xe0];
	AIProcess* pCurrentProcess;
};

class BSClothExtraData
{
};

class AIProcess
{
public:
	const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>*
		GetClothExtraDataCache(const Actor& arActor) const;  // src: PDB 1.10.155
};

struct ActorDistance
{
	Actor* pActor;
	float fDistanceSq;
};

struct ActorRangeContext
{
	const NiPoint3* pPoint;
	BSTArray<ActorDistance, BSScrapArrayAllocator>* pList;
};

struct ScrapAllocatorFunctor
{
	const void** vtable;
	BSScrapArrayAllocator* allocator;
};

extern "C" const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
}

extern "C" bool TESObjectREFR_GetEditorDead(void* apObject);
extern "C" const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* AIProcess_GetClothExtraDataCache(void* apProcess, void* apActor);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* apBase, void* apFunctor, uint32_t auiCapacity, uint32_t auiElementSize);

int lambda_918b3694_operator_call(ActorRangeContext* apContext, TESObjectREFR* arRef)
{
	Actor* pActor = nullptr;
	if (arRef->cFormType == 0x41)
		pActor = static_cast<Actor*>(arRef);

	TESObjectCELL* pParentCell = pActor->pParentCell;
	if (TESObjectREFR_GetEditorDead(pActor) && pParentCell != nullptr && pParentCell->cCellState == 8)
	{
		if (!pActor->IsDeleted() && !pActor->IsDisabled())
		{
			if (pActor->vftable->Get3D(pActor) != nullptr
				&& pActor->vftable->Get3D(pActor)->m_pkParent != nullptr)
			{
				AIProcess* pProcess = pActor->pCurrentProcess;
				if (pProcess != nullptr)
				{
					const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* pCache =
						AIProcess_GetClothExtraDataCache(pProcess, pActor);
					if (pCache != nullptr && pCache->size > 0)
					{
						BSTArray<ActorDistance, BSScrapArrayAllocator>* pList = apContext->pList;
						const uint32_t uiCapacity = pList->capacity;
						struct F2 { float x, y; } f;
						f.x = apContext->pPoint->x - pActor->Location.x;
						f.y = apContext->pPoint->y - pActor->Location.y;
						NiPoint3A delta;
						delta.x = f.x;
						delta.z = apContext->pPoint->z - pActor->Location.z;
						delta.y = f.y;
						float fDistanceSq = delta.SqrLength();

						ScrapAllocatorFunctor functor;
						functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
						functor.allocator = pList;
						uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(pList) + 0x18, &functor, uiCapacity, sizeof(ActorDistance));
						ActorDistance* pSlot = static_cast<ActorDistance*>(pList->data) + index;
						if (pSlot != nullptr)
						{
							pSlot->fDistanceSq = fDistanceSq;
							pSlot->pActor = pActor;
						}
					}
				}
			}
		}
	}

	return 1;
}
}   // namespace ns_lambda_918b3694_operator_call

// @f4 0x140f16020
namespace ns_BSTArray_ForEach_ProcessLists {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f16020
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor);
}   // namespace ns_BSTArray_ForEach_ProcessLists

// @f4 0x140f160e0
namespace ns_BSTArray_ForEach_ProcessLists_2 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f160e0
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor) const;
}   // namespace ns_BSTArray_ForEach_ProcessLists_2

// @f4 0x140f161a0
namespace ns_BSTArray_ForEach_PopMatchingEffectsFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual bool CanPop();                          // 53
    virtual bool MatchesTarget(const void* target); // 54
    virtual void Unk55();
    virtual void Pop();                             // 56
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace
{
    // Pops every effect that matches the functor's target.
    struct PopMatchingEffectsFunctor
    {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& entry)
        {
            BSTempEffect* effect = entry.m_pObject;
            if (effect && effect->CanPop() && effect->MatchesTarget(target))
            {
                effect->Pop();
            }
            return BSContainer::kContinue;
        }

        const void* target;
    };
}

class TempEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef NiPointer<BSTempEffect> value_type;

    struct const_iterator
    {
        const_iterator(const value_type* p) : ptr(p) {}
        const value_type& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }

        const value_type* ptr;
    };

    const_iterator begin() const
    {
        const value_type* first = 0;
        if (size)
            first = static_cast<const value_type*>(data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const value_type* last = 0;
        if (size)
            last = static_cast<const value_type*>(data) + size;
        return const_iterator(last);
    }

    BSContainer::ForEachResult BSTArray_ForEach_PopMatchingEffectsFunctor(PopMatchingEffectsFunctor& functor) const;
};
// Visits every effect in the array until the functor asks to stop.
BSContainer::ForEachResult TempEffectArray::BSTArray_ForEach_PopMatchingEffectsFunctor(PopMatchingEffectsFunctor& functor) const
{
    for (const NiPointer<BSTempEffect>& entry : *this)
    {
        if (functor(entry) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_PopMatchingEffectsFunctor

// @f4 0x140f16230
namespace ns_BSTArray_ForEach_PushMatchingEffectsFunctor {
// A temporary effect attached to the process lists.  src: PDB 1.10.155
struct BSTempEffect {
    void** vtable;  // +0x00
};

// The closure that pushes the effects matching one effect.  src: PDB 1.10.155
struct PushMatchingEffectsFunctor {
    BSTempEffect* pEffect;  // +0x00
};

// BSTArray<T, Allocator>: the allocator's block first, the element count second.
// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

typedef bool(__fastcall* IsActiveFn)(BSTempEffect*);
typedef bool(__fastcall* MatchesFn)(BSTempEffect*, BSTempEffect*);
typedef void(__fastcall* PushFn)(BSTempEffect*);

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::PushMatchingEffectsFunctor>
// src: PC_PDB_2019 0x140f16230
__int64 BSTArray_ForEach_PushMatchingEffectsFunctor(BSTArray<BSTempEffect*, BSTArrayHeapAllocator>* pArray,
                      PushMatchingEffectsFunctor* pFunctor)
{
    BSTempEffect** pBuffer = pArray->begin();
    BSTempEffect** pEnd = pArray->end();
    for (; pBuffer != pEnd; ++pBuffer) {
        BSTempEffect* pEffect = *pBuffer;
        if (pEffect != nullptr
            && ((IsActiveFn)pEffect->vtable[0x1a8 / 8])(pEffect)
            && ((MatchesFn)pEffect->vtable[0x1b0 / 8])(pEffect, pFunctor->pEffect)) {
            // The matching effect adds itself to the list the functor collects.
            BSTempEffect*& rPushedEffect = pEffect;
            ((PushFn)rPushedEffect->vtable[0x1b8 / 8])(rPushedEffect);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_PushMatchingEffectsFunctor

// @f4 0x140f162c0
namespace ns_BSTArray_ForEach_SuspendReferenceTempEffectFunctor {
// An object held by pointer in the array; the class is not identified yet.
class Unknown_Object {
public:
    virtual void Unk00();  // src: reasoned name
    virtual void Unk01();  // src: reasoned name
    virtual void Unk02();  // src: reasoned name
    virtual void Unk03();  // src: reasoned name
    virtual void Unk04();  // src: reasoned name
    virtual void Unk05();  // src: reasoned name
    virtual void Unk06();  // src: reasoned name
    virtual void Unk07();  // src: reasoned name
    virtual void Unk08();  // src: reasoned name
    virtual void Unk09();  // src: reasoned name
    virtual void Unk0A();  // src: reasoned name
    virtual void Unk0B();  // src: reasoned name
    virtual void Unk0C();  // src: reasoned name
    virtual void Unk0D();  // src: reasoned name
    virtual void Unk0E();  // src: reasoned name
    virtual void Unk0F();  // src: reasoned name
    virtual void Unk10();  // src: reasoned name
    virtual void Unk11();  // src: reasoned name
    virtual void Unk12();  // src: reasoned name
    virtual void Unk13();  // src: reasoned name
    virtual void Unk14();  // src: reasoned name
    virtual void Unk15();  // src: reasoned name
    virtual void Unk16();  // src: reasoned name
    virtual void Unk17();  // src: reasoned name
    virtual void Unk18();  // src: reasoned name
    virtual void Unk19();  // src: reasoned name
    virtual void Unk1A();  // src: reasoned name
    virtual void Unk1B();  // src: reasoned name
    virtual void Unk1C();  // src: reasoned name
    virtual void Unk1D();  // src: reasoned name
    virtual void Unk1E();  // src: reasoned name
    virtual void Unk1F();  // src: reasoned name
    virtual void Unk20();  // src: reasoned name
    virtual void Unk21();  // src: reasoned name
    virtual void Unk22();  // src: reasoned name
    virtual void Unk23();  // src: reasoned name
    virtual void Unk24();  // src: reasoned name
    virtual void Unk25();  // src: reasoned name
    virtual void Unk26();  // src: reasoned name
    virtual void Unk27();  // src: reasoned name
    virtual void Unk28();  // src: reasoned name
    virtual void Unk29();  // src: reasoned name
    virtual void Unk2A();  // src: reasoned name
    virtual void Unk2B();  // src: reasoned name
    virtual void Unk2C();  // src: reasoned name
    virtual void Unk2D();  // src: reasoned name
    virtual void Unk2E();  // src: reasoned name
    virtual int GetKind();  // src: reasoned name
    virtual void Unk30();  // src: reasoned name
    virtual void Unk31();  // src: reasoned name
    virtual void Unk32();  // src: reasoned name
    virtual void Unk33();  // src: reasoned name
    virtual void Unk34();  // src: reasoned name
    virtual void Unk35();  // src: reasoned name
    virtual void Unk36();  // src: reasoned name
    virtual void Unk37();  // src: reasoned name
    virtual void Unk38();  // src: reasoned name
    virtual void Unk39();  // src: reasoned name
    virtual void Unk3A();  // src: reasoned name
    virtual void Stop();  // src: reasoned name

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t ownerID;  // src: reasoned name
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}

    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last = 0;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

// Stops every object of kind 9 or 10 in the array whose owner matches.
int BSTArray_ForEach_SuspendReferenceTempEffectFunctor(BSTArray<Unknown_Object*, BSTArrayHeapAllocator>* objects, const uint32_t* ownerID)
{
    for (BSTArrayIterator<Unknown_Object*> it = objects->begin(), last = objects->end(); it != last; ++it) {
        Unknown_Object* object = *it;
        if (object && (object->GetKind() == 9 || object->GetKind() == 10) && object->ownerID == *ownerID) {
            object->Stop();
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_SuspendReferenceTempEffectFunctor

// @f4 0x140f16360
namespace ns_BSTArray_ForEach_lambda_3d53259c {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object returned by a temporary effect; its count sits at 0x08.  src: RTTI (NiRefObject)
class Unknown_Object {
public:
    virtual ~Unknown_Object();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

// A NiPointer<Unknown_Object>.
class Unknown_ObjectPtr {
public:
    Unknown_ObjectPtr(Unknown_Object* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    Unknown_Object* object;
};

// A temporary visual effect.  src: RTTI (BSTempEffect)
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual Unknown_Object* Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual int GetType();

    uint32_t refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    bool unk42;
};

// A NiPointer<BSTempEffect>.
class Unknown_EffectPtr {
public:
    BSTempEffect* operator->() const { return object; }

    BSTempEffect* object;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EffectPtr* item) : item(item) {}
    Unknown_EffectPtr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EffectPtr* item;
};

// A BSTArray<NiPointer<Unknown_Object>> on the heap allocator.
class Unknown_ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(Unknown_Object* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ObjectPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown_ObjectPtr*>(data) + index) Unknown_ObjectPtr(item);
        }
    }
};

// The lambda's capture: the array, by reference.
struct Unknown_Lambda {
    Unknown_ObjectArray* objects;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// A BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f16360
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        Unknown_EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_EffectPtr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EffectPtr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // BSTArray<NiPointer<BSTempEffect>>::ForEach<lambda>  src: PC_PDB_2019 0x140f16360
    Unknown_Result BSTArray_ForEach_lambda_3d53259c(const Unknown_Lambda& functor) const;
};

// Collects the objects of the effects of type 5 that have the flag at 0x42 set.
Unknown_Result Unknown_Array::BSTArray_ForEach_lambda_3d53259c(const Unknown_Lambda& functor) const
{
    for (auto& effect : *this) {
        if (effect->GetType() == 5 && effect->unk42) {
            Unknown_Object* object = effect->Unk2c();
            if (object) {
                functor.objects->Add(object);
            }
        }
    }
    return kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_3d53259c

// @f4 0x140f16500
namespace ns_ExtraInteraction_ForEach_lambda_4ce17ca0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_lambda_4ce17ca0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach_lambda_4ce17ca0(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_4ce17ca0(owner->part, argument);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_4ce17ca0

// @f4 0x140f16570
namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a {
struct CollisionObject;

struct CollisionObjectArray
{
    CollisionObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    CollisionObject** Begin() const { return !size ? 0 : entries; }
    CollisionObject** End() const { return !size ? 0 : entries + size; }
};

bool BSClothExtraData_HasWorld(CollisionObject* object);

enum VisitResult { Stop, Continue };

struct CollisionVisitor
{
    bool* found;

    VisitResult Visit(CollisionObject* object) const
    {
        if (object && BSClothExtraData_HasWorld(object))
            *found = true;
        return *found ? Stop : Continue;
    }
};

VisitResult BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a(const CollisionObjectArray* objects, const CollisionVisitor& visitor)
{
    CollisionObject** current = objects->Begin();
    CollisionObject** end = objects->End();
    VisitResult result = Continue;
    for (; current != end; ++current)
    {
        result = visitor.Visit(*current);
        if (result != Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSClothExtraData_BSTArrayHeapAllocator_ForEach_lambda_6a25d20a

// @f4 0x140f16620
namespace ns_BSTArray_ForEach_CountSavedTempEffectsVisitor {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual bool unknown168();
};

class Object
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_CountSavedTempEffectsVisitor(Object* object, uint32_t* count)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        if ((*current)->unknown168())
            ++*count;
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_CountSavedTempEffectsVisitor

// @f4 0x140f16680
namespace ns_BSTArray_ForEach_FinishLoadTempEffectVisitor {
struct Slot;
struct Effect;
struct Functor;

struct Slot
{
    Effect* m0; // +0x0
};

struct Effect
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual unsigned char vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50(void*);
};

struct Functor
{
    void* m0; // +0x0
};

struct Array
{
    Slot** data;       // +0x0
    uint32_t capacity; // +0x8
    uint32_t reserved; // +0xc
    uint32_t size;     // +0x10
    bool empty() const { return size == 0; }
    Slot** begin() const { return empty() ? 0 : data; }
    Slot** end() const { return empty() ? 0 : data + size; }
};

int BSTArray_ForEach_FinishLoadTempEffectVisitor(Array* apArg1, Functor* apArg2)
{
    Slot* begin = (Slot*)apArg1->begin();
    Slot* end = (Slot*)apArg1->end();
    if (begin != end)
    {
        do
        {
            if (begin->m0->vf45() != 0)
            {
                begin->m0->vf50(apArg2->m0);
            }
            begin = (Slot*)((uint8_t*)begin + 8);
        } while (begin != end);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_FinishLoadTempEffectVisitor

// @f4 0x140f166f0
namespace ns_BSTArray_ForEach_SaveTempEffectVisitor {
class BGSSaveGameBuffer {
public:
    void SaveDataEndian(const void* pData, unsigned int uiSize, unsigned int uiEndianSize, unsigned int uiFlags);
};

// BSTempEffect: only the virtual slots this function uses are named (0x168, 0x178, 0x180).
class BSTempEffect {
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E();
    virtual void Unk0F(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18();
    virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D();
    virtual void Unk1E(); virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22();
    virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Initialize();                         // 28
    virtual void Attach();                             // 29
    virtual void Detach();                             // 2A
    virtual bool Update(float fTime);                  // 2B
    virtual void* Get3D() const;                       // 2C
    virtual bool GetManagerHandlesSaveLoad() const;    // 2D (0x168)
    virtual bool GetClearWhenCellIsUnloaded() const;   // 2E
    virtual unsigned int GetType() const;              // 2F (0x178)
    virtual void SaveGame(BGSSaveGameBuffer* pBuffer); // 30 (0x180)
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;

    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return IsEmpty() ? 0 : (T*)this->data; }
    iterator end() { return IsEmpty() ? 0 : (T*)this->data + QSize(); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
    struct SaveTempEffectVisitor {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& spEffect)
        {
            if (spEffect->GetManagerHandlesSaveLoad()) {
                unsigned int uiType = spEffect->GetType();
                pBuffer->SaveDataEndian(&uiType, 4, 4, 0);
                spEffect->SaveGame(pBuffer);
            }
            return BSContainer::Continue;
        }

        BGSSaveGameBuffer* pBuffer;
    };
}

// src: PC_PDB_2019 0x140f166f0
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<SaveTempEffectVisitor>(SaveTempEffectVisitor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    iterator pIter = begin();
    iterator pEnd = end();
    for (; pIter != pEnd; ++pIter) {
        eResult = functor(*pIter);
        if (eResult == BSContainer::Stop) {
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_SaveTempEffectVisitor

// @f4 0x140f167a0
namespace ns_ProcessLists_ForEachGlobalEffect_lambda_3d53259c {
// The guarded body of the owner, immediately before its spin lock.
// src: reasoned name
struct LockedOwner {
    unsigned char unknown000[0xf8];
    unsigned char body[0x18];  // 0xf8
    BSSpinLock lock;           // 0x110
};

// Takes the lock.  src: traced callee
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
// Reloads the body from the new argument.  src: traced callee
extern "C" void BSTArray_ForEach_lambda_3d53259c(void* body, void* argument);

// Releases the lock, handing the owning-thread field to the last holder.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// Reloads the owner's body under its lock.  src: reasoned name
void ProcessLists_ForEachGlobalEffect_lambda_3d53259c(LockedOwner* self, void* argument)
{
    ScopedLock guard(&self->lock);
    BSTArray_ForEach_lambda_3d53259c(&self->body, argument);
}
}   // namespace ns_ProcessLists_ForEachGlobalEffect_lambda_3d53259c

// @f4 0x140f16a00
namespace ns_TESObjectREFR_ForEachInteraction_lambda_4ce17ca0 {
struct Registry;
struct RegistryEntry;

struct RecordOwner
{
    void* dispatch;
    void* recordManager;
    uint64_t recordFlags;
    Registry* registry;
};

struct RegistryKey
{
    uint64_t value;
};

extern uint32_t ExtraInteraction_Lock;
extern long ExtraInteraction_Lock_uiLockCount;

RecordOwner* TESObjectREFR_GetInteractionExtra(uint32_t ownerId);
void BSSpinLock_Lock(uint32_t* ownerThread, int32_t spinCount);
void BSTArray_ForEach_lambda_4ce17ca0(Registry** registry, const RegistryKey* key);

void TESObjectREFR_ForEachInteraction_lambda_4ce17ca0(uint32_t ownerId, RegistryKey key)
{
    RecordOwner* owner = TESObjectREFR_GetInteractionExtra(ownerId);
    if (owner)
    {
        BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
        BSTArray_ForEach_lambda_4ce17ca0(&owner->registry, &key);
        const long depth = ExtraInteraction_Lock_uiLockCount;
        const long remaining = depth - 1;
        if (remaining == 0)
        {
            ExtraInteraction_Lock = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&ExtraInteraction_Lock_uiLockCount, remaining, depth);
        }
        else
        {
            _InterlockedDecrement(&ExtraInteraction_Lock_uiLockCount);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInteraction_lambda_4ce17ca0

// @f4 0x140f16a70
namespace ns_ProcessLists_ForEachMagicTempEffect_FindTempEffectFunctor {
struct RecursiveLock
{
    volatile long ownerThread;
    volatile long depth;
};

void BSSpinLock_Lock(RecursiveLock* lock, uint32_t spins);

struct Record;

struct RecordList
{
    Record* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

void BSTArray_ForEach_ProcessLists_2(RecordList* list, const Record& record);

struct LockedRecords
{
    uint8_t recordState[0x118];
    RecordList records;
    RecursiveLock lock;
};

struct LockScope
{
    RecursiveLock* lock;

    void Enter(RecursiveLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            const long remaining = depth - 1;
            if (!remaining)
            {
                lock->ownerThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

void ProcessLists_ForEachMagicTempEffect_FindTempEffectFunctor(LockedRecords* owner, const Record& record)
{
    LockScope scope;
    scope.Enter(owner->lock);
    BSTArray_ForEach_ProcessLists_2(&owner->records, record);
    scope.Leave();
}
}   // namespace ns_ProcessLists_ForEachMagicTempEffect_FindTempEffectFunctor

// @f4 0x140f16c70
namespace ns_LoadedReferenceMap_ForEachRef_lambda_8375d86d {
struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct EntryVisitor;
struct EntryMap;

struct SynchronizedEntries
{
    ReadWriteLock lock;
    uint64_t version;

    EntryMap* Entries() { return reinterpret_cast<EntryMap*>(this + 1); }

    void LoadedReferenceMap_ForEachRef_lambda_8375d86d(EntryVisitor* visitor);
};

void BSTScatterTableBase_ForEachImpl_lambda_f4f4805a(EntryMap* entries, EntryVisitor* const& visitor);

void SynchronizedEntries::LoadedReferenceMap_ForEachRef_lambda_8375d86d(EntryVisitor* visitor)
{
    ReadScope scope;
    scope.Enter(lock);
    EntryVisitor* callback = visitor;
    BSTScatterTableBase_ForEachImpl_lambda_f4f4805a(Entries(), callback);
    scope.Leave();
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_8375d86d

// @f4 0x140f16cb0
namespace ns_LoadedReferenceMap_ForEachRef_lambda_918b3694 {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_d8eb4181(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_d8eb4181(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_918b3694

// @f4 0x140f16cf0
namespace ns_TESObjectCELL_ForEachReference_ChangeProcessLevelFunctor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int ChangeProcessLevelFunctor_operator_call(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int TESObjectCELL_ForEachReference_ChangeProcessLevelFunctor(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = ChangeProcessLevelFunctor_operator_call(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_ChangeProcessLevelFunctor

// @f4 0x140f16d90
namespace ns_TESObjectCELL_ForEachReference_ProcessActorsAnimationPoseFunctor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int ProcessActorsAnimationPoseFunctor_operator_call(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int TESObjectCELL_ForEachReference_ProcessActorsAnimationPoseFunctor(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = ProcessActorsAnimationPoseFunctor_operator_call(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_ProcessActorsAnimationPoseFunctor

// @f4 0x140f16e30
namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_ProcessLists {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESForm {
  virtual ~TESForm();
  char formData[0x18];
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
struct ActorHandle {
  unsigned value;
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &, Actor *&) throw();
extern Actor *pPlayer_2;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
};
struct ActorPredicate {
  virtual ~ActorPredicate();
  virtual bool accepts(Actor *) const throw();
};
struct CollectedActors;
struct RetainedActor {
  Actor *ptr;
};
// The collection consumes the retained argument on both success and failure.
extern unsigned int BSTArray_Add_NiPointer_Actor(CollectedActors *,
                                  RetainedActor *actor) throw();
struct ActorSearch {
  CollectedActors *output;
  const ActorPredicate *predicate;
  void consider(Actor *const &actor) const throw() {
    Actor *tested = actor;
    if (predicate->accepts(tested)) {
      RetainedActor owned;
      if (tested)
        _InterlockedIncrement(&tested->references);
      owned.ptr = actor;
      BSTArray_Add_NiPointer_Actor(output, &owned);
    }
  }
};
void ProcessLists_GetActorsWithinRangeOfPoint_ProcessLists(ProcessLists &lists, const NiPoint3 &center, float radius,
                   ActorSearch &search) {
  for (ActorHandle handle : lists.highActors) {
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, resolved);
    Actor *current = resolved;
    if (current) {
      float distance = (current->position - NiPoint3A(center)).lengthSquared();
      if (!(distance >= radius * radius) &&
          search.predicate->accepts(current)) {
        _InterlockedIncrement(&current->references);
        RetainedActor selected;
        current = resolved;
        selected.ptr = current;
        BSTArray_Add_NiPointer_Actor(search.output, &selected);
      }
      current->release();
    }
  }
  Actor *player = pPlayer_2;
  float distance = (player->position - NiPoint3A(center)).lengthSquared();
  if (!(distance >= radius * radius)) {
    ActorPtr selected(player);
    search.consider(selected.ptr);
  }
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_ProcessLists

// @f4 0x140f17050
namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_NiPoint3_float_GetActorsbyPtrFunctor_BSScrapArrayAllocator {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESForm {
  virtual ~TESForm();
  char formData[0x18];
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
struct ActorHandle {
  unsigned value;
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &, Actor *&) throw();
extern Actor *pPlayer_2;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
struct BSScrapArrayAllocator {
  void* scrapHeap;
  ActorPtr* data;
  unsigned capacity;
};
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, void*, unsigned, unsigned) throw();
struct ScrapFunctor {
  const void* const* vtable;
  BSScrapArrayAllocator* allocator;
};
template<class Allocator>
struct CollectedActors : Allocator {
  BSTArrayBase arrayBase;
  ActorPtr* appendSlot() {
    ScrapFunctor functor = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this };
    unsigned index = BSTArrayBase_AddUninitialized(&arrayBase, &functor, this->capacity, sizeof(ActorPtr));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index == unsigned(-1) ? 0 : &this->data[index];
  }
};
namespace {
template<class Allocator>
struct GetActorsbyPtrFunctor {
  CollectedActors<Allocator>& output;
};
}
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
  template<class Visitor> void GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius, Visitor& aVisitor) const;
};
template<>
// src: PC_PDB_2019 0x140f17050
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius,
                      GetActorsbyPtrFunctor<BSScrapArrayAllocator>& aVisitor) const {
  for (ActorHandle hactor : highActors) {
    Actor* spotherActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hactor, spotherActor);
    Actor* current = spotherActor;
    if (current) {
      const NiPoint3A delta = current->position - NiPoint3A(arCenter);
      const float xSquared = delta.x * delta.x;
      float distance = xSquared + delta.y * delta.y + delta.z * delta.z;
      if (!(distance >= afRadius * afRadius)) {
        ActorPtr* slot = aVisitor.output.appendSlot();
        if (slot) {
          new (slot) ActorPtr(current);
          current = spotherActor;
          slot->ptr = current;
        }
      }
      current->release();
    }
  }
  Actor* player = pPlayer_2;
  float distance = (player->position - NiPoint3A(arCenter)).lengthSquared();
  if (!(distance >= afRadius * afRadius)) {
    ActorPtr selected(player);
    ActorPtr* slot = aVisitor.output.appendSlot();
    if (slot) {
      new (slot) ActorPtr(selected.ptr);
      slot->ptr = selected.ptr;
    }
  }
}
}   // namespace ns_ProcessLists_GetActorsWithinRangeOfPoint_NiPoint3_float_GetActorsbyPtrFunctor_BSScrapArrayAllocator

// @f4 0x140f17820
namespace ns_IsInArray_ProcessLists {
// A flat table of pointers with its element count at +0x18.  src: reasoned name
struct PointerTable {
    uint8_t pad00[0x08];   // +0x00
    void** items;          // +0x08
    uint8_t pad10[0x08];   // +0x10
    uint32_t count;        // +0x18
};

// Reports whether the table holds an entry equal to *key.  src: reasoned name
bool PointerTable_Contains(PointerTable* self, void** key)
{
    uint32_t count = self->count;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (self->items[i] == *key)
            index = i;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_ProcessLists

// @f4 0x140f17880
namespace ns_IsInArray_ProcessLists_2 {
// Fixed-size pointer table with an inline element count.
struct SearchTable {
    void* unk00;
    const void** entries;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
};

// Returns whether the table holds the given value.
bool SearchTableContains(const SearchTable* table, const void* value)  // src: reasoned name
{
    int found = -1;
    uint32_t i;
    for (i = 0; i < table->count && found == -1; ++i) {
        if (table->entries[i] == *reinterpret_cast<const void* const*>(value)) {
            found = static_cast<int>(i);
        }
    }
    return found != -1;
}
}   // namespace ns_IsInArray_ProcessLists_2

// @f4 0x140f178e0
namespace ns_QuickSort_BSTTuple_Actor_float_lambda_0877561c_BSScrapArrayAllocator {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_ProcessLists(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_ProcessLists(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BSTTuple_Actor_float_lambda_0877561c_BSScrapArrayAllocator(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_ProcessLists(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_ProcessLists(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_ProcessLists(list, context, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BSTTuple_Actor_float_lambda_0877561c_BSScrapArrayAllocator

// @f4 0x140f17960
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_bd804c1c_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_bd804c1c_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_bd804c1c

// @f4 0x140f17a70
namespace ns_BSScrapArray_BSTTuple_Actor_float_ctor_u_int {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<Actor*,float>>: a BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>.
class BSTTupleActorFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorFloatScrapArray* BSTTupleActorFloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,float>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_float_ctor_u_int

// @f4 0x140f17ae0
namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<Actor*,bhkNPCollisionObject*>>: a BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>.
class BSTTupleActorBhkNPCollisionObjectScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorBhkNPCollisionObjectScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorBhkNPCollisionObjectScrapArray* BSTTupleActorBhkNPCollisionObjectScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_bhkNPCollisionObject_ctor

// @f4 0x140f17bd0
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_ctor_u_int {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>
class BSTTupleActorFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorFloatScrapBSTArray* BSTTupleActorFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,float>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_ctor_u_int

// @f4 0x140f17c40
namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
class BSTTupleActorBhkNPCollisionObjectScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorBhkNPCollisionObjectScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorBhkNPCollisionObjectScrapBSTArray* BSTTupleActorBhkNPCollisionObjectScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_bhkNPCollisionObject_BSScrapArrayAllocator_ctor

// @f4 0x140f17cb0
namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_ctor {
// One element of the array: two words.  src: reasoned name
struct ArrayEntry
{
    void* key;
    void* value;
};

// BSTArray<ArrayEntry, BSTArrayHeapAllocator>
struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for capacity elements.
EntryArray* BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_ctor(EntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(ArrayEntry));
    return array;
}
}   // namespace ns_BSTArray_ProcessListJobs_ActorProcessData_BSTArrayHeapAllocator_ctor

// @f4 0x140f17d10
namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_ProcessListJobs_MFJobData_BSTArrayHeapAllocator_ctor

// @f4 0x140f17d70
namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PackageLocationsAwaitingPaths_BSTArrayHeapAllocator_ctor

// @f4 0x140f17d90
namespace ns_BSTArray_ctor_ProcessLists {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ProcessLists(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ProcessLists

// @f4 0x140f17e70
namespace ns_BSTObjectArena_ctor_ProcessLists {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_ProcessLists(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_ProcessLists
