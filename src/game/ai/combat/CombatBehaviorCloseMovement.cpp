// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <type_traits>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1410f71a0
namespace ns_lambda_3763db3e_ctor_CombatBehaviorCloseMovement {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorCloseMovement(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorCloseMovement

// @f4 0x1410f71c0
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorCloseMovement {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorCloseMovement(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorCloseMovement(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorCloseMovement

// @f4 0x1410f7200
namespace ns_lambda_3917b636_ctor_CombatBehaviorCloseMovement {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_CombatBehaviorCloseMovement(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorCloseMovement

// @f4 0x1410f7210
namespace ns_lambda_3917b636_operator_call_CombatBehaviorCloseMovement {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatBehaviorCloseMovement(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorCloseMovement

// @f4 0x1410f7260
namespace ns_lambda_4b841932_operator_call_CombatBehaviorCloseMovement {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatBehaviorCloseMovement(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorCloseMovement

// @f4 0x1410f72b0
namespace ns_CombatBehaviorContextCloseMovement_ctor {
// Called by the game's shared object-initialisation helper.
void CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement(void* object);

struct Object {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
};

// Initialises a game object: runs the shared setup routine, then clears
// the two leading pointer-sized fields and returns the object.
Object* CombatBehaviorContextCloseMovement_ctor(Object* self) {
    CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement(self);
    self->field00 = 0;
    self->field08 = 0;
    return self;
}
}   // namespace ns_CombatBehaviorContextCloseMovement_ctor

// @f4 0x1410f72e0
namespace ns_CombatBehaviorContextCloseMovement_dtor {
struct RefObj
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct FieldHandler
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);
    char pad08[0x8];
    uint32_t offset;
};

struct HandlerList
{
    FieldHandler** data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

HandlerList* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Holder
{
    RefObj* first;
    RefObj* second;
};

void CombatBehaviorContextCloseMovement_dtor(Holder* self)
{
    RefObj* b = self->second;
    if (b && AtomicDecrement(&b->refCount) == 0) b->DeleteThis();
    RefObj* a = self->first;
    if (a && AtomicDecrement(&a->refCount) == 0) a->DeleteThis();
    HandlerList* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler* handler = handlers->data[i];
            handler->Apply((char*)self + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextCloseMovement_dtor

// @f4 0x1410f7360
namespace ns_CombatBehaviorContextCloseMovement_Enter {
struct TimerSource;
struct RuntimeManager
{
    std::aligned_storage<0x68, 8>::type managerData;
    TimerSource* source;

    TimerSource* GetSource() const { return source; }
};

struct RuntimeContext
{
    std::aligned_storage<0x158, 8>::type contextData;
    RuntimeManager* manager;
};

extern __declspec(thread) RuntimeContext* CombatBehaviorController_pCurrentThread;

struct TimedTask
{
    virtual void Unknown0();
    virtual void DeleteThis();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Advance();

    long referenceCount;
    uint32_t unknown0c;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uint32_t unknown30;
    uint32_t flags;
    float startedAt;
    float interval;
    uintptr_t unknown40;

    bool IsReady(float time) const
    {
        return time - startedAt >= interval &&
            (static_cast<uint8_t>(~(flags >> 1)) & 1);
    }
};

struct TaskPointer
{
    TimedTask* task;

    void Reset(TimedTask* replacement)
    {
        TimedTask* previous = task;
        if (previous != replacement)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->referenceCount);
            task = replacement;
            if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
                previous->DeleteThis();
        }
    }
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern float AITimer_fTimer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TimedTask* CombatTrackTargetAimController_ctor(void* memory, TimerSource* source, uint32_t mode, float interval, bool enabled);

void CombatBehaviorContextCloseMovement_Enter(TaskPointer* pointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TimedTask), 0, false);
    TimedTask* task = memory ? CombatTrackTargetAimController_ctor(memory, CombatBehaviorController_pCurrentThread->manager->GetSource(),
                                           2, FLT_MAX, true) : 0;
    pointer->Reset(task);

    TimedTask* active = pointer->task;
    if (active->IsReady(AITimer_fTimer))
        active->Advance();
}
}   // namespace ns_CombatBehaviorContextCloseMovement_Enter

// @f4 0x1410f7b10
namespace ns_CombatBehaviorContextCloseMovement_SaveGame {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorCloseMovement();
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(unsigned __int64, unsigned __int64);

void CombatBehaviorContextCloseMovement_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatStaticBlackboard_SaveGame_CombatBehaviorCloseMovement();
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(auiArg1, apThis->u0);
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(auiArg1, apThis->u8);
}
}   // namespace ns_CombatBehaviorContextCloseMovement_SaveGame

// @f4 0x1410f7b50
namespace ns_CombatBehaviorContextCloseMovement_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocation)
class CombatTargetLocation : public CombatObject {
};

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase {
};

// The static blackboard data of a behavior context.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// A blackboard of static members.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 CombatBehaviorStaticBlackboard
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// The base of a behavior context.  src: PC_PDB_2019 CombatBehaviorContext
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// The context of the close-movement behaviors.  src: PC_PDB_2019 CombatBehaviorContextCloseMovement
class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

// Reads the blackboard, the aim controller and the target location from a save game.  src: PC_PDB_2019 0x1410f7b50
void CombatBehaviorContextCloseMovement::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextCloseMovement>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatTrackTargetAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spTargetLocation = static_cast<CombatTargetLocation*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace ns_CombatBehaviorContextCloseMovement_LoadGame

// @f4 0x1410f8180
namespace ns_CombatBehaviorAdvance_Update {
class Actor;
class TESForm;
class CombatTargetLocation : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* operator->() const { return ptr; }
};
class BSPathingLocation {
public:
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class BGSWorldLocation {
public:
    BGSWorldLocation(const BSPathingLocation&);
    NiPoint3 Point;
    TESForm* pSpace;
};
class CombatState {
public:
    void ModifyUnreachableTargetDistance(Actor*, const BGSWorldLocation&, float, bool);
};
class CombatController {
public:
    char controllerData[0x48];
    CombatState* pCombatState;
};
class CombatBehaviorController {
public:
    char behaviorData[0x68];
    CombatController* pCombatController;
};
class CombatBehaviorContextCloseMovement {
public:
    void* spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
    bool CheckShouldStop(float);
};
class CombatBehaviorTreeNode;
struct CombatBehaviorThread {
    struct StackFrame {
        const CombatBehaviorTreeNode* node;
        unsigned offset;
    };
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned uiStackIndex;
        CombatBehaviorContextCloseMovement* GetObject() const {
            return reinterpret_cast<CombatBehaviorContextCloseMovement*>(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].offset);
        }
    };
    struct { char* pBuffer; unsigned uiBufferSize, uiSize; } Stack;
    struct FrameArray {
        unsigned uiCapacity : 31;
        unsigned bLocal : 1;
        union { StackFrame local[16]; StackFrame* heap; };
        unsigned uiSize;
        const StackFrame& operator[](unsigned index) const { return (bLocal ? local : heap)[index]; }
    } StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    char executionState[0x20];
    CombatBehaviorController* pController;
    ObjectPtr GetContext() const { return ContextPtr; }
    void SetFailed(bool);
    void Ascend();
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
class CombatObjectBase {
public:
    static unsigned GenerateClassType(const char*);
};
extern const char string_951[]; // CombatApproachTargetPathController
extern unsigned CombatApproachTargetPathController_GetClassType_uiclassType;
extern unsigned CombatApproachTargetPathController_GetClassType_local_static_guard;
class CombatPathController {};
class CombatApproachTargetPathController : public CombatPathController {
public:
    char controllerData[0x34];
    unsigned Flags;
    static unsigned GetClassType() {
        if (!(CombatApproachTargetPathController_GetClassType_local_static_guard & 1)) {
            CombatApproachTargetPathController_GetClassType_local_static_guard |= 1;
            CombatApproachTargetPathController_GetClassType_uiclassType = CombatObjectBase::GenerateClassType(string_951);
        }
        return CombatApproachTargetPathController_GetClassType_uiclassType;
    }
};
struct BSPathingRequest {
    char startData[0x48];
    struct { NiPoint3 TargetPoint; float fTargetAngleTolerance; BSPathingLocation Location; } Goal;
};
class CombatPath : public NiRefObject {
public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer*) const;
    virtual void LoadGame(class BGSLoadGameBuffer*);
    virtual void Update();
    const BSPathingRequest* GetRequest() const {
        struct VTable {
            void* precedingMethods[17];
            const BSPathingRequest* (*GetRequest)(const CombatPath*);
        };
        return (*reinterpret_cast<const VTable* const*>(this))->GetRequest(this);
    }
    CombatPathController* GetPathController(unsigned) const;
    void Stop();
    unsigned hActor;
    unsigned eState, eLastState;
    bool IsMoving() const { return eState >= 1 && eState <= 4; }
};
class CombatTargetLocationSearch {
public:
    char searchData[0x60];
    float fDistance, fActorSize;
    unsigned eState;
};
class CombatTargetLocationSearchResult {
public:
    bool GetResult(NiPointer<CombatTargetLocation>&);
};
class CombatBehavior {
protected:
    bool CheckTargetChanged();
};
class CombatBehaviorAdvance : public CombatBehavior {
public:
    NiPointer<CombatPath> spPath;
    void* spAimController;
    CombatTargetLocationSearch* spTargetLocationSearch;
    CombatTargetLocationSearchResult* spTargetLocationSearchResult;
    void Update() throw();
};

// src: PC_PDB_2019 0x1410f8180
void CombatBehaviorAdvance::Update() throw()
{
    spPath->Update();
    NiPointer<CombatTargetLocation> sptargetLocation;
    if ((spPath->eLastState == 1 || spPath->eLastState == 7) &&
        spPath->eState != 1 && spPath->eState != 3 && spPath->eState != 7 && spPath->eState != 9 &&
        spTargetLocationSearchResult->GetResult(sptargetLocation)) {
        CombatTargetLocation* next = sptargetLocation.ptr;
        NiPointer<CombatTargetLocation>& target = CombatBehaviorController_pCurrentThread->GetContext().GetObject()->spTargetLocation;
        CombatTargetLocation* old = target.ptr;
        if (old != next) {
            if (next) next->IncRefCount();
            target.ptr = next;
            if (old) old->DecRefCount();
        }
    }
    CombatPath* path = spPath.ptr;
    if (path->IsMoving()) {
        CombatApproachTargetPathController* controller = static_cast<CombatApproachTargetPathController*>(
            path->GetPathController(CombatApproachTargetPathController::GetClassType()));
        if (controller->Flags & 1) {
            float distance = spTargetLocationSearch->fDistance;
            if (CombatBehaviorController_pCurrentThread->GetContext().GetObject()->CheckShouldStop(distance))
                spPath->Stop();
        }
    }
    if (spPath->eState == 6) {
        if (spTargetLocationSearch->eState != 2) {
            BGSWorldLocation location(spPath->GetRequest()->Goal.Location);
            CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->ModifyUnreachableTargetDistance(
                0, location, spTargetLocationSearch->fDistance, true);
        }
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    } else if (!spPath->IsMoving() || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorAdvance_Update

// @f4 0x1410f83e0
namespace ns_CombatBehaviorAdvance_Exit {
// The thread-local system pointer at TLS offset 0x8f0.  src: reasoned name
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

// The indexed table the system owns.  src: reasoned name
struct Inner {
    uint8_t* m_pBase;     // +0x00
    uint8_t m_pad008[8];
    uint32_t m_uFlags;    // +0x10 (bit 31: inline data)
    uint32_t m_pad014;
    uint8_t* m_pData;     // +0x18 (or the inline buffer)
};

// The per-thread system object.  src: reasoned name
struct Sys {
    uint8_t m_pad000[0x128];
    Inner* m_pInner;              // +0x128
    volatile uint64_t m_uIndex;   // +0x130
};

// The object whose flag is cleared.  src: reasoned name
struct Obj {
    uint8_t m_pad000[0x34];
    uint32_t m_uFlags34;   // +0x34
};

class CombatBehaviorAdvance {
public:
    void Exit();
};

// Clears the "in use" flag of the current combat path object.
void CombatBehaviorAdvance::Exit()
{
    Sys* p = (Sys*)CombatBehaviorController_pCurrentThread;
    Inner* a = p->m_pInner;
    uint32_t idx = (uint32_t)p->m_uIndex;
    char* data = (a->m_uFlags & 0x80000000) ? (char*)a + 0x18 : (char*)a->m_pData;
    uint32_t handle = *(uint32_t*)(data + (size_t)idx * 16 + 8);
    uint8_t* base = *(uint8_t**)a;
    Obj* obj = *(Obj**)(base + handle);
    obj->m_uFlags34 &= ~2u;
}
}   // namespace ns_CombatBehaviorAdvance_Exit

// @f4 0x1410f8440
namespace ns_CombatBehaviorAdvance_SaveGame {
// Callee at 0x14108bbf0: feeds one tagged value into the object in rcx.
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* collector, void* value);

// A holder of four tagged values that are reported together.
struct ValueQuad {
    void* first;
    void* second;
    void* third;
    void* fourth;
};

// Visit all four values held by this quad with the given collector.
void CombatBehaviorAdvance_SaveGame(ValueQuad* self, void* collector)
{
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(collector, self->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(collector, self->second);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(collector, self->third);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(collector, self->fourth);
}
}   // namespace ns_CombatBehaviorAdvance_SaveGame

// @f4 0x1410f8490
namespace ns_CombatBehaviorAdvance_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearchResult)
class CombatTargetLocationSearchResult : public CombatObject {
};

// src: PC_PDB_2019 (CombatBehaviorContextCloseMovement)
class CombatBehaviorContextCloseMovement;

// The action base of a behavior with a close-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// Moves toward the target.  src: PC_PDB_2019 CombatBehaviorAdvance
class CombatBehaviorAdvance : public CombatBehaviorContextAction<CombatBehaviorContextCloseMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;
};

// Reads the path, the aim controller and the target location search from a save game.  src: PC_PDB_2019 0x1410f8490
void CombatBehaviorAdvance::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatTrackTargetAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spTargetLocationSearch = static_cast<CombatTargetLocationSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spTargetLocationSearchResult = static_cast<CombatTargetLocationSearchResult*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace ns_CombatBehaviorAdvance_LoadGame

// @f4 0x1410f8c40
namespace ns_CombatBehaviorSurround_Update {
struct ScrapStack;

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend_void(ScrapStack* stack);

class UnknownObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t type;   // 14
    bool IsRanged() const { return type >= 1 && type <= 4; }
};

struct UnknownHolder
{
    UnknownObject* object;   // 00
};

bool CombatBehavior_CheckTargetChanged(UnknownHolder* holder);

void CombatBehaviorSurround_Update(UnknownHolder* holder)
{
    holder->object->Unk05();
    if (holder->object->type == 6)
    {
        ScrapStack* stack = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend_void(stack);
    }
    else if (!holder->object->IsRanged() || CombatBehavior_CheckTargetChanged(holder))
    {
        CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorSurround_Update

// @f4 0x1410f8ce0
namespace ns_CombatBehaviorSurround_SaveGame {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(unsigned __int64, unsigned __int64);

void CombatBehaviorSurround_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(auiArg1, apThis->u0);
}
}   // namespace ns_CombatBehaviorSurround_SaveGame

// @f4 0x1410f8d00
namespace ns_CombatBehaviorSurround_LoadGame {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* CombatObjectT_Load_CombatObject(void* source);

void CombatBehaviorSurround_LoadGame(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = CombatObjectT_Load_CombatObject(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace ns_CombatBehaviorSurround_LoadGame

// @f4 0x1410f9550
namespace ns_CombatBehaviorFallback_SaveGame {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorFallback_SaveGame(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AITimer_SaveGame(p + 8, arg);
    AITimer_SaveGame(p + 0x10, arg);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg, *reinterpret_cast<void**>(p));
}
}   // namespace ns_CombatBehaviorFallback_SaveGame

// @f4 0x1410f9590
namespace ns_CombatBehaviorFallback_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load_CombatObject(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and members at +8 and +0x10; CombatBehaviorFallback_LoadGame sets the members, then the pointer,
// from one source.
struct PointerAndMembers
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_first;    // 08
	Member08               m_second;   // 10

	void CombatBehaviorFallback_LoadGame(void* a_source);
};

void PointerAndMembers::CombatBehaviorFallback_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_first, a_source);
	AITimer_LoadGame(&m_second, a_source);
	NiRefObject* object = CombatObjectT_Load_CombatObject(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_CombatBehaviorFallback_LoadGame

// @f4 0x1410f9c20
namespace ns_CombatBehaviorFallbackToRanged_SaveGame {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void*, void*);

void CombatBehaviorFallbackToRanged_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace ns_CombatBehaviorFallbackToRanged_SaveGame

// @f4 0x1410f9c60
namespace ns_CombatBehaviorFallbackToRanged_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load_CombatObject(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorFallbackToRanged_LoadGame.
struct PointerAndMember
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorFallbackToRanged_LoadGame(void* a_source);
};

void PointerAndMember::CombatBehaviorFallbackToRanged_LoadGame(void* a_source)
{
	NiRefObject* object = CombatObjectT_Load_CombatObject(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&m_member, a_source);
}
}   // namespace ns_CombatBehaviorFallbackToRanged_LoadGame

// @f4 0x1410fa670
namespace ns_CombatBehaviorCircle_SaveGame {
extern "C" {
    void AITimer_SaveGame(void* param);
    void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* param1, void* param2);
}

void CombatBehaviorCircle_SaveGame(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    AITimer_SaveGame((uint8_t*)param_rcx + 0x8);

    void* arg_rdx = *(void**)((uint8_t*)param_rbx);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(param_rdi, arg_rdx);
}
}   // namespace ns_CombatBehaviorCircle_SaveGame

// @f4 0x1410fa6b0
namespace ns_CombatBehaviorCircle_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load_CombatObject(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8; CombatBehaviorCircle_LoadGame sets the member, then the pointer, from one source.
struct PointerAndMember
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorCircle_LoadGame(void* a_source);
};

void PointerAndMember::CombatBehaviorCircle_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_member, a_source);
	NiRefObject* object = CombatObjectT_Load_CombatObject(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_CombatBehaviorCircle_LoadGame

// @f4 0x1410fad60
namespace ns_CombatBehaviorBackoff_SaveGame {
extern "C" {
    void AITimer_SaveGame(void* param);
    void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* param1, void* param2);
}

void CombatBehaviorBackoff_SaveGame(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    AITimer_SaveGame((uint8_t*)param_rcx + 0x8);

    void* arg_rdx = *(void**)((uint8_t*)param_rbx);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(param_rdi, arg_rdx);
}
}   // namespace ns_CombatBehaviorBackoff_SaveGame

// @f4 0x1410fada0
namespace ns_CombatBehaviorBackoff_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load_CombatObject(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8; CombatBehaviorBackoff_LoadGame sets the member, then the pointer, from one source.
struct PointerAndMember
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorBackoff_LoadGame(void* a_source);
};

void PointerAndMember::CombatBehaviorBackoff_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_member, a_source);
	NiRefObject* object = CombatObjectT_Load_CombatObject(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_CombatBehaviorBackoff_LoadGame

// @f4 0x1410fb200
namespace ns_CombatBehaviorCircleDistant_Update {
struct CombatContext;
struct CombatProcedure
{
    virtual void Initialize();
    virtual void Start();
    virtual void Stop();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update();

    uint32_t procedureId;
    uint32_t flags;
    uint32_t elapsedTime;
    uint32_t status;
};

struct CombatTask
{
    CombatProcedure* procedure;
};

extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;
bool CombatBehavior_CheckTargetChanged(CombatTask* task);
void CombatBehaviorThread_SetFailed(CombatContext* context, bool reset);
void CombatBehaviorThread_Ascend_void(CombatContext* context);

void CombatBehaviorCircleDistant_Update(CombatTask* task)
{
    const uint32_t finished = 6;
    task->procedure->Update();
    if (!memcmp(&task->procedure->status, &finished, sizeof(finished)))
    {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        return CombatBehaviorThread_Ascend_void(context);
    }

    if (task->procedure->status - 1 > 3 || CombatBehavior_CheckTargetChanged(task))
        return CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorCircleDistant_Update

// @f4 0x1410fb2c0
namespace ns_CombatBehaviorCircleDistant_LoadGame {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release)
struct Res {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder {
    Res* ptr;   // +0x00
};

extern "C" Res* CombatObjectT_Load_CombatObject(Res*);

void CombatBehaviorCircleDistant_LoadGame(Holder* self, Res* p)
{
    Res* np = CombatObjectT_Load_CombatObject(p);
    Res* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace ns_CombatBehaviorCircleDistant_LoadGame

// @f4 0x1410fb350
namespace ns_lambda_0043fb21_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_0043fb21_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_0043fb21_operator_call

// @f4 0x1410fb3c0
namespace ns_lambda_e4f36d39_operator_call {
struct Condition
{
    uint16_t operation;
    uint8_t valueType;
    uint8_t flags;
};

typedef uint8_t (*ConditionTest)(const Condition* condition, const Condition* operand);
extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionVisitor
{
    const Condition* operand;
    uint32_t lambda_e4f36d39_operator_call(const Condition* condition);
};

uint32_t ConditionVisitor::lambda_e4f36d39_operator_call(const Condition* condition)
{
    if (!(condition->flags & 0x80))
    {
        const Condition* input = operand;
        const uint8_t result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->valueType][input->valueType](condition, input);
        if (result == (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace ns_lambda_e4f36d39_operator_call

// @f4 0x1410fb430
namespace ns_lambda_1a8ca760_operator_call {
struct Value
{
    char pad00[2];
    uint8_t type;       // 0x02
    uint8_t flags;      // 0x03: bit 7 = comparable, bit 0 = result to match
};

typedef bool (*CompareFn)(Value* a, Value* b);

extern CompareFn** CombatMathUtilities_pCheckIntersectionFunctionArray;     // [type of a][type of b]

int lambda_1a8ca760_operator_call(Value** other, Value* value)
{
    if (value->flags & 0x80)
    {
        Value* second = *other;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[value->type][second->type](value, second);
        if (result != (bool)(value->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace ns_lambda_1a8ca760_operator_call

// @f4 0x1410fc670
namespace ns_lambda_f68005b3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f68005b3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f68005b3_operator_call

// @f4 0x1410fc6f0
namespace ns_lambda_a1fda9f2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a1fda9f2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a1fda9f2_operator_call

// @f4 0x1410fc780
namespace ns_lambda_edc3d35b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_edc3d35b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_edc3d35b_operator_call

// @f4 0x1410fc7a0
namespace ns_lambda_edc3d35b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_edc3d35b_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_edc3d35b_helper_func_cdecl

// @f4 0x1410fc7f0
namespace ns_lambda_029f9067_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_029f9067_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_029f9067_operator_call

// @f4 0x1410fc840
namespace ns_lambda_029f9067_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_029f9067_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_029f9067_helper_func_cdecl

// @f4 0x1410fc8e0
namespace ns_lambda_241d80b5_operator_call {
struct Reference_140853bf0;

struct Object {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410fc8e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object handleRef;
};

struct PathSource {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    Reference_1410fc8e0* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, Reference_1410fc8e0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3((Reference_140853bf0*)reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410fc8e0
int lambda_241d80b5_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1410fc8e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace ns_lambda_241d80b5_operator_call

// @f4 0x1410fc9b0
namespace ns_lambda_84e43f44_operator_call {
struct Reference_140853bf0;

struct Object {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410fc9b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object handleRef;
};

struct PathSource {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    Reference_1410fc9b0* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, Reference_1410fc9b0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3((Reference_140853bf0*)reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410fc9b0
int lambda_84e43f44_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1410fc9b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace ns_lambda_84e43f44_operator_call

// @f4 0x1410fcaf0
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorCloseMovement {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410fcaf0
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCloseMovement>()->*Expression.Function)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorCloseMovement

// @f4 0x1410fcb50
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorCloseMovement {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410fcb50
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCloseMovement>()->*Function)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorCloseMovement

// @f4 0x1410fcc50
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorCloseMovement {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// A temporary BSFixedString: constructed by BSFixedString_ctor_char (BSFixedString(const char*), which returns the string),
// destroyed by BSFixedString_dtor.
class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();

    const char* data;
};

BSFixedString_dtor_* BSFixedString_ctor_char(BSFixedString_dtor_* self, const char* string) throw();

// A stored BSFixedString; its assignment is BSFixedString_operator_assign_BSFixedString_2.
class StoredName_BSFixedString_operator_assign_BSFixedString_2
{
public:
    StoredName_BSFixedString_operator_assign_BSFixedString_2& operator=(const BSFixedString_dtor_& other) throw();

    const char* data;
};

struct Node
{
    char pad00[8];
    StoredName_BSFixedString_operator_assign_BSFixedString_2 name;      // 0x08
};

struct Context;
struct Owner;

Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorCloseMovement(Context* context, bool flag) throw();
void CombatBehaviorTreeNode_AddChild(Node* node, Owner* owner) throw();

// The registration entry for a named node; its constructor is CombatBehaviorTree_AddNode.
class NodeEntry_CombatBehaviorTree_AddNode
{
public:
    NodeEntry_CombatBehaviorTree_AddNode(const char* name, Owner* owner);

    void* data[2];
};

NodeEntry_CombatBehaviorTree_AddNode CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorCloseMovement(const char* name, Context* context, Owner* owner)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorCloseMovement(context, true);
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), "ConditionalNode - %s", name);
    {
        BSFixedString_dtor_ tmp;
        node->name = *BSFixedString_ctor_char(&tmp, label);
    }
    CombatBehaviorTreeNode_AddChild(node, owner);
    return NodeEntry_CombatBehaviorTree_AddNode(name, owner);
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorCloseMovement

// @f4 0x1410fcd00
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorCloseMovement {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorCloseMovement(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorCloseMovement(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorCloseMovement(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorCloseMovement

// @f4 0x1410fcd20
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorCloseMovement {
struct BehaviorNode;
struct InternedString
{
    const char* text;
};

struct CombatBehaviorContextCloseMovement {};
typedef bool (CombatBehaviorContextCloseMovement::*MovementPredicate)() const;

struct BehaviorVariable
{
    uint64_t type;
    InternedString name;
};

struct BehaviorValueNode
{
    const void* dispatch;
    InternedString name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    BehaviorVariable* variable;
    MovementPredicate predicate;
};

struct BehaviorBuilder;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const char CombatBehaviorTreeValueNodeT_vftable_13;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(BehaviorValueNode* node);
InternedString* BSFixedString_ctor_char(InternedString* name, const char* text);
void BSFixedString_operator_assign_BSFixedString_2(InternedString* destination, const InternedString* source);
void BSFixedString_dtor(InternedString* name);
int BSsprintf_char_u_int64_char(char* buffer, size_t capacity, const char* format, ...);
void CombatBehaviorTree_AddNode(BehaviorBuilder* builder, const char* name, BehaviorValueNode* node);

inline BehaviorValueNode* AllocateValueNode()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<BehaviorValueNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BehaviorValueNode), 0, false));
}

inline BehaviorValueNode* ConstructValueNode(BehaviorValueNode* node,
                                            const MovementPredicate* predicate,
                                            BehaviorVariable* variable)
{
    CombatBehaviorTreeNode_ctor(node);
    node->variable = variable;
    node->dispatch = &CombatBehaviorTreeValueNodeT_vftable_13;
    node->predicate = *predicate;
    return node;
}

BehaviorBuilder* CombatBehaviorTree_AddValueNodeT_CombatBehaviorCloseMovement(BehaviorBuilder* builder, const char* name,
                              const MovementPredicate* predicate, BehaviorVariable* variable)
{
    BehaviorValueNode* storage = AllocateValueNode();
    BehaviorValueNode* node = storage ? ConstructValueNode(storage, predicate, variable) : 0;

    InternedString internedName;
    BSFixedString_operator_assign_BSFixedString_2(&variable->name, BSFixedString_ctor_char(&internedName, name));
    BSFixedString_dtor(&internedName);

    char label[260];
    BSsprintf_char_u_int64_char(label, sizeof(label), "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(builder, label, node);
    return builder;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorCloseMovement

// @f4 0x1410fce10
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCloseMovement {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorCloseMovement(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCloseMovement

// @f4 0x1410fce60
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCircleDistant {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorCircleDistant();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter Arr::CombatBehaviorStack_Allocate_CombatBehaviorCircleDistant() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter it(this, oldSize);
    sizeBytes = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCircleDistant

// @f4 0x1410fceb0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextCloseMovement {
uint64_t BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorContextCloseMovement(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = static_cast<uint64_t>(0);
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextCloseMovement

// @f4 0x1410fcf20
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallbackToRanged {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallbackToRanged

// @f4 0x1410fd040
namespace ns_BSTArray_ConditionalRemove_lambda_241d80b5_bool {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_241d80b5_bool(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_241d80b5_bool

// @f4 0x1410fd250
namespace ns_BSTArray_ConditionalRemove_lambda_84e43f44_bool {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_84e43f44_bool(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_84e43f44_bool

// @f4 0x1410fd660
namespace ns_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* self, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* CombatPathT_ctor_CombatBehaviorCloseMovement(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* CombatPathT_ctor_CombatBehaviorCloseMovement_5(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* CombatPathT_ctor_CombatBehaviorCloseMovement_3(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* CombatPathT_ctor_CombatBehaviorCloseMovement_7(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x160);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement_5(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x128);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement_3(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement_7(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement

// @f4 0x1410fd840
namespace ns_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2
{
	void* slots[21];
	void (*Setup)(Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* self, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags); // 0xA8
};

struct Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* vtbl;
};

struct Counted_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2
{
	uint8_t pad00[0x30];
	uint32_t count; // 0x30
};

struct Holder_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2
{
	uint8_t pad00[0x40];
	Counted_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* counted; // 0x40
};

struct Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2
{
	uint8_t pad00[0x328];
	Holder_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* holder; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags);
bool CombatPathUtilities_CheckUseSharedPath(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags);
bool TESObjectREFR_IsCellAttached(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* CombatPathT_ctor_CombatBehaviorCloseMovement_2(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* CombatPathT_ctor_CombatBehaviorCloseMovement_6(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* CombatPathT_ctor_CombatBehaviorCloseMovement_4(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags);
Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* CombatPathT_ctor_CombatBehaviorCloseMovement_8(void* memory, Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2(Source_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2 flags)
{
	Made_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2* made;
	if (CombatPathUtilities_CheckUseCoveredPath(source, flags))
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement_2(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement_6(memory, source, target, extra, flags) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(source, flags))
		{
			void* memory = HeapAllocate(0xD0);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement_4(memory, source, target, extra, flags) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			made = memory ? CombatPathT_ctor_CombatBehaviorCloseMovement_8(memory, source, target, extra, flags) : 0;
		}
	}
	made->vtbl->Setup(made, flags);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2

// @f4 0x1410fda20
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorCloseMovement {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_16;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorCloseMovement(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_16;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorCloseMovement

// @f4 0x1410fdab0
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextCloseMovement {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextCloseMovement;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextCloseMovement

// @f4 0x1410fdb30
namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement {
// src: PC_PDB_2019 0x1410fdb30 (declaration types; members are read and written at byte offsets)

uint64_t CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement(uint8_t*, uint8_t*, uint8_t*, uint64_t);

uint8_t* CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint64_t a4)
{
    uint64_t l58[10];
    uint64_t v0;
    float t0;
    float t1;
    uint64_t t2;
    float t3;
    uint16_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    int32_t r8;
    uint64_t t9;
    int32_t r10;
    t0 = *(float*)(a1 + 0x18);
    t1 = *(float*)(a1 + 0x1c);
    *(uint64_t*)((uint8_t*)l58 + 0x8) = *(uint64_t*)(a1);
    t2 = *(uint64_t*)(a1 + 0x8);
    *(float*)((uint8_t*)l58 + 0x20) = t0;
    t3 = *(float*)(a1 + 0x20);
    *(float*)((uint8_t*)l58 + 0x24) = t1;
    *(uint64_t*)((uint8_t*)l58 + 0x10) = t2;
    t4 = *(uint16_t*)(a1 + 0x10);
    *(uint64_t*)((uint8_t*)l58) = (uint64_t)0;
    *(float*)((uint8_t*)l58 + 0x28) = t3;
    *(uint16_t*)((uint8_t*)l58 + 0x18) = (uint16_t)t4;
    t5 = *(uint64_t*)(a1 + 0x28);
    if ((t5 != (uint64_t)0)) {
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8));
        v0 = t5;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)((uint8_t*)l58 + 0x30) = v0;
    *(uint64_t*)((uint8_t*)l58 + 0x38) = *(uint64_t*)(a2);
    *(uint64_t*)((uint8_t*)l58 + 0x40) = *(uint64_t*)(a2 + 0x8);
    *(uint64_t*)((uint8_t*)l58 + 0x48) = *(uint64_t*)(a2 + 0x10);
    r6 = CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement(a0, ((uint8_t*)l58), a3, a4);
    t7 = *(uint64_t*)((uint8_t*)l58 + 0x30);
    if ((t7 != (uint64_t)0)) {
        r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
        if ((r8 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l58 + 0x30)) + 0x8))(*(uint64_t*)((uint8_t*)l58 + 0x30));
        }
    }
    t9 = *(uint64_t*)((uint8_t*)l58);
    if ((t9 != (uint64_t)0)) {
        r10 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
        if ((r10 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l58))))(*(uint64_t*)((uint8_t*)l58), 1);
        }
    }
    return (uint8_t*)r6;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement

// @f4 0x1410fdc10
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyRetreat {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Flags {
    int64_t val;
};

struct RefObj {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    SmartPtr() : ptr(0) {}
    ~SmartPtr() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;
    SmartPtr2(const SmartPtr2& o) {
        RefObj2* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStd {
    uint64_t u00;
    uint64_t u08;
    uint32_t f0;
    uint8_t f4;
    SearchStd() : u00(0), u08(0), f0(0x10000), f4(0) {}
};

struct DestNone {
    DestNone() {}
};

struct Goal {
    uint64_t u00;
    float f08, f0c, f10, f14;
    Goal(const Goal& o) : u00(o.u00), f08(o.f08), f0c(o.f0c), f10(o.f10), f14(o.f14) {}
};
struct Req {
    SmartPtr sp;
    Goal goal;
    SearchStd search;
    Req(const Goal& g, const SearchStd& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2(void* actor, const Req& req, const DestNone& dest, Flags flags);
// src: PC_PDB_2019 0x141140e80
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyRetreat(void* actor, const Goal& goal, Flags flags) {
    Req req(goal, SearchStd());
    return CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2(actor, req, DestNone(), flags);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyRetreat

// @f4 0x1410fdcb0
namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement_2 {
struct RequestOwner;
struct Request;
struct Resource;

struct ResourceDispatch
{
    void (*Destroy)(Resource* resource, uint32_t deleteFlags);
};

struct Resource
{
    const ResourceDispatch* dispatch;
    long referenceCount;
};

struct Geometry
{
    const void* shape;
    float offsetX;
    float offsetY;
    float offsetZ;
    float scale;

    Geometry(const Geometry& source)
        : shape(source.shape), offsetX(source.offsetX), offsetY(source.offsetY),
          offsetZ(source.offsetZ), scale(source.scale)
    {
    }
};

struct RequestSources
{
    const void* primary;
    const void* secondary;
    const void* filter;
};

struct RequestInput
{
    Resource* resource;
    Geometry geometry;
    RequestSources sources;

    RequestInput(const Geometry& shape, const RequestSources& inputSources)
        : resource(0), geometry(shape), sources(inputSources)
    {
    }

    void Release()
    {
        if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
            resource->dispatch->Destroy(resource, 1);
    }
};

Request* CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2(RequestOwner* owner, RequestInput* input, uint64_t* scratch, void* options);

Request* CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement_2(RequestOwner* owner, const Geometry& geometry, const RequestSources& sources, void* options)
{
    RequestInput input(geometry, sources);
    uint64_t scratch;
    Request* request = CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2(owner, &input, &scratch, options);
    input.Release();
    return request;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement_2

// @f4 0x1410fdd50
namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement_3 {
class Actor;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

template <typename T>
class CombatFlagsT;

template <>
class CombatFlagsT<__int64>
{
public:
    __int64 Flags;
};

class CombatPathUtilities
{
public:
    template <typename TGoalPolicy, typename TSearchPolicy, typename TDestination>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoalPolicy& arGoalPolicy,
                                         const TSearchPolicy& arSearchPolicy,
                                         const TDestination& arDestination,
                                         CombatFlagsT<__int64> aParameters);
};

class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t free);

    volatile long refCount;
};

struct CombatPathingGoalPolicyRetreatData
{
    uint64_t q00;
    float f08;
    float f0c;
    float f10;
    float f14;
};

struct CombatPathingSearchPolicyStandardData
{
    uint64_t q00;
    uint64_t q08;
    uint64_t q10;
};

struct CombatPathRequestGeneric
{
    CombatPathRequestGeneric(const CombatPathingGoalPolicyRetreatData& goal,
                                       const CombatPathingSearchPolicyStandardData& search)
        : result(NULL)
    {
        goalData.q00 = goal.q00;
        goalData.f08 = goal.f08;
        goalData.f0c = goal.f0c;
        goalData.f10 = goal.f10;
        goalData.f14 = goal.f14;
        searchData.q00 = search.q00;
        searchData.q08 = search.q08;
        searchData.q10 = search.q10;
    }

    ~CombatPathRequestGeneric()
    {
        if (result && _InterlockedDecrement(&result->refCount) == 0)
            result->DeleteThis(1);
    }

    NiRefObject* result;
    CombatPathingGoalPolicyRetreatData goalData;
    CombatPathingSearchPolicyStandardData searchData;
};

CombatPath* CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2(Actor* owner, const CombatPathRequestGeneric& request,
                          const CombatPathDestinationNone& destination, CombatFlagsT<__int64> parameters) throw();

// src: PC_PDB_2019 0x1410fdd50
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(
    Actor* apActor, const CombatPathingGoalPolicyRetreat& arGoalPolicy,
    const CombatPathingSearchPolicyStandard& arSearchPolicy,
    const CombatPathDestinationNone& arDestination,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathRequestGeneric request(
        *reinterpret_cast<const CombatPathingGoalPolicyRetreatData*>(&arGoalPolicy),
        *reinterpret_cast<const CombatPathingSearchPolicyStandardData*>(&arSearchPolicy));
    return CombatPathUtilities_CreateCombatPath_CombatBehaviorCloseMovement_2(apActor, request, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatBehaviorCloseMovement_3

// @f4 0x1410fddf0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCloseMovement {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class ConditionalChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCloseMovement

// @f4 0x1410fde60
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCircleDistant {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCircleDistant;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCircleDistant

// @f4 0x1410fded0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallbackToRanged {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFallbackToRanged;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallbackToRanged

// @f4 0x1410fdf40
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementIdle_float {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_vftable;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorMovementIdle_float(const uint32_t* value)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_vftable;
        node->value = *value;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementIdle_float

// @f4 0x1410fdfd0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCircleDistant {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_CombatBehaviorCircleDistant(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCircleDistant

// @f4 0x1410fe000
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextCloseMovement {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
void CombatBehaviorContextCloseMovement_dtor(unsigned __int64);

void CombatBehaviorStack_Deallocate_CombatBehaviorContextCloseMovement(Object* apThis)
{
	Result0* r0 = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
	unsigned int v0 = ((r0->u18 + 3) & 0xfffffffc) + 0x10;
	CombatBehaviorContextCloseMovement_dtor((unsigned __int64)(apThis->uc - (v0)) + apThis->u0);
	apThis->uc = apThis->uc - ((v0 + 3) & 0xfffffffc);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextCloseMovement

// @f4 0x1410fe040
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFallbackToRanged {
// CombatBehaviorStack_Deallocate_CombatBehaviorFallbackToRanged: pops the top 16-byte entry off a byte stack, releasing the reference it holds.

struct StackRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct StackEntry
{
    ~StackEntry()
    {
        StackRefObject* held = ref;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    StackRefObject* ref;
    void* value;
};

struct EntryStack
{
    void CombatBehaviorStack_Deallocate_CombatBehaviorFallbackToRanged();

    char* data;
    unsigned int unk08;
    unsigned int top;
};

void EntryStack::CombatBehaviorStack_Deallocate_CombatBehaviorFallbackToRanged()
{
    StackEntry* entry = reinterpret_cast<StackEntry*>(data + (top - 0x10));
    entry->~StackEntry();
    top -= 0x10;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFallbackToRanged

// @f4 0x1410fe080
namespace ns_Find_CombatBehaviorCloseMovement {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_CombatBehaviorCloseMovement

// @f4 0x1410fe0d0
namespace ns_Find_CombatBehaviorCloseMovement_2 {
// One 0x18-byte entry of the id-keyed table: a 32-bit id, a second word, and the
// 16-bit key this lookup compares.  src: reasoned name
struct IndexedEntry {
    uint32_t id;         // 0x00
    uint32_t unknown004; // 0x04
    uint16_t key;        // 0x08
    uint8_t unknown00A[0x0E];  // 0x0A
};

// The table searched here: the entry block and the live entry count.  src: reasoned name
struct IndexedTable {
    IndexedEntry* entries;  // 0x00
    uint8_t unknown008[0x08];  // 0x08
    uint32_t count;         // 0x10
};

// Returns the index of the first entry at or after start whose 16-bit key matches
// the one pointed to, or -1.  src: reasoned name
uint32_t FindEntryIndexFrom(const IndexedTable* table, const uint16_t* key, uint32_t start)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = start; i < table->count && found == 0xFFFFFFFF; ++i) {
        if (table->entries[i].key == *key)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_CombatBehaviorCloseMovement_2

// @f4 0x1410fe120
namespace ns_Find_CombatBehaviorCloseMovement_3 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_CombatBehaviorCloseMovement_3

// @f4 0x1410fe170
namespace ns_BSTArray_ForEach_lambda_1a8ca760 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_1a8ca7603564679c458ba7faf79337ef_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1a8ca7603564679c458ba7faf79337ef {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1a8ca7603564679c458ba7faf79337ef_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_1a8ca760(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_1a8ca760<ShapeTest1a8ca7603564679c458ba7faf79337ef>(ShapeTest1a8ca7603564679c458ba7faf79337ef& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_1a8ca760

// @f4 0x1410fe240
namespace ns_BSTArray_ForEach_lambda_e4f36d39 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_e4f36d399c32a3b81afe0e86663c585c_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTeste4f36d399c32a3b81afe0e86663c585c {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_e4f36d399c32a3b81afe0e86663c585c_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_e4f36d39(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_e4f36d39<ShapeTeste4f36d399c32a3b81afe0e86663c585c>(ShapeTeste4f36d399c32a3b81afe0e86663c585c& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4f36d39

// @f4 0x1410fe330
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatBehaviorCloseMovement {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern const char string_515[];
extern uint32_t CombatPathBuilderStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderStandard_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId()
{
    if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, string_515, 0, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}

__forceinline uint32_t GetOpenBuilderTypeId()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathBuilderOpen", 0, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId(CombatPath* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId();
    return GetOpenBuilderTypeId();
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatBehaviorCloseMovement

// @f4 0x1410fe3e0
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyRetreat {
extern unsigned int CombatPathBuilderOpen_GetClassType_local_static_guard;
extern unsigned int CombatPathBuilderOpen_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
    {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&crc, "CombatPathBuilderOpen", 0, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = crc;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyRetreat

// @f4 0x1410fe480
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyRetreat {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyRetreat": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyRetreatType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&typeID, "CombatPathingGoalPolicyRetreat", nullptr, nullptr);
        CombatPathingGoalPolicyRetreat_GetClassType_uiclassType = typeID;
    }
    sink->WriteTypeID(CombatPathingGoalPolicyRetreat_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyRetreat

// @f4 0x1410fe5d0
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextCloseMovement {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();

unsigned int CombatBehaviorStack_GetObjectSize_CombatBehaviorContextCloseMovement()
{
	Result0* r0 = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextCloseMovement

// @f4 0x1410fe5f0
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorCloseMovement {
// The object the size is read from.  src: reasoned name
struct SizedObject {
    unsigned char unknown00[0x18];  // 0x00
    uint32_t field18;               // 0x18
};

extern "C" SizedObject* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();

// Rounds the stored size up to a multiple of four and adds the header size.
// src: reasoned name
uint32_t GetAlignedObjectSize()
{
    return ((BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2()->field18 + 3) & ~3u) + 0x10;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorCloseMovement

// @f4 0x1410fe650
namespace ns_CombatPath_GetPathController_CombatApproachTargetPathController {
extern int CombatApproachTargetPathController_GetClassType_uiclassType;   // cached interned index of the controller name
extern int CombatApproachTargetPathController_GetClassType_local_static_guard;   // once-init guard for that index (bit 0 = initialised)

extern int CombatObjectBase_GenerateClassType(const char* name);          // interns a name, returns its index
extern void* CombatPath_GetPathController(void* self, int index);   // looks the index up in the table at self+0x30

void* CombatPath_GetPathController_CombatApproachTargetPathController(void* self)
{
    int index;
    int flags = CombatApproachTargetPathController_GetClassType_local_static_guard;
    if ((flags & 1) == 0) {
        CombatApproachTargetPathController_GetClassType_local_static_guard = flags | 1;
        index = CombatObjectBase_GenerateClassType("CombatApproachTargetPathController");
        CombatApproachTargetPathController_GetClassType_uiclassType = index;
    } else {
        index = CombatApproachTargetPathController_GetClassType_uiclassType;
    }
    return CombatPath_GetPathController(self, index);
}
}   // namespace ns_CombatPath_GetPathController_CombatApproachTargetPathController

// @f4 0x1410fe6b0
namespace ns_CombatObjectT_Load_BGSLoadGameBuffer_NiPointer_CombatTrackTargetAimController {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load_CombatObject(void* apThis);

void CombatObjectT_Load_BGSLoadGameBuffer_NiPointer_CombatTrackTargetAimController(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load_CombatObject(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_BGSLoadGameBuffer_NiPointer_CombatTrackTargetAimController

// @f4 0x1410fe710
namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextCloseMovement_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_ctor

// @f4 0x1410fe750
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorCloseMovement {
void CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorCloseMovement(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fe770
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorCloseMovement {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_16[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorCloseMovement(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_16;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fe7c0
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorCloseMovement {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeCreateContextNode_vftable_5[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorCloseMovement(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeCreateContextNode_vftable_5;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fe7f0
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_ctor {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_vftable[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float(CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float* object, const float& arg1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_vftable;
    object->arg1 = arg1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_ctor

// @f4 0x1410fe830
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorCloseMovement {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_vftable_12[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorCloseMovement();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_CombatBehaviorCloseMovement()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_vftable_12;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fe860
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_ctor

// @f4 0x1410fe890
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_ctor

// @f4 0x1410fe8c0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCloseMovement {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_vftable_17[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCloseMovement(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_vftable_17;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fe8f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_ctor

// @f4 0x1410fe920
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_ctor

// @f4 0x1410fe950
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_ctor

// @f4 0x1410fe980
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorCloseMovement {
// CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorCloseMovement: CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<
// CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (...) const>>> constructor:
// builds the base node, stores the value and the expression.

class CombatBehaviorContextCloseMovement;

template <class Context, class Func>
class CombatBehaviorMemberFunc;

template <class Func>
class CombatBehaviorExpression;

typedef bool (CombatBehaviorContextCloseMovement::*CloseMovementPredicate)() const;

struct CombatBehaviorExpressionData
{
    void* data;
};

template <class T, class Expression>
class CombatBehaviorTreeValueNodeT
{
public:
    virtual ~CombatBehaviorTreeValueNodeT() {}

    CombatBehaviorTreeValueNodeT* CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorCloseMovement(const CombatBehaviorExpressionData* a_expression, void* a_value);
    void CombatBehaviorTreeNode_ctor();

    unsigned char pad08[0x20];
    void* value;
    void* expression;
};

typedef CombatBehaviorTreeValueNodeT<
    unsigned int,
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, CloseMovementPredicate> > >
    CloseMovementValueNode;

template <>
CloseMovementValueNode* CloseMovementValueNode::CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorCloseMovement(const CombatBehaviorExpressionData* a_expression,
                                                              void* a_value)
{
    CombatBehaviorTreeNode_ctor();
    value = a_value;
    this->CloseMovementValueNode::~CombatBehaviorTreeValueNodeT();
    expression = a_expression->data;
    return this;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fe9d0
namespace ns_CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement {
// CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement: CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT
// src: PDB 1.10.155

extern const unsigned char CombatNavmeshSearchT_vftable_4[]; // vtable of the search
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

extern "C" void CombatNavmeshSearch_ctor(void* apThis, void* apBuilder, const void* arspRequest);
extern "C" void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(void* apPolicy, void* apSearch);
extern "C" float CombatTunnelPathController_CalculateTunnelCost(void* apRequest);

struct Point3
{
    float x;
    float y;
    float z;

    void SetToZero()
    {
        x = NiPoint3_ZERO_2;
        y = NiPoint3_ZERO_y;
        z = NiPoint3_ZERO_z;
    }
};

struct RequestVtable
{
    char pad[0x40];
    bool (*SetupSearch)(void* apRequest, void* apSearch);
};

struct CombatPathingRequest
{
    const RequestVtable* vtable; // +0x00
};

struct CombatPathingGoalPolicy
{
    void* pSearch; // +0x00
};

struct CombatPathingGoalPolicyRetreat : CombatPathingGoalPolicy
{
    Point3 Location;    // +0x08
    float fMinDistance; // +0x14
};

struct CombatPathingSearchPolicyTunnel
{
    void* pSearch;              // +0x00
    void* pRequest;             // +0x08
    unsigned int nStandardFlags; // +0x10: packed bBackwardSearch/bLargeActor/bCanWalk/bCanSwim
    bool bCanFloat;             // +0x14
    float fTunnelCost;          // +0x18
    bool bTunneled;             // +0x1c
};

struct CombatNavmeshSearch
{
    const void* vftable;              // +0x000
    char pad0[0x168 - 0x08];
    void* pBuilder;                   // +0x168
    CombatPathingRequest* spRequest;  // +0x170
    char pad1[0x1c8 - 0x178];
    int eState;                       // +0x1c8
};

struct CombatNavmeshSearchT : CombatNavmeshSearch
{
    CombatPathingGoalPolicyRetreat GoalPolicy;     // +0x1d0
    CombatPathingSearchPolicyTunnel TunnelPolicy;  // +0x1e8
};

CombatNavmeshSearchT* CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement(CombatNavmeshSearchT* this_, void* apBuilder, const void* arspRequest)
{
    CombatNavmeshSearch_ctor(this_, apBuilder, arspRequest);

    this_->GoalPolicy.pSearch = nullptr;

    CombatPathingSearchPolicyTunnel* policy = &this_->TunnelPolicy;

    this_->GoalPolicy.Location.SetToZero();
    this_->GoalPolicy.fMinDistance = 0.0f;

    policy->pSearch = nullptr;
    policy->pRequest = nullptr;
    policy->bCanFloat = false;
    policy->fTunnelCost = 0.0f;
    policy->bTunneled = false;
    policy->nStandardFlags = 0x10000;

    CombatPathingRequest* pRequest = this_->spRequest;
    this_->vftable = (const void*)CombatNavmeshSearchT_vftable_4;
    if (!pRequest->vtable->SetupSearch(pRequest, this_))
        this_->eState = 2;

    this_->GoalPolicy.pSearch = this_;

    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(policy, this_);

    void* pTunnelSearch = policy->pSearch;
    CombatPathingRequest* pTunnelRequest = ((CombatNavmeshSearch*)pTunnelSearch)->spRequest;
    float fTunnelCost = CombatTunnelPathController_CalculateTunnelCost(pTunnelRequest);

    policy->bTunneled = false;
    policy->fTunnelCost = fTunnelCost;

    return this_;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement

// @f4 0x1410feb60
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatBehaviorCloseMovement {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatNavmeshSearchTunnel_vftable_8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatNavmeshSearchTunnel_ctor_CombatBehaviorCloseMovement();
};
// Base class constructor.
void CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatNavmeshSearchTunnel_ctor_CombatBehaviorCloseMovement()
{
    CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement(this);
    vftable = CombatNavmeshSearchTunnel_vftable_8;
    return this;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatBehaviorCloseMovement

// @f4 0x1410feb90
namespace ns_CombatPathBuilderT_ctor_CombatBehaviorCloseMovement {
struct DispatchObject { const void* dispatch; };
extern const char CombatPathBuilderT_vftable_8[];
void CombatPathBuilderOpen_ctor(DispatchObject* self);

DispatchObject* CombatPathBuilderT_ctor_CombatBehaviorCloseMovement(DispatchObject* self)
{
    CombatPathBuilderOpen_ctor(self);
    self->dispatch = CombatPathBuilderT_vftable_8;
    return self;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fec10
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
    }
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value181;
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value261;
    const uint16_t value341 = *reinterpret_cast<const uint16_t*>(arg2 + 0x18);
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value341));
    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value421;
    const uint32_t value481 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value481;
    const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value541;
    const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value601;
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value681 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value681)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value681;
    const uint64_t value851 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value851;
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = value931;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value1011;
    return arg1;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fec90
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_2 {
// Reference-counted object (NiRefObject): count at 0x08.
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// Where the target is and the object standing there.
struct TargetLocation
{
    float x;              // 0x00
    float y;              // 0x04
    float z;              // 0x08
    NiRefObject* object;  // 0x10
};

// Description of a combat target: two words, a kind and a location.
struct TargetInfo
{
    uint64_t first;           // 0x00
    uint64_t second;          // 0x08
    uint16_t kind;            // 0x10
    TargetLocation location;  // 0x18
};

// Three words of request parameters.
struct RequestParams
{
    uint64_t values[3];
};

// A queued request: link, target and parameters.
struct TargetRequest
{
    TargetRequest* next;   // 0x00
    TargetInfo target;     // 0x08
    RequestParams params;  // 0x38

    TargetRequest* CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_2(const TargetInfo& target, const RequestParams& params);
};

// Constructor: unlinked, with copies of the target (taking a reference on its object) and the parameters.
TargetRequest* TargetRequest::CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_2(const TargetInfo& newTarget, const RequestParams& newParams)
{
    next = 0;
    target.first = newTarget.first;
    target.second = newTarget.second;
    target.kind = newTarget.kind;
    target.location.x = newTarget.location.x;
    target.location.y = newTarget.location.y;
    target.location.z = newTarget.location.z;
    target.location.object = newTarget.location.object;
    NiRefObject* object = newTarget.location.object;
    if (object)
        _InterlockedIncrement(&object->refCount);
    target.location.object = object;
    params = newParams;
    return this;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_2

// @f4 0x1410fed00
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_3 {
struct SharedResource
{
    const void* vtable;
    volatile long referenceCount;
};

struct ResourceHandle
{
    SharedResource* resource;

    void CopyFrom(const ResourceHandle& source)
    {
        resource = source.resource;
        if (source.resource)
            _InterlockedIncrement(&source.resource->referenceCount);
    }
};

struct CombatRecord
{
    ResourceHandle resource;
    void* context;
    uint32_t state;
    uint32_t flags;
    uint32_t firstIndex;
    uint32_t lastIndex;
    void* owner;
    void* target;
    void* callbackContext;
};

CombatRecord* CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_3(CombatRecord* record, const CombatRecord& source)
{
    record->resource.CopyFrom(source.resource);
    record->context = source.context;
    record->state = source.state;
    record->flags = source.flags;
    record->firstIndex = source.firstIndex;
    record->lastIndex = source.lastIndex;
    record->owner = source.owner;
    record->target = source.target;
    record->callbackContext = source.callbackContext;
    return record;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_3

// @f4 0x1410fed50
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_4 {
// src: PDB 1.10.155
struct CombatPathingGoalPolicyRetreat {
    uint64_t field_0;
    uint32_t field_8;
    uint32_t field_c;
    uint32_t field_10;
    uint32_t field_14;
};

// src: PDB 1.10.155
struct CombatPathingSearchPolicyStandard {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};

// src: PDB 1.10.155
struct SPRequest {
    void* pPtr;
};

// src: PDB 1.10.155
struct CombatPathRequestGeneric_Retreat_Standard {
    SPRequest spRequest;          // +0x00
    CombatPathingGoalPolicyRetreat GoalData;  // +0x08
    CombatPathingSearchPolicyStandard SearchData;  // +0x20
};

// src: PDB 1.10.155
CombatPathRequestGeneric_Retreat_Standard* CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_4(
    CombatPathRequestGeneric_Retreat_Standard* thisPtr,
    const CombatPathingGoalPolicyRetreat* arGoalPolicy,
    const CombatPathingSearchPolicyStandard* arSearchPolicy)
{
    thisPtr->spRequest.pPtr = nullptr;
    thisPtr->GoalData.field_0 = arGoalPolicy->field_0;
    thisPtr->GoalData.field_8 = arGoalPolicy->field_8;
    thisPtr->GoalData.field_c = arGoalPolicy->field_c;
    thisPtr->GoalData.field_10 = arGoalPolicy->field_10;
    thisPtr->GoalData.field_14 = arGoalPolicy->field_14;
    thisPtr->SearchData = *arSearchPolicy;
    return thisPtr;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement_4

// @f4 0x1410feda0
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement {
extern "C" {
    extern void* CombatPathDestinationRef_vftable[];
    extern void* CombatPathDestinationActor_vftable[];
    extern void* CombatPathT_vftable_27[];
    extern void* CombatPathT_vftable_28[];
    void __fastcall CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* p, void* a1, void* a4);
    void __fastcall CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* p, void* a2);
}

struct _1410feda0_Pair {
    uint32_t x;
    uint32_t y;
};

struct _1410feda0_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _1410feda0_SrcBase {
    void* vtbl;
    _1410feda0_SrcSub inner;
    uint32_t f;
    _1410feda0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410feda0_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _1410feda0_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410feda0_Tail {
    uint8_t data[0x10];
    _1410feda0_Tail(void* a2) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, a2); }
};

struct _1410feda0_Base {
    void* vtbl;
    uint8_t baseData[0xc8];
    _1410feda0_Ifc ifc;
    _1410feda0_Base(void* a1, void* a4) { CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(this, a1, a4); }
};

struct _1410feda0_Obj : public _1410feda0_Base {
    _1410feda0_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _1410feda0_Obj(void* a1, void* a2, const _1410feda0_SrcBase* a3, void* a4);
};

_1410feda0_Obj::_1410feda0_Obj(void* a1, void* a2, const _1410feda0_SrcBase* a3, void* a4)
    : _1410feda0_Base(a1, a4)
    , tail(a2)
{
    const _1410feda0_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = CombatPathDestinationRef_vftable;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = CombatPathDestinationActor_vftable;
    ifc.h = a3->h;
    vtbl = CombatPathT_vftable_27;
    ifc.vtbl = CombatPathT_vftable_28;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement

// @f4 0x1410fee70
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_2 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_2

// @f4 0x1410fef10
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_3 {
extern "C" {
    extern void* CombatPathDestinationRef_vftable[];
    extern void* CombatPathDestinationActor_vftable[];
    extern void* CombatPathT_vftable_25[];
    extern void* CombatPathT_vftable_26[];
    void __fastcall CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(void* p, void* a1, void* a4);
    void __fastcall CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* p, void* a2);
}

struct _1410fef10_Pair {
    uint32_t x;
    uint32_t y;
};

struct _1410fef10_SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct _1410fef10_SrcBase {
    void* vtbl;
    _1410fef10_SrcSub inner;
    uint32_t f;
    _1410fef10_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410fef10_Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    _1410fef10_Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct _1410fef10_Tail {
    uint8_t data[0x10];
    _1410fef10_Tail(void* a2) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, a2); }
};

struct _1410fef10_Base {
    void* vtbl;
    uint8_t baseData[0x90];
    _1410fef10_Ifc ifc;
    _1410fef10_Base(void* a1, void* a4) { CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(this, a1, a4); }
};

struct _1410fef10_Obj : public _1410fef10_Base {
    _1410fef10_Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    _1410fef10_Obj(void* a1, void* a2, const _1410fef10_SrcBase* a3, void* a4);
};

_1410fef10_Obj::_1410fef10_Obj(void* a1, void* a2, const _1410fef10_SrcBase* a3, void* a4)
    : _1410fef10_Base(a1, a4)
    , tail(a2)
{
    const _1410fef10_SrcSub* src = a3 ? &a3->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = CombatPathDestinationRef_vftable;
    ifc.f = a3->f;
    ifc.g = a3->g;
    ifc.vtbl = CombatPathDestinationActor_vftable;
    ifc.h = a3->h;
    vtbl = CombatPathT_vftable_25;
    ifc.vtbl = CombatPathT_vftable_26;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_3

// @f4 0x1410fefe0
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_4 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_4

// @f4 0x1410ff080
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_5 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathingGoalPolicyFollow(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_BSTArray_float_BSTArrayHeapAllocator(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathDestinationRefs(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathDestinationFollowActor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathingGoalPolicyFollow(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_BSTArray_float_BSTArrayHeapAllocator(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathDestinationRefs(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathDestinationFollowActor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_5

// @f4 0x1410ff150
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_6 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_6

// @f4 0x1410ff1f0
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_7 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathingGoalPolicyFollow(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_BSTArray_float_BSTArrayHeapAllocator(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathDestinationRefs(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathDestinationFollowActor(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathingGoalPolicyFollow(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_BSTArray_float_BSTArrayHeapAllocator(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities_2(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathDestinationRefs(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathDestinationFollowActor(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_7

// @f4 0x1410ff2a0
namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_8 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor_CombatFlagsT_int64(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorCloseMovement_8

// @f4 0x1410ff320
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement {
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

struct RetreatGoal
{
    uint64_t target;
    int32_t distance;
    int32_t minimum;
    int32_t maximum;
    int32_t angle;
};

struct RetreatOrigin
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

class __declspec(novtable) CombatPathingRequest
{
public:
    CombatPathingRequest();
    virtual void Run() = 0;
    uint8_t unk08[0x160];
};

void CombatPathingRequest_ctor(CombatPathingRequest* request);

inline CombatPathingRequest::CombatPathingRequest()
{
    CombatPathingRequest_ctor(this);
}

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric() {}
    virtual void Run() {}

    uint64_t target;
    int32_t distance;
    int32_t minimum;
    int32_t maximum;
    int32_t angle;
    uint64_t originFirst;
    uint64_t originSecond;
    uint64_t originThird;

    CombatPathingRequestGeneric* CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement(const RetreatGoal* goal, const RetreatOrigin* origin)
    {
        this->CombatPathingRequestGeneric::CombatPathingRequestGeneric();
        target = goal->target;
        distance = goal->distance;
        minimum = goal->minimum;
        maximum = goal->maximum;
        angle = goal->angle;
        originFirst = origin->first;
        originSecond = origin->second;
        originThird = origin->third;
        return this;
    }
};

template class CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>;
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement

// @f4 0x1410ff3b0
namespace ns_CombatPathingRequestGeneric_ctor_void_CombatBehaviorCloseMovement {
extern "C" void CombatPathingRequest_ctor(void* self);
extern uint8_t CombatPathingRequestGeneric_vftable_5[];
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct Req { void* vptr; char pad[0x160]; uint64_t f168; float f[3]; uint32_t f17c; uint64_t f180,f188; uint32_t f190; uint8_t f194; };
Req* CombatPathingRequestGeneric_ctor_void_CombatBehaviorCloseMovement(Req* self)
{
    CombatPathingRequest_ctor(self);
    self->vptr = (void*)CombatPathingRequestGeneric_vftable_5;
    uint64_t z = 0;
    self->f168 = z;
    self->f[0] = NiPoint3_ZERO_2;
    self->f[1] = NiPoint3_ZERO_y;
    self->f[2] = NiPoint3_ZERO_z;
    self->f17c = (uint32_t)z;
    self->f180 = z;
    self->f188 = z;
    self->f194 = (uint8_t)z;
    self->f190 = 0x10000;
    return self;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_void_CombatBehaviorCloseMovement

// @f4 0x1410ff430
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement {
// CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement: clears a reflected data block and lets every field descriptor of its type
// initialise its own field, then returns the block.

struct FieldDescriptor
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void InitField(void* a_field);

    unsigned char pad08[0x8];
    unsigned int offset;
};

struct TypeDescriptor
{
    FieldDescriptor** fields;
    unsigned char pad08[0x8];
    unsigned int fieldCount;
    unsigned char pad14[0x4];
    unsigned int dataSize;
};

TypeDescriptor* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();

struct ReflectedBlock
{
    ReflectedBlock* CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement();

    unsigned char pad00[0x10];
    unsigned char data[1];
};

ReflectedBlock* ReflectedBlock::CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement()
{
    TypeDescriptor* type = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
    if (type->fieldCount != 0) {
        memset(data, 0, type->dataSize);
        for (unsigned int i = 0; i < type->fieldCount; ++i) {
            FieldDescriptor* field = type->fields[i];
            field->InitField(reinterpret_cast<char*>(this) + field->offset);
        }
    }
    return this;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorCloseMovement

// @f4 0x1410ff540
namespace ns_CombatBehaviorMovementIdle_ctor {
void CombatBehaviorIdle_ctor(void* apThis);

void* CombatBehaviorMovementIdle_ctor(void* apThis)
{
	CombatBehaviorIdle_ctor(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorMovementIdle_ctor

// @f4 0x1410ff560
namespace ns_CombatBehaviorTreeCloseMovement_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCloseMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeCloseMovement (src: RTTI)
extern const void* const CombatBehaviorTreeCloseMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "CloseMovement": constructor of CombatBehaviorTreeCloseMovement
CombatBehaviorTreeCloseMovement* ConstructCombatBehaviorTreeCloseMovement(CombatBehaviorTreeCloseMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "CloseMovement");
    tree->vtable = CombatBehaviorTreeCloseMovement_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeCloseMovement_ctor

// @f4 0x1410ff650
namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_dtor {
struct FieldHandler
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);   // 0x20

    char pad08[0x8];
    uint32_t offset;                   // 0x10: field offset inside the owning object
};

struct HandlerList
{
    FieldHandler** data;     // 0x00
    uint32_t capacity;                 // 0x08
    uint32_t pad0C;
    uint32_t size;                     // 0x10
};

HandlerList* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(void* object);

// Runs every handler in the object's list on the field it describes.
void CombatBehaviorContext_CombatBehaviorContextCloseMovement_dtor(char* object)
{
    HandlerList* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(object);
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler* handler = handlers->data[i];
            handler->Apply(object + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_dtor

// @f4 0x1410ff6b0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorCloseMovement {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorCloseMovement(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ff7f0
namespace ns_CombatPathBuilderT_dtor_CombatBehaviorCloseMovement {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor_CombatBehaviorCloseMovement(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ff850
namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement {
extern "C" long _InterlockedDecrement(volatile long* addend);

extern const unsigned char CombatPathT_vftable_33[];

// A pathing request with an intrusive reference count. Slot 0 of its vtable
// is the deleting destructor, the count follows the vtable pointer.
struct CombatPathingRequest  // src: PDB 1.10.155
{
    void** vtable;   // 0x00
    long refCount;   // 0x08
};

// CombatPathT<...> layout subset used here.
struct CombatPath  // src: PDB 1.10.155
{
    const unsigned char* vftable;           // 0x00
    char pad08[0x0c];                        // 0x08
    unsigned int eState;                     // 0x14
    char pad18[0xb8];                        // 0x18
    CombatPathingRequest* spRequest;         // 0xd0
};

extern "C" void CombatPath_Fail(CombatPath* path);  // CombatPath::Fail // src: PDB 1.10.155
extern "C" void CombatSharedPathT_CombatCoveredPath_dtor(CombatPath* path);  // CombatSharedPathT base destructor // src: PDB 1.10.155

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>,
// CombatPathDestinationNone>::~CombatPathT  // src: PDB 1.10.155
void CombatPathT_dtor_CombatBehaviorCloseMovement(CombatPath* self)
{
    self->vftable = CombatPathT_vftable_33;

    if ((unsigned int)(self->eState - 1) <= 3)
        CombatPath_Fail(self);

    CombatPathingRequest* request = self->spRequest;
    if (request && _InterlockedDecrement(&request->refCount) == 0)
        ((void (*)(CombatPathingRequest*, int))request->vtable[0])(request, 1);

    CombatSharedPathT_CombatCoveredPath_dtor(self);
}
}   // namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ff8a0
namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement_2 {
extern "C" void CombatPath_Fail(void* self);
extern "C" void CombatSharedPathT_CombatPath_dtor_void(void* self);
extern "C" void* CombatPathT_vftable_35;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted
{
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct CombatPathT_dtor_CombatBehaviorCloseMovement_2_Struct
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20[15];
    RefCounted* unk98;
};

extern "C" void CombatPathT_dtor_CombatBehaviorCloseMovement_2(CombatPathT_dtor_CombatBehaviorCloseMovement_2_Struct* self)
{
    self->vtable = &CombatPathT_vftable_35;
    uint32_t v = self->unk14 - 1;
    if (v <= 3) {
        CombatPath_Fail(self);
    }
    RefCounted* p = self->unk98;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(p->vtable[0]);
            dtor(p, 1);
        }
    }
    CombatSharedPathT_CombatPath_dtor_void(self);
}
}   // namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement_2

// @f4 0x1410ff8f0
namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement_3 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_34[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void CombatPathT_dtor_CombatBehaviorCloseMovement_3();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::CombatPathT_dtor_CombatBehaviorCloseMovement_3()
{
    vftable = CombatPathT_vftable_34;
    if (state >= 1 && state <= 4)
    {
        CombatPath_Fail(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement_3

// @f4 0x1410ff940
namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement_4 {
extern char CombatPathT_vftable_36;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct ReferenceCounted {
    virtual ~ReferenceCounted();
    long refCount;
};

struct ObjectWithShared {
    void* vtable;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ReferenceCounted* shared;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatBehaviorCloseMovement_4(ObjectWithShared* object)
{
    object->vtable = &CombatPathT_vftable_36;

    if (object->state >= 1 && object->state <= 4)
    {
        CombatPath_Fail(object);
    }

    ReferenceCounted* shared = object->shared;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->refCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatBehaviorCloseMovement_4

// @f4 0x1410ff9a0
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorCloseMovement {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorCloseMovement(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ffa00
namespace ns_CombatApproachTargetPathController_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void CombatObjectBase_dtor(Owner* object);

void CombatApproachTargetPathController_dtor(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatApproachTargetPathController_dtor

// @f4 0x1410ffa80
namespace ns_NiPointer_CombatTrackTargetAimController_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CombatTrackTargetAimController_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatTrackTargetAimController_operator_assign

// @f4 0x1410ffb20
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextCloseMovement;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextCloseMovement@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ffb80
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorCloseMovement {
struct MemoryManager;
class CombatBehaviorTreeNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorCloseMovement(CombatBehaviorTreeNode* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ffbe0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMovementIdle;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorMovementIdle, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorMovementIdle, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorMovementIdle, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorMovementIdle@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorMovementIdle, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ffc40
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ConditionalChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorChildSelector@VConditionalChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ffca0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCloseMovement_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCircleDistant;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCircleDistant@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCloseMovement_2

// @f4 0x1410ffd00
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCloseMovement_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFallbackToRanged;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFallbackToRanged@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorCloseMovement_3

// @f4 0x1410ffd60
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ConditionalChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VConditionalChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1410ffdc0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCircleDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorCircleDistant@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement_2

// @f4 0x1410ffe20
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFallbackToRanged;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFallbackToRanged@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement_3

// @f4 0x1410ffe80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMovementIdle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorMovementIdle@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCloseMovement_4

// @f4 0x1410ffee0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorCloseMovement {
struct CombatBehaviorValueNode;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorValueNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

CombatBehaviorValueNode* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorCloseMovement(CombatBehaviorValueNode* node, uint32_t deleteFlags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1410fff40
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

template <class T> class CombatPathingSearchPolicyTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyRetreat@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1410fffa0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatBehaviorCloseMovement_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatBehaviorCloseMovement_2

// @f4 0x141100000
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x141100060
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void CombatRayCastPath_dtor(void* subobject);
void CombatPathBuilder_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatPathBuilderTOfCombatPathBuilderOpen; REASONED; destroys the object and conditionally releases its storage.
void* DeleteCombatPathBuilderTOfCombatPathBuilderOpen(void* object, uint32_t flags) {
    CombatRayCastPath_dtor(static_cast<unsigned char*>(object) + 0x80);
    CombatPathBuilder_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x1411000d0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_33[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_33;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x141100160
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement_2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_35[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_35;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement_2

// @f4 0x1411001f0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement_3 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_34[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyRetreat_SearchPolicyStandard_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_34;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement_3

// @f4 0x141100280
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement_4 {
struct MemoryManager;
struct PathDispatch;

struct SharedPathData {
    virtual void Destroy(uint32_t destructionFlags);
    long referenceCount;
};

struct RetreatPath {
    const PathDispatch* dispatch;
    unsigned char pathState[0xc];
    uint32_t state;
    unsigned char requestState[0x28];
    SharedPathData* sharedData;

    RetreatPath* CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement(uint32_t destructionFlags);
};

extern const PathDispatch CombatPathT_vftable_36;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(RetreatPath* path);
void CombatPath_dtor(RetreatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

RetreatPath* RetreatPath::CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement(uint32_t destructionFlags)
{
    dispatch = &CombatPathT_vftable_36;
    if (state - 1u <= 3u)
        CombatPath_Fail(this);

    SharedPathData* data = sharedData;
    if (data && _InterlockedDecrement(&data->referenceCount) == 0)
        data->Destroy(1);

    CombatPath_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorCloseMovement_4

// @f4 0x141100310
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathingRequestGeneric;

void CombatPathingRequest_dtor(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatPathingRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatBehaviorCloseMovement

// @f4 0x141100370
namespace ns_CombatApproachTargetPathController_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatApproachTargetPathController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[2]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatApproachTargetPathController_scalar_deleting_dtor

// @f4 0x1411003e0
namespace ns_CombatBehaviorCircleDistant_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorCircleDistant_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorCircleDistant_scalar_deleting_dtor

// @f4 0x141100450
namespace ns_CombatBehaviorContextCloseMovement_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextCloseMovement_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextCloseMovement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextCloseMovement_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorContextCloseMovement_scalar_deleting_dtor

// @f4 0x1411004b0
namespace ns_CombatBehaviorFallbackToRanged_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorFallbackToRanged_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorFallbackToRanged_scalar_deleting_dtor

// @f4 0x141100520
namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorCloseMovement {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextCloseMovement_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorCloseMovement(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorCloseMovement(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextCloseMovement_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorCloseMovement

// @f4 0x141100530
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorCloseMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ConditionalChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorCloseMovement

// @f4 0x141100560
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCircleDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Abort

// @f4 0x141100590
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFallbackToRanged;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Abort

// @f4 0x1411005c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMovementIdle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Abort

// @f4 0x1411005f0
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatBehaviorCloseMovement {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire_CombatBehaviorCloseMovement(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatBehaviorCloseMovement

// @f4 0x141100600
namespace ns_NiPointer_CombatTrackTargetAimController_Acquire {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* NiPointer_CombatTrackTargetAimController_Acquire(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace ns_NiPointer_CombatTrackTargetAimController_Acquire

// @f4 0x141100d80
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatBehaviorCloseMovement {
// CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,
//                      CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode
// Game/AI/Combat/CombatBehaviorCloseMovement.cpp (CombatBehaviorCloseMovement.obj)
//
// The start node is built in `node` (flags first) and copied; the copy is what goes to the key, the
// out-of-line heuristic and AddNode, so the copy's stores follow the member order and the key reloads
// the triangle index from the copy after the virtual QNavmeshID call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
    {
        ucFlags = abPreferred ? FLAG_PREFERRED : 0;
        pNavmesh = arLocation.pNavmesh;
        iTriangle = arLocation.iTriangle;
        Location = arLocation.Location;
        fDistance = 0.0f;
        usUserData = 0;
        ucGoalIndex = 0;
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

// 24 bytes in PC_PDB_2019 (base at +464 of the search); GetHeuristic is out of line (0x1411fabc0).
class CombatPathingGoalPolicyRetreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);

    void* pSearch;  // +0x00
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    void* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class POLICY>
class CombatPathingSearchPolicyTunnel : public POLICY
{
public:
    float fTunnelCost;  // +0x0C
    bool bTunneled;     // +0x10
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x141100d80
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    CombatNavmeshSearchNode kStartNode(node);
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(
        GetNodeKey(kStartNode), kStartNode, afCost, GetHeuristic(kStartNode));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatBehaviorCloseMovement

// @f4 0x141100e80
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatBehaviorCloseMovement_2 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddStartNode
// Game/AI/Combat/CombatBehaviorCloseMovement.cpp (CombatBehaviorCloseMovement.obj)
//
// The start node is built in `node` (flags first) and copied; the copy is what goes to the key, the
// out-of-line heuristic and AddNode, so the copy's stores follow the member order and the key reloads
// the triangle index from the copy after the virtual QNavmeshID call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
    {
        ucFlags = abPreferred ? FLAG_PREFERRED : 0;
        pNavmesh = arLocation.pNavmesh;
        iTriangle = arLocation.iTriangle;
        Location = arLocation.Location;
        fDistance = 0.0f;
        usUserData = 0;
        ucGoalIndex = 0;
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

// 24 bytes in PC_PDB_2019 (base at +464 of the search); GetHeuristic is out of line (0x1411fabc0).
class CombatPathingGoalPolicyRetreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);

    void* pSearch;  // +0x00
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    void* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x141100e80
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    CombatNavmeshSearchNode kStartNode(node);
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(
        GetNodeKey(kStartNode), kStartNode, afCost, GetHeuristic(kStartNode));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatBehaviorCloseMovement_2

// @f4 0x141100f80
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorCloseMovement {
struct ScrapHeap;

// The scrap allocator block of a BSScrapArray: the scrap heap that owns the buffer, the current buffer and its
// allocated byte count.  src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<T, BSScrapArrayAllocator>: the allocator's block members come first, the element-count base second.
// src: PDB 1.10.155
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)pBuffer;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)pBuffer + size;
        }
        return p;
    }
};

struct BSNavmesh;

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// The virtual-table prefix of the navmesh search up to AddStartNode.  src: PDB 1.10.155
class CombatNavmeshSearch {
public:
    virtual ~CombatNavmeshSearch();
    virtual bool GetNodeConnections();
    virtual bool IsGoalNode();
    virtual void* AddStartNode(const BSFastNavmeshTriLocation* arStartNode, float fDistance);
};

// CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,CombatPathingSearchPolicyTunnel<
// CombatPathingSearchPolicyStandard> >::AddStartNodes  src: PDB 1.10.155
void CombatNavmeshSearchT_AddStartNodes_CombatBehaviorCloseMovement(CombatNavmeshSearch* apSearch, const BSScrapArray<BSFastNavmeshTriLocation>* arStartNodeArray)
{
    BSFastNavmeshTriLocation* pNode = arStartNodeArray->begin();
    BSFastNavmeshTriLocation* pNodeEnd = arStartNodeArray->end();
    for (; pNode != pNodeEnd; ++pNode) {
        apSearch->AddStartNode(pNode, 0.0f);
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorCloseMovement

// @f4 0x141100fe0
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorCloseMovement_2 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatBehaviorCloseMovement_2(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorCloseMovement_2

// @f4 0x1411011c0
namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorCloseMovement(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorCloseMovement(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement

// @f4 0x1411011d0
namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement_2 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorCloseMovement_2(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorCloseMovement(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement_2

// @f4 0x1411011e0
namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement_3 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorCloseMovement_3(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorCloseMovement(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement_3

// @f4 0x1411011f0
namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement_4 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorCloseMovement_4(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorCloseMovement(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorCloseMovement_4

// @f4 0x141101200
namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_void_CombatBehaviorCloseMovement(void* mem);
}

struct _141101200_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_141101200_Ref* other);
    long refCount;
};

struct _141101200_Ptr {
    _141101200_Ref* ptr;
    _141101200_Ref* Assign(_141101200_Ref* rhs) {
        _141101200_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x198, attaches it, and updates the pointer.
// src: reasoned name
_141101200_Ref* AttachNewChild(_141101200_Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x198, 0, false);
    _141101200_Ref* obj = mem ? (_141101200_Ref*)CombatPathingRequestGeneric_ctor_void_CombatBehaviorCloseMovement(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement

// @f4 0x1411012d0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorCloseMovement(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement

// @f4 0x1411012e0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorCloseMovement_2(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement_2

// @f4 0x1411012f0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorCloseMovement_3(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement_3

// @f4 0x141101300
namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorCloseMovement_4(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorCloseMovement(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorCloseMovement_4

// @f4 0x141101310
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorCloseMovement {
extern "C" void CombatPathingRequest_CopyTo(void* self, void* other);

struct CombatPathingRequestGeneric_CopyTo_CombatBehaviorCloseMovement_Struct
{
    uint8_t unk000[0x168];
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
};

extern "C" void CombatPathingRequestGeneric_CopyTo_CombatBehaviorCloseMovement(CombatPathingRequestGeneric_CopyTo_CombatBehaviorCloseMovement_Struct* self, CombatPathingRequestGeneric_CopyTo_CombatBehaviorCloseMovement_Struct* other)
{
    CombatPathingRequest_CopyTo(self, other);
    other->unk168 = self->unk168;
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
    other->unk17c = self->unk17c;
    other->unk180 = self->unk180;
    other->unk188 = self->unk188;
    other->unk190 = self->unk190;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorCloseMovement

// @f4 0x1411013a0
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorCloseMovement {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorCloseMovement_2(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411013a0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorCloseMovement_2(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorCloseMovement

// @f4 0x1411013c0
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_8;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement
{
    void* vtbl;
    Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement* owner;
};

struct Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement** owner);
Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement* CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement_2(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement** owner);

Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement* CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x200, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement_2(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement* search = (Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x208, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatBehaviorCloseMovement(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_8;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorCloseMovement

// @f4 0x141101be0
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct _141101be0_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _141101be0_Ref* __fastcall CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement(void* mem, void* a, void* b);

struct _141101be0_Ptr {
    _141101be0_Ref* p;
    void operator=(_141101be0_Ref* rhs) {
        _141101be0_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _141101be0_Obj {
    _141101be0_Ptr ptr;
    uint8_t pad8[0x18];
    uint8_t end40[8];

    // src: reasoned name
    _141101be0_Ref* __fastcall InitPtr();
};

_141101be0_Ref* __fastcall _141101be0_Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x198, 0, false);
    _141101be0_Ref* res = mem ? CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement

// @f4 0x141101c70
namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorCloseMovement(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement

// @f4 0x141101c80
namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorCloseMovement_2(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement_2

// @f4 0x141101c90
namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorCloseMovement_3(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement_3

// @f4 0x141101ca0
namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorCloseMovement_4(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorCloseMovement(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorCloseMovement_4

// @f4 0x141101cb0
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorCloseMovement {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorCloseMovement()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorCloseMovement

// @f4 0x141101cc0
namespace ns_CombatBehaviorChildSelector_ConditionalChildSelector_Enter {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread; // current thread's context

int ConditionalChildSelector_SelectChild(const char* name, void* table, int length);
void CombatBehaviorThread_Descend_u_int(ThreadContext* context, int index);
void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Ascend_void(ThreadContext* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void CombatBehaviorChildSelector_ConditionalChildSelector_Enter(const char* prefixedName)
{
    void* table = CombatBehaviorController_pCurrentThread->nameTable;
    int index = ConditionalChildSelector_SelectChild(prefixedName + 1, table, -1);
    if (index != -1) {
        CombatBehaviorThread_Descend_u_int(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorChildSelector_ConditionalChildSelector_Enter

// @f4 0x141101d20
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorCloseMovement {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend_void(int64_t a1);
void CombatBehaviorThread_Descend_u_int(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorCloseMovement(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_u_int(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend_void(a2);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorCloseMovement

// @f4 0x141101ea0
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_Enter {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Object
{
	char pad00[0x28];
	float f28;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorIdle_ctor(unsigned __int64, float);
void CombatBehaviorMovementIdle_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_Enter(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 8;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorIdle_ctor(v2, apThis->f28);
	}
	CombatBehaviorMovementIdle_Enter((unsigned __int64)apArg1->u120 + apArg1->u0);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorMovementIdle_float_Enter

// @f4 0x141101f00
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorCloseMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class CombatBehaviorTreeNode;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend_void();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
    uint8_t pad124[0x14];
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (the node that is running)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The empty first base of a behavior (the selector sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Picks which child of a node runs next.  src: modding community (Buffout 4 PDB)
class ConditionalChildSelector {
public:
    // ConditionalChildSelector::SelectChild(CombatBehaviorTreeNode*,uint)  // src: modding community (Buffout 4 PDB)
    uint32_t ConditionalChildSelector_SelectChild(CombatBehaviorTreeNode* node, uint32_t previous);
    uint32_t SelectChild(CombatBehaviorTreeNode* node, uint32_t previous) { return ConditionalChildSelector_SelectChild(node, previous); }
};

// A behavior that runs the child its selector picks; it fails when there is none.  src: RTTI
template <class Selector>
class CombatBehaviorChildSelector : public CombatBehaviorBase, public Selector {
public:
    // Picks a child and enters it, or fails.  src: reasoned
    void Enter()
    {
        uint32_t child = SelectChild(CombatBehaviorController_pCurrentThread->activeNode, 0xFFFFFFFF);
        if (child != 0xFFFFFFFF) {
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Descend_u_int(child);
        } else {
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_SetFailed(true);
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Ascend_void();
        }
    }
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChildSelector<ConditionalChildSelector>))) CombatBehaviorChildSelector<ConditionalChildSelector>;
    thread->GetObject<CombatBehaviorChildSelector<ConditionalChildSelector>>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorCloseMovement

// @f4 0x141101f90
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCircleDistant_Enter(void* self);

struct Target {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_Enter(void* unused_rcx, Target* self)
{
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    CombatBehaviorCircleDistant_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircleDistant_Enter

// @f4 0x141101fe0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFallbackToRanged_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    CombatBehaviorFallbackToRanged_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter

// @f4 0x141102040
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorCloseMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextCloseMovement behaviors run in.  src: RTTI
class CombatBehaviorContextCloseMovement {
public:
    // CombatBehaviorContextCloseMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCloseMovement_Enter();
    void Enter() { CombatBehaviorContextCloseMovement_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextCloseMovement* context = object.Get<CombatBehaviorContextCloseMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend_u_int(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorCloseMovement

// @f4 0x1411020f0
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorCloseMovement {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextCloseMovement
{
public:
    ~CombatBehaviorContextCloseMovement();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 16;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_1411020f0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_1411020f0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1411020f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextCloseMovement>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorCloseMovement

// @f4 0x141102170
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCloseMovement {
// Slot 3 of the CombatBehavior tree-node base vtable (RTTI): reduces the
// signed value at +0x0C of the node it is given by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCloseMovement(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCloseMovement(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCloseMovement

// @f4 0x141102180
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Exit {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Exit(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Exit

// @f4 0x1411021c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Exit {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Exit(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Exit

// @f4 0x141102200
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Exit {
// CombatBehaviorMovementIdle's override of virtual function slot 3 of
// CombatBehaviorTreeNodeObjectBase (src: RTTI).
// Lowers a counter in the behavior data block by 8.
struct CBehaviorData {
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Exit(void* node, CBehaviorData* data)
{
    data->unk0C -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Exit

// @f4 0x141102210
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorCloseMovement {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorCloseMovement(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorCloseMovement

// @f4 0x141102290
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorCloseMovement {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorCloseMovement(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorCloseMovement

// @f4 0x1411022c0
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorCloseMovement_2 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorCloseMovement_2(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorCloseMovement_2

// @f4 0x1411022f0
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorCloseMovement {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorCloseMovement(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorCloseMovement

// @f4 0x141102300
namespace ns_CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorCloseMovement {
// Returns the object it was given (src: reasoned name).
void* CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorCloseMovement(void* object)
{
    return object;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorCloseMovement

// @f4 0x141102310
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorCloseMovement {
void CombatPathBuilderUtilities_GetBuilderType_CombatBehaviorCloseMovement();

void CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorCloseMovement(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatBehaviorCloseMovement();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorCloseMovement

// @f4 0x141102320
namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_GetClass {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_CombatBehaviorContextCloseMovement_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_GetClass

// @f4 0x141102350
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorCloseMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_16;
extern unsigned char CombatBehaviorTreeConditionalNode_type_16[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorCloseMovement();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorCloseMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_16 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_16 = CombatBehaviorTreeConditionalNode_local_static_guard_16 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_16, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorCloseMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_16;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorCloseMovement

// @f4 0x1411023b0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_64;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_52[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_64 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_64 = CombatBehaviorTreeNodeObjectBase_local_static_guard_64 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_52, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement);
    }
    return CombatBehaviorTreeNodeObjectBase_type_52;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement

// @f4 0x141102410
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_66;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_54[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_66 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_66 = CombatBehaviorTreeNodeObjectBase_local_static_guard_66 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_54, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_54;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement_2

// @f4 0x141102470
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_65;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_53[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_65 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_65 = CombatBehaviorTreeNodeObjectBase_local_static_guard_65 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_53, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_53;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCloseMovement_3

// @f4 0x1411024d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_67;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_55[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_67 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_67 = CombatBehaviorTreeNodeObjectBase_local_static_guard_67 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_55, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_55;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_GetClassType

// @f4 0x141102530
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_6;
extern uint32_t CombatPathRequestGeneric_uiclassType_6;
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_141102530()
{
    if (!(CombatPathRequestGeneric_local_static_guard_6 & 1)) {
        CombatPathRequestGeneric_local_static_guard_6 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&goalHash, "CombatPathingGoalPolicyRetreat", 0, 0);
            CombatPathingGoalPolicyRetreat_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_6 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_6;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement

// @f4 0x141102610
namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement {
extern uint32_t CombatPathT_local_static_guard_25;
extern uint32_t CombatPathT_uiclassType_25;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorCloseMovement()
{
    if ((CombatPathT_local_static_guard_25 & 1) == 0) {
        CombatPathT_local_static_guard_25 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_25 = id;
        return id;
    }
    return CombatPathT_uiclassType_25;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement

// @f4 0x1411026a0
namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement_2 {
extern uint32_t CombatPathT_local_static_guard_27;
extern uint32_t CombatPathT_uiclassType_27;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorCloseMovement_2()
{
    if ((CombatPathT_local_static_guard_27 & 1) == 0) {
        CombatPathT_local_static_guard_27 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_27 = id;
        return id;
    }
    return CombatPathT_uiclassType_27;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement_2

// @f4 0x141102730
namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement_3 {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_26;
extern uint32_t CombatPathT_local_static_guard_26;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorCloseMovement_3()
{
    if ((CombatPathT_local_static_guard_26 & 1) == 0) {
        CombatPathT_local_static_guard_26 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_26 = CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_26;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement_3

// @f4 0x1411027e0
namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement_4 {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();

extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathT_local_static_guard_28;
extern uint32_t CombatPathT_uiclassType_28;

inline uint32_t GetCombatPathTypeID()
{
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// src: STRING "CombatPathDestinationNone" (type id combined from the base path type and the destination name)
uint32_t CombatPathDestinationNone_GetTypeID()
{
    if (!(CombatPathT_local_static_guard_28 & 1)) {
        CombatPathT_local_static_guard_28 |= 1;
        CombatPathT_uiclassType_28 = GetCombatPathTypeID() ^ GetCombatPathDestinationNoneNameID() ^ CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
    }
    return CombatPathT_uiclassType_28;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorCloseMovement_4

// @f4 0x141102890
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_6;
extern uint32_t CombatPathingRequestGeneric_uiclassType_6;
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char string_952[];
extern "C" const char string_537[];
extern "C" const char string_523[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyRetreat_GetClassType_uiclassType = StringHash(string_952);
    }
    return CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(string_537);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_6 & 1)) {
        CombatPathingRequestGeneric_local_static_guard_6 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_6 = StringHash(string_523) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_6;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement

// @f4 0x1411029a0
namespace ns_CombatApproachTargetPathController_GetClassType {
extern uint32_t CombatApproachTargetPathController_GetClassType_local_static_guard, CombatApproachTargetPathController_GetClassType_uiclassType;
extern const char string_951[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatApproachTargetPathController; caches the registered type ID.
uint32_t CombatApproachTargetPathController_GetClassType() {
    if (!(CombatApproachTargetPathController_GetClassType_local_static_guard & 1)) {
        CombatApproachTargetPathController_GetClassType_local_static_guard |= 1;
        return CombatApproachTargetPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_951);
    }
    return CombatApproachTargetPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatApproachTargetPathController_GetClassType

// @f4 0x1411029e0
namespace ns_CombatPathingGoalPolicyRetreat_GetClassType {
extern "C" int32_t BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void* out, const char* name, uint32_t r8d, uint32_t r9d);
extern "C" uint32_t CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard;
extern "C" int32_t CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;

extern "C" int32_t CombatPathingGoalPolicyRetreat_GetClassType()
{
    if ((CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard & 1) == 0) {
        CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard |= 1;
        int32_t value = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&value, "CombatPathingGoalPolicyRetreat", 0, 0);
        CombatPathingGoalPolicyRetreat_GetClassType_uiclassType = value;
    }
    return CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyRetreat_GetClassType

// @f4 0x141102a80
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorCloseMovement {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_141102a80()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorCloseMovement

// @f4 0x141102ad0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorCloseMovement {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_952[];
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorCloseMovement(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_952, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyRetreat_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorCloseMovement

// @f4 0x141102b50
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorCloseMovement_2 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_952[];
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorCloseMovement_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyRetreat_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_952, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyRetreat_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyRetreat_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorCloseMovement_2

// @f4 0x1411037a0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement {
void CombatPathT_GetClassType_CombatBehaviorCloseMovement();

void CombatPathT_GetObjectType_CombatBehaviorCloseMovement(void)
{
    CombatPathT_GetClassType_CombatBehaviorCloseMovement();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement

// @f4 0x1411037b0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement_2 {
void CombatPathT_GetClassType_CombatBehaviorCloseMovement_2();

void CombatPathT_GetObjectType_CombatBehaviorCloseMovement_2(void)
{
    CombatPathT_GetClassType_CombatBehaviorCloseMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement_2

// @f4 0x1411037c0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement_3 {
void CombatPathT_GetClassType_CombatBehaviorCloseMovement_3();

void CombatPathT_GetObjectType_CombatBehaviorCloseMovement_3(void)
{
    CombatPathT_GetClassType_CombatBehaviorCloseMovement_3();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement_3

// @f4 0x1411037d0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement_4 {
void CombatPathT_GetClassType_CombatBehaviorCloseMovement_4();

void CombatPathT_GetObjectType_CombatBehaviorCloseMovement_4(void)
{
    CombatPathT_GetClassType_CombatBehaviorCloseMovement_4();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorCloseMovement_4

// @f4 0x1411037e0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatBehaviorCloseMovement(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 264;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement

// @f4 0x141103850
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_2 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_2(void* a1, int a2)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_2

// @f4 0x1411038c0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_3 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0xb0];
    uint8_t unknown0b0;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_3(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown0b0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_3

// @f4 0x141103930
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_4 {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_4(void* a1, int a2)
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = CombatPathDestinationNone_GetClassType_local_static_guard | 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }

    if (CombatPathDestinationNone_GetClassType_uiclassType != a2 || a1 == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(a1) + 0x78;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorCloseMovement_4

// @f4 0x1411039a0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatBehaviorCloseMovement(SomeObject* object, uint32_t kind)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement

// @f4 0x1411039e0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_2 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_2(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_2

// @f4 0x141103a20
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_3 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_3(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_3

// @f4 0x141103a60
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_4 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_4(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorCloseMovement_4

// @f4 0x141103aa0
namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorCloseMovement(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement

// @f4 0x141103ab0
namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement_2 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorCloseMovement_2(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement_2

// @f4 0x141103ac0
namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement_3 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorCloseMovement_3() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement_3

// @f4 0x141103b00
namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement_4 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorCloseMovement_4() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorCloseMovement_4

// @f4 0x141103b50
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement

// @f4 0x141103b60
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_2 {
// CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_2: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_2(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_2

// @f4 0x141103b70
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_3 {
struct UnkObject {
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
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_3

// @f4 0x141103b80
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_4 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorCloseMovement_4

// @f4 0x141103b90
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorCloseMovement {
// The object whose first pointer this returns (src: reasoned name).
struct UnkObject
{
    void* unk00;
};

void* CombatPathRequest_GetRequest_CombatBehaviorCloseMovement(UnkObject* object)
{
    return object->unk00;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorCloseMovement

// @f4 0x141103ba0
namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorCloseMovement(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement

// @f4 0x141103bb0
namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement_2 {
// CombatPathT_GetRequest_CombatBehaviorCloseMovement_2: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatBehaviorCloseMovement_2(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement_2

// @f4 0x141103bc0
namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement_3 {
struct UnkObject {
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
    void* unk78;
};

void* CombatPathT_GetRequest_CombatBehaviorCloseMovement_3(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement_3

// @f4 0x141103bd0
namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement_4 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatBehaviorCloseMovement_4(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorCloseMovement_4

// @f4 0x141103be0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();

void CombatPathT_GetRequestType_CombatBehaviorCloseMovement(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement

// @f4 0x141103bf0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement_2 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();

void CombatPathT_GetRequestType_CombatBehaviorCloseMovement_2(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement_2

// @f4 0x141103c00
namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement_3 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();

void CombatPathT_GetRequestType_CombatBehaviorCloseMovement_3(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement_3

// @f4 0x141103c10
namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement_4 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();

void CombatPathT_GetRequestType_CombatBehaviorCloseMovement_4(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorCloseMovement_4

// @f4 0x141103c20
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorCloseMovement {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

struct Object
{
    uint8_t unknown000[0x1e8];
    uint8_t unknown1e8;
};

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorCloseMovement(Object* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1e8;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorCloseMovement

// @f4 0x141103ca0
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorCloseMovement_2 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_537[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorCloseMovement_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_537, 0, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorCloseMovement_2

// @f4 0x141103d60
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorCloseMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_16;
extern unsigned char CombatBehaviorTreeConditionalNode_type_16[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorCloseMovement();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorCloseMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_16 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_16 = CombatBehaviorTreeConditionalNode_local_static_guard_16 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_16, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorCloseMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_16;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorCloseMovement

// @f4 0x141103dc0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCloseMovement {
extern char CombatBehaviorTreeNodeObjectBase_type_52;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_64;
extern char atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement;
extern void BSFixedString_ctor_char(void*, const char*);
extern void atexit_atonexit(void*);

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCloseMovement()
{
    uint32_t fl = CombatBehaviorTreeNodeObjectBase_local_static_guard_64;
    if ((fl & 1) == 0) {
        fl |= 1;
        CombatBehaviorTreeNodeObjectBase_local_static_guard_64 = fl;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_52, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(&atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_52;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCloseMovement

// @f4 0x141103e20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_66;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_54[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_66 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_66 = CombatBehaviorTreeNodeObjectBase_local_static_guard_66 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_54, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_54;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_GetType

// @f4 0x141103e80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_65;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_53[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_65 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_65 = CombatBehaviorTreeNodeObjectBase_local_static_guard_65 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_53, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_53;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_GetType

// @f4 0x141103ee0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_67;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_55[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_67 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_67 = CombatBehaviorTreeNodeObjectBase_local_static_guard_67 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_55, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_55;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_GetType

// @f4 0x141103f40
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorCloseMovement {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement();

void CombatPathingRequestGeneric_GetType_CombatBehaviorCloseMovement(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorCloseMovement();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorCloseMovement

// @f4 0x141103f50
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorCloseMovement {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x141103f50
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCloseMovement>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorCloseMovement

// @f4 0x141103fb0
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorCloseMovement {
extern "C" uint8_t CombatPathingGoalPolicyRetreat_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorCloseMovement(Object* self, void* param)
{
    uint32_t result = CombatPathingGoalPolicyRetreat_IsGoal(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, param);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorCloseMovement

// @f4 0x141104020
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorCloseMovement_2 {
extern "C" uint8_t CombatPathingGoalPolicyRetreat_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorCloseMovement_2(Object* self, void* param)
{
    uint32_t result = CombatPathingGoalPolicyRetreat_IsGoal(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, param);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorCloseMovement_2

// @f4 0x141104180
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCloseMovement {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCloseMovement(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCloseMovement

// @f4 0x1411041b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_LoadGame {
class BGSLoadFormBuffer;
class CombatBehaviorCircleDistant;
class CombatBehaviorThread;

class CombatBehaviorStack {
public:
    void* pBuffer;
    unsigned char pad8[4];
    unsigned int uiSize;
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    unsigned char pad10[0x110];
    unsigned int uiStackPosition;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

extern "C" {
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* apStack, unsigned int aNewSize);
NiRefObject* CombatObjectT_Load_CombatObject(BGSLoadFormBuffer* apLoadGameBuffer);
}

template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// src: PC_PDB_2019 0x1411041b0
template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    unsigned int newSize = apThread->Stack.uiSize + 8;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);
    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;
    void* pSlot = (unsigned char*)apThread->Stack.pBuffer + oldSize;
    if (pSlot != nullptr)
        *(unsigned __int64*)pSlot = 0;
    NiRefObject** pFrame = (NiRefObject**)((unsigned char*)apThread->Stack.pBuffer + apThread->uiStackPosition);
    NiRefObject* pNew = CombatObjectT_Load_CombatObject(apLoadGameBuffer);
    NiRefObject* pOld = *pFrame;
    if (pOld != pNew)
    {
        if (pNew != nullptr)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        *pFrame = pNew;
        if (pOld != nullptr)
        {
            int newRefCount = _InterlockedDecrement(&pOld->m_uiRefCount);
            if (newRefCount == 0)
                pOld->DeleteThis();
        }
    }
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_LoadGame

// @f4 0x141104230
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_LoadGame {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>, virtual slot 7)
struct CombatBehaviorFallbackToRanged_141104230
{
    CombatBehaviorFallbackToRanged_141104230() throw() { first = 0; low = -3.402823466e+38f; high = -3.402823466e+38f; }

    void* first;                    // 0x00
    float low;                      // 0x08
    float high;                     // 0x0C
};

class Counted
{
public:
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct BehaviorStack
{
    char* data;                     // 0x000
    uint32_t pad08;
    uint32_t top;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                 // 0x120
};

struct Frame
{
    Counted* target;      // 0x00
    char next[8];                   // 0x08
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t size);
Counted* CombatObjectT_Load_CombatObject(void* argument);
void AITimer_LoadGame(void* next, void* argument);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_LoadGame(void* node, BehaviorStack* stack, void* argument)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorFallbackToRanged_141104230);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorFallbackToRanged_141104230;
    Frame* frame = (Frame*)(stack->data + stack->frame);
    Counted* object = CombatObjectT_Load_CombatObject(argument);

    Counted* old = frame->target;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        frame->target = object;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    AITimer_LoadGame(frame->next, argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_LoadGame

// @f4 0x1411042d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorIdle_ctor(void* element, float value);
void CombatBehaviorIdle_LoadGame(void* pointer, void* source);

extern float real_3e800000;

struct Element
{
    float unknown000;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorIdle_ctor(element, real_3e800000);
    }
    CombatBehaviorIdle_LoadGame(object->base + object->unknown120, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_LoadGame

// @f4 0x1411043d0
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorCloseMovement {
struct Object;

struct Member8_Object
{
	char data[0x18];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member20_Object k20;
};

void CombatPathRequest_LoadGame_CombatBehaviorCloseMovement();
void CombatPathingGoalPolicyRetreat_LoadGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathRequestGeneric_LoadGame_CombatBehaviorCloseMovement(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathRequest_LoadGame_CombatBehaviorCloseMovement();
	CombatPathingGoalPolicyRetreat_LoadGame(&apThis->k8, auiArg1);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k20, auiArg1);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorCloseMovement

// @f4 0x141104410
namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141104410
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement

// @f4 0x141104580
namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement_2 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141104580
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement_2

// @f4 0x1411046f0
namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement_3 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411046f0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement_3

// @f4 0x141104860
namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement_4 {
// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager

// src: symbol map (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141104860
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    if (this->eState == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->eState == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorCloseMovement_4

// @f4 0x1411049d0
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorCloseMovement {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_LoadGame(Object* self);
void CombatPathingGoalPolicyRetreat_LoadGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_LoadGame(void* self, void* arg);

void CombatPathingRequestGeneric_LoadGame_CombatBehaviorCloseMovement(Object* self, void* arg)
{
    CombatPathingRequest_LoadGame(self);
    CombatPathingGoalPolicyRetreat_LoadGame((char*)self + 0x168, arg);
    CombatPathingSearchPolicyStandard_LoadGame((char*)self + 0x180, arg);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorCloseMovement

// @f4 0x141104a10
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorCloseMovement {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorCloseMovement(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorCloseMovement(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorCloseMovement

// @f4 0x141104be0
namespace ns_CombatPathRequest_Queue_CombatBehaviorCloseMovement {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue_CombatBehaviorCloseMovement(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg2, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorCloseMovement

// @f4 0x141104c30
namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::QueueRequest  // src: PDB 1.10.155

struct CombatPathRequest
{
    void** __vftable;            // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct PathRequestPtr
{
    CombatPathRequest* pPtr;     // +0x00
};

struct CombatPathOwner
{
    char pad_0x00[0xd0];
    PathRequestPtr spRequest;    // +0xd0
};

extern void* BSTSingletonSDMBase_pinstanceS_112;

bool __fastcall CombatPathManager_QueuePath(void* manager, void* path, const PathRequestPtr* request); // CombatPathManager::QueuePath // src: PDB 1.10.155

bool __fastcall CombatPathT_QueueRequest_CombatBehaviorCloseMovement(CombatPathOwner* self)
{
    PathRequestPtr request;
    request.pPtr = self->spRequest.pPtr;

    if (request.pPtr != nullptr)
        _InterlockedIncrement(&request.pPtr->m_uiRefCount);

    bool queued = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &request);

    CombatPathRequest* released = request.pPtr;
    if (released != nullptr && _InterlockedDecrement(&released->m_uiRefCount) == 0)
        ((void(__fastcall*)(CombatPathRequest*, int))released->__vftable[0])(released, 1);

    return queued;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement

// @f4 0x141104c90
namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement_2 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorCloseMovement_2(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement_2

// @f4 0x141104cf0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement_3 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorCloseMovement_3(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement_3

// @f4 0x141104d50
namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement_4 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorCloseMovement_4(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorCloseMovement_4

// @f4 0x141104df0
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorCloseMovement {
uint64_t CombatStaticBlackboard_SaveGame_CombatBehaviorCloseMovement(uint64_t, uint64_t);
uint64_t CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorCloseMovement(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    CombatStaticBlackboard_SaveGame_CombatBehaviorCloseMovement((static_cast<uint64_t>(value1) + value2), arg3);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2) + 0x8);
    return CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, value6);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorCloseMovement

// @f4 0x141104e40
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCloseMovement {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCloseMovement()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCloseMovement

// @f4 0x141104e50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_SaveGame {
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_SaveGame

// @f4 0x141104e70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_SaveGame {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFallbackToRanged {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFallbackToRanged's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorFallbackToRanged* object = thread->GetObject<CombatBehaviorFallbackToRanged>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject00);
    object->aiTimer08.SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_SaveGame

// @f4 0x141104eb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorIdle_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorIdle_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_SaveGame

// @f4 0x141104ed0
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorCloseMovement {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorCloseMovement(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorCloseMovement

// @f4 0x141104f30
namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement {
// Reference-counted object: vtable at +0x00, reference count at +0x08.
struct RefCounted {
    void** vtable;
    long referenceCount;
};

// Holder of one counted reference, copied in and released at scope end.
struct ReferenceHolder {
    RefCounted* object;
};

// Local scope object built from the key argument.
struct ScopeObject {
    void** vtable;
    uint8_t unk_08[0x8];
};

void PathingStreamSaveGame_ctor(ScopeObject* scope, void* key);
void PathingStreamSaveGame_dtor(ScopeObject* scope);
void CombatPathingGoalPolicyRetreat_SaveGame(void* member, void* key);
int CombatPathingSearchPolicyStandard_SaveGame(void* member, void* key);

struct Owner {
    ReferenceHolder holder;      // +0x00
    uint8_t unk_08[0x18];        // +0x08
    uint8_t unk_20[0x10];        // +0x20
};

// Generic per-owner step: copies the held reference, calls the scope object's slot 12, then forwards.
int CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(Owner* owner, void* key)
{
    {
        ScopeObject scope;
        PathingStreamSaveGame_ctor(&scope, key);

        ReferenceHolder copy;
        copy.object = owner->holder.object;
        if (copy.object != 0) {
            _InterlockedIncrement(&copy.object->referenceCount);
        }

        reinterpret_cast<void (*)(ScopeObject*, ReferenceHolder*)>(scope.vtable[12])(&scope, &copy);

        RefCounted* held = copy.object;
        if (held != 0) {
            if (_InterlockedDecrement(&held->referenceCount) == 0) {
                reinterpret_cast<void (*)(RefCounted*, int)>(held->vtable[0])(held, 1);
            }
        }

        PathingStreamSaveGame_dtor(&scope);
    }
    CombatPathingGoalPolicyRetreat_SaveGame(&owner->unk_08, key);
    return CombatPathingSearchPolicyStandard_SaveGame(&owner->unk_20, key);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement

// @f4 0x141104fc0
namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorCloseMovement(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement

// @f4 0x141105090
namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement_2 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorCloseMovement_2(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement_2

// @f4 0x141105160
namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement_3 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorCloseMovement_3(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement_3

// @f4 0x141105230
namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement_4 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorCloseMovement_4(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorCloseMovement(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorCloseMovement_4

// @f4 0x141105300
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorCloseMovement {
struct Object
{
    void* unk00;
};

void CombatPathingRequest_SaveGame(Object* self);
void CombatPathingGoalPolicyRetreat_SaveGame(void* self, void* arg);
void CombatPathingSearchPolicyStandard_SaveGame(void* self, void* arg);

void CombatPathingRequestGeneric_SaveGame_CombatBehaviorCloseMovement(Object* self, void* arg)
{
    CombatPathingRequest_SaveGame(self);
    CombatPathingGoalPolicyRetreat_SaveGame((char*)self + 0x168, arg);
    CombatPathingSearchPolicyStandard_SaveGame((char*)self + 0x180, arg);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorCloseMovement

// @f4 0x141105340
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorCloseMovement {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorCloseMovement(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorCloseMovement

// @f4 0x141105400
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorCloseMovement {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyRetreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141105400
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorCloseMovement

// @f4 0x141105570
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorCloseMovement_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyRetreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141105570
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorCloseMovement_2

// @f4 0x141105960
namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorCloseMovement(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement

// @f4 0x141105970
namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement_2 {
// Destination state object; only its address is taken here.
struct PathTarget
{
    void* unk00;   // 0x00
};

// Path object whose destination state begins at 0xd0.
struct PathObject
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    PathTarget target;   // 0x0d0
};

// Points the path's destination state at a fresh state.
void CombatPathDestinationNone_SetupRequest(PathTarget* destination, PathObject* owner);

// Resets the destination state of the path.
void CombatPathT_SetupDestination_CombatBehaviorCloseMovement_2(PathObject* self)
{
    CombatPathDestinationNone_SetupRequest(&self->target, self);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement_2

// @f4 0x141105980
namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement_3 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorCloseMovement_3(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement_3

// @f4 0x141105990
namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement_4 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorCloseMovement_4(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorCloseMovement_4

// @f4 0x1411059a0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorCloseMovement {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorCloseMovement()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorCloseMovement

// @f4 0x1411059b0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorCloseMovement()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement

// @f4 0x1411059c0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement_2 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorCloseMovement_2()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement_2

// @f4 0x1411059d0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement_3 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorCloseMovement_3()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement_3

// @f4 0x1411059e0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement_4 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorCloseMovement_4()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorCloseMovement_4

// @f4 0x1411059f0
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorCloseMovement {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct GoalPol {
    uint64_t f00;
    NiPoint3 pos;
    float f14;
};
struct SearchPol {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" GoalPol* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyRetreat(CombatNavmeshSearch* search);
extern "C" SearchPol* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatNavmeshSearch* search);

struct SetupReq {
    uint8_t unk00[0x168];
    GoalPol goal;
    SearchPol searchPol;

    bool SetupSearch(CombatNavmeshSearch* search);
};

bool SetupReq::SetupSearch(CombatNavmeshSearch* search) {
    bool ok = CombatPathingRequest_SetupSearch(this, search);
    if (ok) {
        GoalPol* dstGoal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyRetreat(search);
        if (dstGoal) {
            *dstGoal = goal;
        }
        SearchPol* dstSearch = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(search);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorCloseMovement

// @f4 0x141105b80
namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorCloseMovement(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorCloseMovement(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement

// @f4 0x141105b90
namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement_2 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorCloseMovement_2(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorCloseMovement(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement_2

// @f4 0x141105ba0
namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement_3 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorCloseMovement_3(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorCloseMovement(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement_3

// @f4 0x141105bb0
namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement_4 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorCloseMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorCloseMovement_4(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorCloseMovement(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorCloseMovement_4

// @f4 0x141105bc0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorCloseMovement {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorCloseMovement(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorCloseMovement

// @f4 0x141105c10
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorCloseMovement_2 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorCloseMovement_2(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorCloseMovement_2

// @f4 0x141105c60
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCloseMovement {
struct LoadContext;

extern __declspec(thread) LoadContext* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend_void(LoadContext* context);

void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCloseMovement()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCloseMovement

// @f4 0x141105c90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Update {
void CombatBehaviorCircleDistant_Update(void *adjusted);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Update(void *, void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t offset = *reinterpret_cast<const uint32_t *>(bytes + 0x120);
  char *base = static_cast<char *>(*reinterpret_cast<void **>(object));
  CombatBehaviorCircleDistant_Update(base + offset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Update

// @f4 0x141105ca0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFallbackToRanged_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Update(BehaviorThread* thread)
{
    CombatBehaviorFallbackToRanged_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Update

// @f4 0x141105cb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Update(BehaviorThread* thread)
{
    CombatBehaviorIdle_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Update

// @f4 0x141105cc0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorCloseMovement {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_CloseMovement_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorCloseMovement

// @f4 0x141105cf0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorCloseMovement(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement

// @f4 0x141105d20
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_2 {
struct CombatPathRetreat {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;

    int GetResult() const
    {
        if (state == 2 && (flags & 1))
            return 2;
        return 0;
    }

    void CombatPath_Restart();
    void CombatPath_SetState(int reason);
    void CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_2();
};

// Dispatches on the request result: 1 passes code 6 to CombatPath_SetState, 2 calls CombatPath_Restart.
void CombatPathRetreat::CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_2()
{
    switch (GetResult()) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_2

// @f4 0x141105d50
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_3 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_3(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_3

// @f4 0x141105d80
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_4 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_4(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorCloseMovement_4

// @f4 0x141105db0
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorCloseMovement {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorCloseMovement: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorCloseMovement(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorCloseMovement

// @f4 0x141105dc0
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorCloseMovement {
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorCloseMovement: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorCloseMovement(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorCloseMovement

// @f4 0x141105dd0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCloseMovement {
// CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCloseMovement: a filter's test of an object: true when both CombatBehaviorNode_Validate and ConditionalChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool ConditionalChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCloseMovement(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCloseMovement(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!ConditionalChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCloseMovement

// @f4 0x141105e10
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Validate {
class CombatBehaviorCircleDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircleDistant_Validate

// @f4 0x141105e20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Validate {
class CombatBehaviorFallbackToRanged;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallbackToRanged_Validate

// @f4 0x141105e30
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Validate {
class CombatBehaviorMovementIdle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementIdle_Validate

// @f4 0x142abcef0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorCloseMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorCloseMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorCloseMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorCloseMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorCloseMovement

// @f4 0x142abcf20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorCloseMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorCloseMovement()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorCloseMovement

// @f4 0x142abcf30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement

// @f4 0x142abcf40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2

// @f4 0x142abcf50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3

// @f4 0x142abcf60
namespace ns_init_CloseMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCloseMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCloseMovement CloseMovementTree;
// vtable of CombatBehaviorTreeCloseMovement (src: RTTI)
extern const void* const CombatBehaviorTreeCloseMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_CloseMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "CloseMovement": dynamic initializer of the global CombatBehaviorTreeCloseMovement
void InitCombatBehaviorTreeCloseMovement()
{
    CombatBehaviorTree_ctor(&CloseMovementTree, "CloseMovement");
    CloseMovementTree.vtable = CombatBehaviorTreeCloseMovement_vftable;
    atexit_atonexit(atexit_CloseMovementTree);
}
}   // namespace ns_init_CloseMovementTree

// @f4 0x142abcfa0
namespace ns_init_DEG_15_CombatBehaviorCloseMovement {
extern float DEG_1_CombatBehaviorCloseMovement;
extern float DEG_15_CombatBehaviorCloseMovement;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorCloseMovement()
{
    DEG_15_CombatBehaviorCloseMovement = DEG_1_CombatBehaviorCloseMovement * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorCloseMovement

// @f4 0x142abcfc0
namespace ns_init_DEG_1_CombatBehaviorCloseMovement {
extern float DEG_TO_RAD_CombatBehaviorCloseMovement;
extern float DEG_1_CombatBehaviorCloseMovement;

void init_DEG_1_CombatBehaviorCloseMovement()
{
    DEG_1_CombatBehaviorCloseMovement = DEG_TO_RAD_CombatBehaviorCloseMovement;
}
}   // namespace ns_init_DEG_1_CombatBehaviorCloseMovement

// @f4 0x142abcfe0
namespace ns_init_DEG_360_CombatBehaviorCloseMovement {
extern float DEG_1_CombatBehaviorCloseMovement;
extern float DEG_360_CombatBehaviorCloseMovement;

// Derives one global setting from another at startup.
void init_DEG_360_CombatBehaviorCloseMovement()
{
    DEG_360_CombatBehaviorCloseMovement = DEG_1_CombatBehaviorCloseMovement * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatBehaviorCloseMovement

// @f4 0x142abd000
namespace ns_init_DEG_60_CombatBehaviorCloseMovement {
extern float DEG_1_CombatBehaviorCloseMovement;
extern float DEG_60_CombatBehaviorCloseMovement;

// Derives one global setting from another at startup.
void init_DEG_60_CombatBehaviorCloseMovement()
{
    DEG_60_CombatBehaviorCloseMovement = DEG_1_CombatBehaviorCloseMovement * 60.0f;
}
}   // namespace ns_init_DEG_60_CombatBehaviorCloseMovement

// @f4 0x142abd020
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorCloseMovement {
extern unsigned char EmptyIdentifierSC_CombatBehaviorCloseMovement[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorCloseMovement()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorCloseMovement, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorCloseMovement

// @f4 0x142abd030
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorCloseMovement {
extern float fHk2BSScaleSC_CombatBehaviorCloseMovement;
extern float fBS2HkScaleSC_CombatBehaviorCloseMovement;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorCloseMovement()
{
    fBS2HkScaleSC_CombatBehaviorCloseMovement = 1.0f / fHk2BSScaleSC_CombatBehaviorCloseMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorCloseMovement

// @f4 0x142abd050
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorCloseMovement {
extern float DEG_15_CombatBehaviorCloseMovement;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorCloseMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorCloseMovement()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorCloseMovement = DEG_15_CombatBehaviorCloseMovement;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorCloseMovement

// @f4 0x142abd070
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorCloseMovement {
extern float DEG_1_CombatBehaviorCloseMovement;
extern float fSmallAngleS_CombatBehaviorCloseMovement;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorCloseMovement()
{
    fSmallAngleS_CombatBehaviorCloseMovement = DEG_1_CombatBehaviorCloseMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorCloseMovement

// @f4 0x142abd090
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorCloseMovement {
extern float DEG_1_CombatBehaviorCloseMovement;
extern float fSmallAngleSpeedS_CombatBehaviorCloseMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorCloseMovement()
{
    fSmallAngleSpeedS_CombatBehaviorCloseMovement = DEG_1_CombatBehaviorCloseMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorCloseMovement

// @f4 0x142abd0b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorCloseMovement {
extern float fBS2HkScaleSC_CombatBehaviorCloseMovement;
extern float vBS2HkScaleSC_CombatBehaviorCloseMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorCloseMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorCloseMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorCloseMovement()
{
	vBS2HkScaleSC_CombatBehaviorCloseMovement = fBS2HkScaleSC_CombatBehaviorCloseMovement;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorCloseMovement = fBS2HkScaleSC_CombatBehaviorCloseMovement;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorCloseMovement = fBS2HkScaleSC_CombatBehaviorCloseMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorCloseMovement

// @f4 0x142abd0e0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorCloseMovement {
extern float fHk2BSScaleSC_CombatBehaviorCloseMovement;
extern float vHk2BSScaleSC_CombatBehaviorCloseMovement;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorCloseMovement;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorCloseMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorCloseMovement()
{
	vHk2BSScaleSC_CombatBehaviorCloseMovement = fHk2BSScaleSC_CombatBehaviorCloseMovement;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorCloseMovement = fHk2BSScaleSC_CombatBehaviorCloseMovement;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorCloseMovement = fHk2BSScaleSC_CombatBehaviorCloseMovement;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorCloseMovement

// @f4 0x142bebe50
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorCloseMovement {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorCloseMovement

// @f4 0x142bebeb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement

// @f4 0x142bebec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_2

// @f4 0x142bebed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorCloseMovement_3

// @f4 0x142bebee0
namespace ns_atexit_CloseMovementTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CloseMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_CloseMovementTree() { CombatBehaviorTree_dtor(&CloseMovementTree); }
}   // namespace ns_atexit_CloseMovementTree

// @f4 0x142bebef0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorCloseMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_16;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorCloseMovement() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_16); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorCloseMovement

// @f4 0x142bebf00
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_52;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_52); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement

// @f4 0x142bebf10
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_54;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_54); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_2

// @f4 0x142bebf20
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_53;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_53); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_3

// @f4 0x142bebf30
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_55;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_4() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_55); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCloseMovement_4
