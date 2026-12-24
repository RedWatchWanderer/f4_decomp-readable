// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include <float.h>

// @f4 0x14253afe0
namespace ns_MovementPlannerArbiter_ctor {
class MovementArbiter;
class MovementPlannerArbiter;
struct MovementPlannerManager;

extern const void* MovementPlannerArbiter_vftable[];
extern const void* MovementPlannerArbiter_vftable_2[];

MovementArbiter* MovementArbiter_ctor(MovementPlannerArbiter* self);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
MovementPlannerManager* BSTSingletonImplicit_QInstance_MovementPlannerArbiter();

struct ArbitrationState
{
    uint32_t count;
    bool enabled;

    void Init()
    {
        count = 0;
        enabled = true;
    }
};

struct PlannerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// MovementArbiter base at +0x00, IMovementPlannerSetArbitration interface at +0x18.
class MovementPlannerArbiter
{
public:
    const void* const* vtable;
    uint32_t unk08;
    void* unk10;
    const void* const* arbitrationVtable;
    ArbitrationState state;
    uint32_t unk28;
    PlannerArray planners;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    MovementPlannerManager* manager;

    MovementPlannerArbiter* MovementPlannerArbiter_ctor();
};

// Constructor: builds the MovementArbiter base, installs both vtables, clears the
// state and the planner array, and caches the planner manager singleton.
MovementPlannerArbiter* MovementPlannerArbiter::MovementPlannerArbiter_ctor()
{
    MovementArbiter_ctor(this);
    vtable = MovementPlannerArbiter_vftable;
    arbitrationVtable = MovementPlannerArbiter_vftable_2;
    state.Init();
    unk28 = 0;
    planners.Construct();
    unk48 = 0;
    unk50 = 0;
    unk58 = 0;
    unk60 = 0;
    manager = BSTSingletonImplicit_QInstance_MovementPlannerArbiter();
    return this;
}
}   // namespace ns_MovementPlannerArbiter_ctor

// @f4 0x14253b060
namespace ns_MovementPlannerArbiter_dtor {
extern const unsigned char IMovementPlannerSetArbitration_vftable[];
extern const unsigned char MovementPlannerArbiter_vftable[];
extern const unsigned char MovementPlannerArbiter_vftable_2[];
extern unsigned char IMovementPlannerSetArbitration_TypeString[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void IMovementInterface_dtor(void*);
void MovementArbiter_dtor(void*);

struct ArbitrationScheme {
    const void* const* vftable;
    volatile long refCount;
};

typedef void (__fastcall *SchemeDtr)(ArbitrationScheme*, int);

struct RegisterInterface {
    const void* const* vftable;
};

typedef void (__fastcall *UnregisterInterfaceFn)(RegisterInterface*, const unsigned char*);

struct AgentsArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct MovementPlannerArbiter {
    const void* vftableArbiter;
    unsigned int refCount;
    const void* pMovementState;
    const void* vftableSetArbitration;
    float timeSinceLastUnblockedTranslation;
    bool arbitrateResults;
    unsigned int myID;
    AgentsArray agents;
    ArbitrationScheme* spTranslation;
    ArbitrationScheme* spAngle;
    ArbitrationScheme* spParameters;
    RegisterInterface* pRegisterInterface;
    void* pDataTracker;
};

// MovementPlannerArbiter::~MovementPlannerArbiter  // src: PDB 1.10.155
void MovementPlannerArbiter_dtor(MovementPlannerArbiter* self)
{
    self->vftableArbiter = MovementPlannerArbiter_vftable;
    self->vftableSetArbitration = MovementPlannerArbiter_vftable_2;

    RegisterInterface* registerInterface = self->pRegisterInterface;
    if (registerInterface != nullptr)
    {
        UnregisterInterfaceFn unregister =
            (UnregisterInterfaceFn)registerInterface->vftable[4];
        unregister(registerInterface, IMovementPlannerSetArbitration_TypeString);
        self->pRegisterInterface = nullptr;
    }

    ArbitrationScheme* scheme = self->spParameters;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spAngle;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    scheme = self->spTranslation;
    if (scheme != nullptr && _InterlockedDecrement(&scheme->refCount) == 0)
        ((SchemeDtr)scheme->vftable[0])(scheme, 1);

    if (self->agents.allocator.data != nullptr)
    {
        self->agents.allocator.Deallocate();
        self->agents.base.size = 0;
    }
    BSTArrayBase_dtor(&self->agents.base);
    BSTArrayHeapAllocator_dtor(&self->agents.allocator);

    self->vftableSetArbitration = IMovementPlannerSetArbitration_vftable;
    IMovementInterface_dtor(&self->vftableSetArbitration);

    return MovementArbiter_dtor(self);
}
}   // namespace ns_MovementPlannerArbiter_dtor

// @f4 0x14253b150
namespace ns_MovementPlannerArbiter_GetPipelineStage {
extern char IMovementPlannerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementPlannerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementPlannerArbiter_GetPipelineStage() const
{
    return &IMovementPlannerAgent_StageString;
}
}   // namespace ns_MovementPlannerArbiter_GetPipelineStage

// @f4 0x14253b160
namespace ns_MovementPlannerArbiter_GetArbiterType {
extern int S4_MovementPlannerArbiter;
extern unsigned char typeString_MovementPlannerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerArbiter_QClassArbiterType_typeString();

void* MovementPlannerArbiter_GetArbiterType()
{
    if ((S4_MovementPlannerArbiter & 1) == 0)
    {
        S4_MovementPlannerArbiter = S4_MovementPlannerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerArbiter, "Planner Arbiter");
        atexit_atonexit(atexit_MovementPlannerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPlannerArbiter;
}
}   // namespace ns_MovementPlannerArbiter_GetArbiterType

// @f4 0x14253b1c0
namespace ns_MovementPlannerArbiter_QClassArbiterType {
extern int S4_MovementPlannerArbiter;
extern unsigned char typeString_MovementPlannerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerArbiter_QClassArbiterType_typeString();

void* MovementPlannerArbiter_QClassArbiterType()
{
    if ((S4_MovementPlannerArbiter & 1) == 0)
    {
        S4_MovementPlannerArbiter = S4_MovementPlannerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerArbiter, "Planner Arbiter");
        atexit_atonexit(atexit_MovementPlannerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementPlannerArbiter;
}
}   // namespace ns_MovementPlannerArbiter_QClassArbiterType

// @f4 0x14253b220
namespace ns_MovementPlannerArbiter_GetArbiterSaveType {
unsigned char MovementPlannerArbiter_GetArbiterSaveType()
{
    return 2;
}
}   // namespace ns_MovementPlannerArbiter_GetArbiterSaveType

// @f4 0x14253b230
namespace ns_MovementPlannerArbiter_QClassArbiterSaveType {
// Returns a small constant stage index.
unsigned char MovementPlannerArbiter_QClassArbiterSaveType()
{
    return 2;
}
}   // namespace ns_MovementPlannerArbiter_QClassArbiterSaveType

// @f4 0x14253b240
namespace ns_MovementPlannerArbiter_Activate {
struct RefObject
{
    virtual void unk00(int flags);
    long refCount;
};

struct Interface
{
    virtual void unk00();
    virtual uint32_t unk08();
};

struct Embedded
{
    virtual void unk00();
    virtual void unk08(RefObject** value);
    virtual void unk10(RefObject** value);
    virtual void unk18(RefObject** value);
    uint64_t field08;
};

struct Context
{
    void* unk00;
    void* field08;
    Interface* iface;
    Embedded embedded;
    uint32_t result;
};

struct Globals
{
    RefObject* field00;
    void* field08;
    RefObject* field10;
    RefObject* field18;
};

extern Globals* BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;

static inline void retain(RefObject** dest, RefObject* const* src)
{
    *dest = *src;
    if (*src)
        _InterlockedIncrement(&(*src)->refCount);
}

static inline void releaseRef(RefObject* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->unk00(1);
}

void MovementPlannerArbiter_Activate(Context* context)
{
    context->result = context->iface->unk08();

    RefObject* ref1;
    retain(&ref1, &BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->field00);
    context->embedded.unk08(&ref1);
    releaseRef(ref1);

    RefObject* ref2;
    retain(&ref2, &BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->field10);
    context->embedded.unk10(&ref2);
    releaseRef(ref2);

    RefObject* ref3;
    retain(&ref3, &BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS->field18);
    context->embedded.unk18(&ref3);
    releaseRef(ref3);
}
}   // namespace ns_MovementPlannerArbiter_Activate

// @f4 0x14253b340
namespace ns_MovementPlannerArbiter_Init {
struct Obj {
    char m_pad_0x0[0x20];
    int m_value;
};

void MovementPlannerArbiter_Init(Obj* self) { self->m_value = 0; }
}   // namespace ns_MovementPlannerArbiter_Init

// @f4 0x14253b350
namespace ns_MovementPlannerArbiter_RegisterWithController {
class MovementPlannerArbiter;

extern const void* IMovementPlannerSetArbitration_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPlannerArbiter's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface IMovementPlannerSetArbitration_TypeString, stored at +0x18.
void MovementPlannerArbiter_RegisterWithController(MovementPlannerArbiter* object, Registry* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry**>(bytes + 0x60) = registry;
    registry->Find(&IMovementPlannerSetArbitration_TypeString, bytes + 0x18);
}
}   // namespace ns_MovementPlannerArbiter_RegisterWithController

// @f4 0x14253b380
namespace ns_MovementPlannerArbiter_UnregisterWithController {
class MovementPlannerArbiter;

extern const void* IMovementPlannerSetArbitration_TypeString;

struct Registry {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPlannerArbiter's vtable); the function's name is not known. Withdraws the interface IMovementPlannerSetArbitration_TypeString from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void MovementPlannerArbiter_UnregisterWithController(MovementPlannerArbiter* object)
{
    Registry*& registry = *reinterpret_cast<Registry**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&IMovementPlannerSetArbitration_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementPlannerArbiter_UnregisterWithController

// @f4 0x14253b3c0
namespace ns_MovementPlannerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta {
class MovementPlannerArbiter;

void MovementPlannerArbiter_UpdateSmallDelta_MovementPlannerArbiter(MovementPlannerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementPlannerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x8 and +0x10) on to MovementPlannerArbiter_UpdateSmallDelta_MovementPlannerArbiter.
void MovementPlannerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta(MovementPlannerArbiter* object, char* record)
{
    MovementPlannerArbiter_UpdateSmallDelta_MovementPlannerArbiter(object, record + 0x8, record + 0x10);
}
}   // namespace ns_MovementPlannerArbiter_UpdateSmallDelta_MovementUpdateDataSmallDelta

// @f4 0x14253b3e0
namespace ns_MovementPlannerArbiter_UpdateLargeDelta {
struct Input
{
    char pad00[8];
    char data[1];               // 0x08
};

class Planner
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Plan(void* input);     // 0x18
};

struct PlannerArray
{
    Planner** data;       // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    bool empty() const { return !(size > 0); }
    Planner** begin() { return size == 0 ? 0 : data; }
    Planner** end() { return size == 0 ? 0 : data + size; }
};

class MovementPlannerArbiter
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void MovementPlannerArbiter_UpdateLargeDelta(Input* input);     // slot 9

    char pad08[0x30 - 0x08];
    PlannerArray planners;    // 0x30
};

void MovementPlannerArbiter::MovementPlannerArbiter_UpdateLargeDelta(Input* input)
{
    if (!planners.empty())
    {
        Planner** it = planners.begin();
        Planner** last = planners.end();
        for (; it != last; ++it)
            (*it)->Plan(input->data);
    }
}
}   // namespace ns_MovementPlannerArbiter_UpdateLargeDelta

// @f4 0x14253b450
namespace ns_MovementPlannerArbiter_AddAgent {
class BSFixedString;
struct IMovementPlannerAgent;

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    unsigned int Add(const T& aValue) {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        if (uiIndex != (unsigned int)-1) {
            ConstructItems<const T&>(uiIndex, 1, aValue);
        }
        return uiIndex;
    }

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual IMovementPlannerAgent* QueryArbiterInterface(const BSFixedString& arArbiterType);   // vtable +0x18
};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& QArbiterType() const;   // vtable +0x08

    uint8_t pad08[0x10];
};

class IMovementPlannerSetArbitration {
public:
    virtual ~IMovementPlannerSetArbitration();
};

class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t State;      // MovementPlannerArbiter::StateData
    unsigned int MyID;
    BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator> pAgentsA;
};

// src: PC_PDB_2019 0x14253b450
bool MovementPlannerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementPlannerAgent* pAgent = aspAgent->QueryArbiterInterface(QArbiterType());
        bAdded = pAgent != 0;
        if (bAdded) {
            pAgentsA.Add(pAgent);
        }
    }
    return bAdded;
}
}   // namespace ns_MovementPlannerArbiter_AddAgent

// @f4 0x14253b510
namespace ns_MovementPlannerArbiter_RemoveAgent {
struct Holder {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void* GetKey(void* id);
};

struct Obj {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x28];
    void** data;
    uint32_t capacity;
    uint32_t unk3C;
    BSTArrayBase base;
};

bool MovementPlannerArbiter_RemoveAgent(Obj* obj, Holder** h) {
    bool ok = false;
    Holder* p = *h;
    if (p) {
        void* key = p->GetKey(obj->GetId());
        ok = (key != 0);
        if (ok) {
            uint32_t size = obj->base.size;
            int32_t idx = -1;
            for (uint32_t i = 0; i < size && idx == -1; ++i) {
                if (obj->data[i] == key) {
                    idx = (int32_t)i;
                }
            }
            uint32_t moveCount = 1;
            if (size - (uint32_t)idx - 1 < moveCount) {
                moveCount = size - (uint32_t)idx - 1;
            }
            obj->base.MoveItems(obj->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(void*));
            obj->base.size--;
        }
    }
    return ok;
}
}   // namespace ns_MovementPlannerArbiter_RemoveAgent

// @f4 0x14253b5e0
namespace ns_MovementPlannerArbiter_RemoveAllAgents {
struct Obj {
    char m_pad_0x0[0x30];
    void* m_guard;
    char m_pad_0x38[0x8];
    int m_value;
};

void MovementPlannerArbiter_RemoveAllAgents(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace ns_MovementPlannerArbiter_RemoveAllAgents

// @f4 0x14253b600
namespace ns_MovementPlannerArbiter_SetTranslationArbitration {
// Intrusive-refcounted object: vtable at +0x00, atomic refcount at +0x08.
// src: reasoned name (refcount slot at +0x08 and virtual release at slot 0 in the setter).
struct RefCountedObject
{
    virtual void Release(int a_destroy) = 0;   // vtable slot 0
    volatile long refCount;                    // +0x08
};

// Owner of the intrusive pointer at +0x30.  src: reasoned name (MovementPlannerArbiter, virtual slot 1).
struct MovementPlannerArbiter14253b600
{
    void* m_standin00;
    void* m_standin08;
    void* m_standin10;
    void* m_standin18;
    void* m_standin20;
    void* m_standin28;
    RefCountedObject* m_currentPlan;   // +0x30

    // Installs a new intrusive-refcounted plan, releasing the previous one.
    // src: reasoned name (MovementPlannerArbiter virtual function slot 1).
    void SetCurrentPlan(RefCountedObject*& a_plan);
};

void MovementPlannerArbiter14253b600::SetCurrentPlan(RefCountedObject*& a_plan)
{
    RefCountedObject* pNew = a_plan;
    RefCountedObject* pOld = m_currentPlan;
    if (pNew == pOld)
        return;
    if (pNew)
        _InterlockedIncrement(&pNew->refCount);
    m_currentPlan = pNew;
    if (pOld)
    {
        if (_InterlockedDecrement(&pOld->refCount) == 0)
            pOld->Release(1);
    }
}
}   // namespace ns_MovementPlannerArbiter_SetTranslationArbitration

// @f4 0x14253b640
namespace ns_MovementPlannerArbiter_SetAngleArbitration {
class RefCounted
{
public:
    virtual ~RefCounted();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
};

class MovementPlannerArbiter
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void SetAngleArbitration(RefCounted* const& object);

    char pad08[0x38 - 0x08];
    RefCounted* target;   // 0x38
};

void MovementPlannerArbiter::SetAngleArbitration(RefCounted* const& object)
{
    RefCounted* old = target;
    RefCounted* incoming = object;
    if (incoming != old)
    {
        if (incoming)
            incoming->IncRef();
        target = incoming;
        if (old)
            old->DecRef();
    }
}
}   // namespace ns_MovementPlannerArbiter_SetAngleArbitration

// @f4 0x14253b680
namespace ns_MovementPlannerArbiter_SetMovementParametersArbitration {
class MovementPlannerArbiter;

struct Counted {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// src: RTTI (slot 3 of MovementPlannerArbiter's vtable); the function's name is not known. Stores the reference-counted
// pointer it is given at +0x40, taking a reference on it and releasing the old one.
void MovementPlannerArbiter_SetMovementParametersArbitration(MovementPlannerArbiter* object, Counted* const* source)
{
    Counted* incoming = *source;
    Counted*& slot = *reinterpret_cast<Counted**>(reinterpret_cast<char*>(object) + 0x40);
    Counted* old = slot;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeletingDestructor(1);
        }
    }
}
}   // namespace ns_MovementPlannerArbiter_SetMovementParametersArbitration

// @f4 0x14253b6c0
namespace ns_MovementPlannerArbiter_DoNotArbitrateNextFrame {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void MovementPlannerArbiter_DoNotArbitrateNextFrame(UnkObject* self) {
    self->unk0C = 0;
}
}   // namespace ns_MovementPlannerArbiter_DoNotArbitrateNextFrame

// @f4 0x14253b6d0
namespace ns_MovementPlannerArbiter_GetArbitrateNextFrame {
struct Getter {
    void* f00;
    int f08;
    unsigned char value0c;
};

unsigned char MovementPlannerArbiter_GetArbitrateNextFrame(Getter* self) {
    return self->value0c;
}
}   // namespace ns_MovementPlannerArbiter_GetArbitrateNextFrame

// @f4 0x14253b6e0
namespace ns_MovementPlannerArbiter_GetTimeSinceLastUnblockedTranslation {
// movss xmm0, dword ptr [rcx + 8]. // src: reasoned name

float MovementPlannerArbiter_GetTimeSinceLastUnblockedTranslation(void* self, void* a2)
{
    return *(float*)((char*)self + 8);
}
}   // namespace ns_MovementPlannerArbiter_GetTimeSinceLastUnblockedTranslation

// @f4 0x14253b6f0
namespace ns_MovementPlannerArbiter_SaveGame {
class MovementPlannerArbiter;

struct Stream {
    virtual void Unused0();
    virtual void WriteFloat(float value);
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void WriteFlag(bool value);
};

// src: RTTI (slot 13 of MovementPlannerArbiter's vtable); the function's name is not known. Writes the flag at +0x24
// and the float at +0x20 to the stream.
void MovementPlannerArbiter_SaveGame(MovementPlannerArbiter* object, Stream* stream)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    stream->WriteFlag(*reinterpret_cast<const bool*>(bytes + 0x24));
    stream->WriteFloat(*reinterpret_cast<const float*>(bytes + 0x20));
}
}   // namespace ns_MovementPlannerArbiter_SaveGame

// @f4 0x14253b730
namespace ns_MovementPlannerArbiter_LoadGame {
extern "C" void MovementPlannerArbiter_LoadGame(void* self, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func50)(void*, void*);
    reinterpret_cast<Func50>(vtable[0x50 / 8])(obj, p + 0x24);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    typedef void (*Func8)(void*, void*);
    reinterpret_cast<Func8>(vtable2[1])(obj, p + 0x20);
}
}   // namespace ns_MovementPlannerArbiter_LoadGame

// @f4 0x14253ccd0
namespace ns_MovementPlannerAgent_ctor {
extern void* MovementPlannerAgent_vftable[];
extern void* MovementPlannerAgent_vftable_2[];
void MovementAgent_ctor(void* apThis);

void** MovementPlannerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = MovementPlannerAgent_vftable;
	apThis[3] = MovementPlannerAgent_vftable_2;
	return apThis;
}
}   // namespace ns_MovementPlannerAgent_ctor

// @f4 0x14253cd10
namespace ns_MovementPlannerAgent_dtor {
// IMovementPlannerAgent subobject of MovementPlannerAgent: only its vtable is touched here
struct MovementPlannerAgent_IMovementPlannerAgent {
    const void* const* vtable;
};

// MovementPlannerAgent: a MovementAgent (vtable at +0) implementing IMovementPlannerAgent (vtable at +0x18).  src: RTTI
struct MovementPlannerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementPlannerAgent_IMovementPlannerAgent iface;
};

// vtables of MovementPlannerAgent and of its IMovementPlannerAgent subobject (src: RTTI)
extern const void* const MovementPlannerAgent_vftable[];
extern const void* const MovementPlannerAgent_vftable_2[];
// IMovementPlannerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementPlannerAgent_IMovementPlannerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementPlannerAgent* agent);

// src: RTTI: destructor of MovementPlannerAgent
void DestroyMovementPlannerAgent(MovementPlannerAgent* agent)
{
    agent->vtable = MovementPlannerAgent_vftable;
    agent->iface.vtable = MovementPlannerAgent_vftable_2;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace ns_MovementPlannerAgent_dtor

// @f4 0x14253cd50
namespace ns_MovementPlannerAgent_GetPipelineStageInterface {
extern "C" {
    extern const void* IMovementPlannerAgent_StageString;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* MovementPlannerAgent_GetPipelineStageInterface(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == IMovementPlannerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace ns_MovementPlannerAgent_GetPipelineStageInterface

// @f4 0x14253cd70
namespace ns_MovementPlannerAgent_GetPlannerAgentType {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementPlannerAgent_GetPlannerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace ns_MovementPlannerAgent_GetPlannerAgentType

// @f4 0x14253cd90
namespace ns_MovementPlannerAgentReturnDataSmallDelta_ctor {
// Default position (three consecutive floats).
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct Slot
{
    uint32_t count;     // 0x00
    char pad04[0xc];
};

struct Node
{
    Node* MovementPlannerAgentReturnDataSmallDelta_ctor(void* first, void* second);

    uint32_t flags;             // 0x00
    char pad04[0xc];
    NiPoint3 position;          // 0x10
    char pad1c[4];
    Slot slots[2];    // 0x20
    uint32_t count;             // 0x40
    char pad44[4];
    void* list;                 // 0x48
    void* first;                // 0x50
    void* second;               // 0x58
    void* unk60;                // 0x60
    void* unk68;                // 0x68
    uint16_t unk70;             // 0x70
    uint8_t unk72;              // 0x72
};

// Resets the node: default position, zeroed counts and pointers, then stores the two given pointers.
Node* Node::MovementPlannerAgentReturnDataSmallDelta_ctor(void* firstValue, void* secondValue)
{
    flags = 0;
    position.x = NiPoint3_ZERO_2;
    position.y = NiPoint3_ZERO_y;
    position.z = NiPoint3_ZERO_z;
    list = 0;
    for (int i = 0; i < 2; i++)
        slots[i].count = 0;
    count = 0;
    unk60 = 0;
    unk68 = 0;
    unk70 = 0;
    unk72 = 0;
    first = firstValue;
    second = secondValue;
    return this;
}
}   // namespace ns_MovementPlannerAgentReturnDataSmallDelta_ctor

// @f4 0x14253cdf0
namespace ns_MovementPlannerAgentReturnDataSmallDelta_dtor {
struct Counted {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Drops the reference the object holds at +0x48; the last reference destroys the pointee (deleting destructor).
void MovementPlannerAgentReturnDataSmallDelta_dtor(char* object)
{
    Counted* released = *reinterpret_cast<Counted**>(object + 0x48);
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        released->DeletingDestructor(1);
    }
}
}   // namespace ns_MovementPlannerAgentReturnDataSmallDelta_dtor

// @f4 0x14253ce20
namespace ns_ComputeAccelerationDeceleration {
namespace Movement
{
struct MaxSpeeds
{
    float fSpeed[0x1c];
};
}

// The rotation data the state fills in and the rotation-speed helper writes to.
struct RotationData
{
    uint32_t unk00;
    uint32_t unk04;
    float    fMagnitude;
    uint32_t unk0c;
    NiPoint3 eulerAngles;
    uint32_t unk1c;
};

class MovementVector
{
public:
    uint32_t unk00[4];
    float    fSpeed;
    uint32_t unk14[3];
};

struct IMovementInterface
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual float unk28() const = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40(RotationData& arData) const = 0;
    virtual void unk48() = 0;
    virtual void unk50(Movement::MaxSpeeds& arMaxSpeeds) const = 0;
};

struct IMovementState : IMovementInterface
{
    float DenormalizeAcceleration(float afValue) const;
};

class IMovementParameters
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual float unk10() const = 0;
    virtual float unk18() const = 0;
    virtual float unk20() const = 0;
};

namespace MovementUtils
{
void GetMaxRotationSpeedFromSpeed(float afSpeed, Movement::MaxSpeeds const& arMaxSpeeds, NiPoint3& arRotation);
}

extern __m128 xmm_7fffffff7fffffff7fffffff7fffffff;

namespace {
// src: PC_PDB_2019 0x14253ce20
void ComputeAccelerationDeceleration(IMovementState const& arState, IMovementParameters const& arParameters, MovementVector const& arDesiredMovementVector, float& arfOutAcceleration, float& arfOutDeceleration, float& arfOutAngleAcceleration)
{
    Movement::MaxSpeeds maxSpeeds;
    for (unsigned int i = 0; i < 0x1c; ++i) ((uint32_t*)&maxSpeeds)[i] = 0;

    RotationData rotationData;

    arState.unk50(maxSpeeds);
    float currentRotationSpeed = arState.unk28();

    float result;
    if (currentRotationSpeed > maxSpeeds.fSpeed[10])
    {
        arfOutAcceleration = arParameters.unk10() * currentRotationSpeed;
        result = arParameters.unk18() * currentRotationSpeed;
    }
    else
    {
        arfOutAcceleration = arState.DenormalizeAcceleration(arParameters.unk10());
        result = arState.DenormalizeAcceleration(arParameters.unk18());
    }
    arfOutDeceleration = result;

    MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, rotationData.eulerAngles);

    float maxRotationSpeed = rotationData.eulerAngles.z;
    arState.unk40(rotationData);

    float magnitude = _mm_cvtss_f32(_mm_and_ps(_mm_load_ss(&rotationData.fMagnitude), xmm_7fffffff7fffffff7fffffff7fffffff));
    float angleScale = arParameters.unk20();
    arfOutAngleAcceleration = (magnitude > maxRotationSpeed) ? angleScale * magnitude : angleScale * maxRotationSpeed;
}
}
}   // namespace ns_ComputeAccelerationDeceleration

// @f4 0x14253cf60
namespace ns_ComputeRotationSpeed {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(const NiPoint3& rhs) const {
        return NiPoint3(x * rhs.x, y * rhs.y, rhs.z * z);
    }
};

namespace Movement {
    struct MaxSpeeds {
        float data[28];
        MaxSpeeds() {
            for (int i = 0; i < 28; ++i) {
                data[i] = 0.0f;
            }
        }
    };
}

struct IMovementState {
    virtual ~IMovementState();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& arOutMaxSpeeds) const;
};

class IMovementParameters {
public:
    virtual ~IMovementParameters();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void GetMaxRotationSpeedMult(NiPoint3& arOutMult) const;
};

class MovementVector {
public:
    float eulerX, eulerY, eulerZ, eulerPad;
    float fSpeed;
    float pad14, pad18, pad1C;
};

namespace MovementUtils {
    void GetMaxRotationSpeedFromSpeed(float afSpeed, const Movement::MaxSpeeds& arMaxSpeeds, NiPoint3& arOutMaxRotationSpeed);
}

void ComputeRotationSpeed_IMovementState_IMovementParameters_MovementVector_NiPoint3(const IMovementState& arState, const IMovementParameters& arParameters, const MovementVector& arDesiredMovementVector, NiPoint3& arOutMaxRotationSpeed) {
    Movement::MaxSpeeds maxSpeeds;
    if (arState.GetMaxSpeeds(maxSpeeds)) {
        NiPoint3 maxRotationSpeed;
        NiPoint3 maxRequestedRotationSpeedMult;
        arParameters.GetMaxRotationSpeedMult(maxRequestedRotationSpeedMult);
        MovementUtils::GetMaxRotationSpeedFromSpeed(arDesiredMovementVector.fSpeed, maxSpeeds, maxRotationSpeed);
        arOutMaxRotationSpeed = maxRotationSpeed * maxRequestedRotationSpeedMult;
    }
}
}   // namespace ns_ComputeRotationSpeed

// @f4 0x14253d1d0
namespace ns_CheckVelocityAgainstObstacles {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

struct ProbeDirection
{
    float heading;  // 00
    float length;   // 04
    bool checkSecondary;  // 08
};

struct SecondaryProbe
{
    bool CheckVelocityAgainstPolygons_MovementPlannerArbiter(void* target, const NiPoint3& direction, float radius, float* distance);
};

struct DirectionalProbe
{
    uint8_t unk00[0x40];
    SecondaryProbe secondary;  // 40

    bool MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(void* target, const NiPoint3& direction, bool exact, float* distance);
    bool CheckVelocityAgainstObstacles(void* target, const ProbeDirection* probe, float radius, bool exact, float* distance);
};

bool DirectionalProbe::CheckVelocityAgainstObstacles(void* target, const ProbeDirection* probe, float radius, bool exact, float* distance)
{
    NiPoint3 direction = NiPoint3(sinf(probe->heading), cosf(probe->heading), 0.0f) * probe->length;
    *distance = FLT_MAX;
    bool result = MovementPlannerArbiter_CheckVelocityAgainstMovingSpheres(target, direction, exact, distance);
    if (probe->checkSecondary)
    {
        if (!secondary.CheckVelocityAgainstPolygons_MovementPlannerArbiter(target, direction, radius, distance))
            result = false;
    }
    return result;
}
}   // namespace ns_CheckVelocityAgainstObstacles

// @f4 0x14253d330
namespace ns_BSTArray_Add_MovementPlannerArbiter {
struct Object : BSTArrayBase
{
    void* __restrict m8;
    uint32_t m10;
    uint8_t pad14[0x4];
    uint8_t m18;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0xc];
    float m10;
    float m14;
    float m18;
    uint8_t pad1c[0x4];
    uint32_t m20;
    uint8_t pad24[0xc];
    uint32_t m30;
    uint8_t pad34[12];
    uint32_t m40;
    uint8_t pad44[0x4];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    uint16_t m70;
    uint8_t m72;
};

struct Functor
{
    void* __restrict m0;
    void* m8;
};

extern "C" uint8_t BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
static inline void Help_1(Object2*& item)
{
    (&item->m70)[0] = 0;
    (&item->m72)[0] = 0;
}

static __forceinline void Help_2(Object2*& item, void* apArg2, void* apArg3)
{
    (&item->m50)[0] = apArg2;
    (&item->m58)[0] = apArg3;
    (&item->m60)[0] = 0;
}

uint32_t BSTArray_Add_MovementPlannerArbiter(Object* apArg1, void* apArg2, void* apArg3)
{
    uint32_t result;

    Functor functor;

    (&functor.m0)[0] = BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable;
    (&functor.m8)[0] = apArg1;
    uint32_t hoist0 = (&apArg1->m10)[0];
    result = BSTArrayBase_AddUninitialized(0x18 + ((uint8_t*)apArg1), &functor, hoist0, 0x80);
    {
      Object2* item;
    if (0xFFFFFFFF != result)
    {
        auto t1 = (uint8_t*)apArg1->m8;
        item = (Object2*)(t1 + ((uint64_t)result << 7));
        if (item)
        {
            (&item->m0)[0] = 0;
            (&item->m10)[0] = NiPoint3_ZERO_2;
            (&item->m14)[0] = NiPoint3_ZERO_y;
            (&item->m18)[0] = NiPoint3_ZERO_z;
            (&item->m48)[0] = 0;
            (&item->m20)[0] = 0;
            (&item->m30)[0] = 0;
            (&item->m40)[0] = 0;
            {
                  Object2*& item_in1 = item;
                  void* apArg2_in1 = apArg2;
                  void* apArg3_in1 = apArg3;
                  (&item_in1->m50)[0] = apArg2_in1;
                  (&item_in1->m58)[0] = apArg3_in1;
                  (&item_in1->m60)[0] = 0;
              }
            (&item->m68)[0] = 0;
            Help_1(item);
          }
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_MovementPlannerArbiter

// @f4 0x14253d3f0
namespace ns_BSTArray_Add_float_float_bool {
// src: PC_PDB_2019 0x14253d3f0

namespace
{
    class VelocitySample
    {
    public:
        VelocitySample(float aP0, float aP1, bool aP2) : x(aP0), y(aP1), bFlag(aP2) {}

        float x;     // 0x00
        float y;     // 0x04
        bool bFlag;  // 0x08
    };
}

// src: RTTI (class key); the inline block lives at +0x08
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return sizeFlags & 0x7fffffff; }
    void* GetData() { return (sizeFlags & 0x80000000) ? static_cast<void*>(inlineData) : heapData; }

    uint32_t sizeFlags;  // 0x00
    uint32_t unk04;      // 0x04
    union
    {
        uint8_t inlineData[N];  // 0x08
        void* heapData;         // 0x08
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class A, class B, class C>
    unsigned int Add(A aP0, B aP1, C aP2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(aP0, aP1, aP2);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x80
};

template unsigned int BSTArray<VelocitySample, BSTSmallArrayHeapAllocator<120>>::Add<float, float, bool>(float, float, bool);
}   // namespace ns_BSTArray_Add_float_float_bool

// @f4 0x14253d5a0
namespace ns_Find_MovementPlannerArbiter {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MovementPlannerArbiter(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MovementPlannerArbiter

// @f4 0x14253d5f0
namespace ns_Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    uint32_t Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent(TrackedObject* const& object) const;
};

// Index of the first slot holding object, or 0xffffffff.
uint32_t ObjectArray::Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent(TrackedObject* const& object) const
{
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
    {
        if (items()[i] == object)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_IMovementPlannerAgent_BSTArrayHeapAllocator_IMovementPlannerAgent

// @f4 0x14253d640
namespace ns_AutoRegisterCreator_ctor_MovementPlannerArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPlannerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementControllerNPC_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        BSTSingletonImplicit_QInstance_MovementControllerNPC_2()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerArbiter

// @f4 0x14253d690
namespace ns_AutoRegisterFactory_ctor_MovementPlannerArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPlannerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementControllerNPC_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_MovementControllerNPC_2()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerArbiter

// @f4 0x14253d6e0
namespace ns_AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_582;
extern void* AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_vftable;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementControllerNPC_2(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(void* subobject, void* manager, CreatorObject** owner);
void MovementArbiter_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_582;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementControllerNPC_2(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_vftable;
    MovementArbiter_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_ctor

// @f4 0x14253d750
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_ctor

// @f4 0x14253d770
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;

struct BSTSmallArray {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray* BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_ctor(BSTSmallArray* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, count, 0xC);
    return self;
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_ctor

// @f4 0x14253d7e0
namespace ns_BSTArray_ctor_MovementPlannerArbiter {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);
extern void BSTAlignedScrapArrayAllocatorBase_ctor(void*);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedScrapArrayFor80ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedScrapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x80);
    return fields;
}
}   // namespace ns_BSTArray_ctor_MovementPlannerArbiter

// @f4 0x14253d880
namespace ns_BSTSmallArray_VelocitySample_10_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;

struct BSTSmallArray {
    uint32_t capacity;
    uint32_t pad04;
    uint8_t unk08[0x78];
    uint32_t size;
    uint32_t pad84;
    void* allocator;
};

extern "C" BSTSmallArray* BSTSmallArray_VelocitySample_10_ctor(BSTSmallArray* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x80);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(reinterpret_cast<uint8_t*>(self) + 0x80, &functor, count, 0xC);
    return self;
}
}   // namespace ns_BSTSmallArray_VelocitySample_10_ctor

// @f4 0x14253dae0
namespace ns_VelocityObstacle_ObstaclePolygon_ctor_VelocityObstacle_ObstaclePolygon {
void VelocityObstacle_Polygon_ctor_VelocityObstacle_Polygon(void* object, const void* source);

// Copies the source into the object: the common part with VelocityObstacle_Polygon_ctor_VelocityObstacle_Polygon, then the 32-bit value at +0xA0; returns the object.
char* VelocityObstacle_ObstaclePolygon_ctor_VelocityObstacle_ObstaclePolygon(char* object, const char* source)
{
    VelocityObstacle_Polygon_ctor_VelocityObstacle_Polygon(object, source);
    *reinterpret_cast<uint32_t*>(object + 0xA0) = *reinterpret_cast<const uint32_t*>(source + 0xA0);
    return object;
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_ctor_VelocityObstacle_ObstaclePolygon

// @f4 0x14253db90
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor {
struct IMovementPlannerAgent;  // IMovementPlannerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementPlannerAgentPtrArray::BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_dtor

// @f4 0x14253dbd0
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor {
// BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_dtor

// @f4 0x14253dc10
namespace ns_BSTArray_dtor_MovementPlannerArbiter {
struct Ref
{
    virtual void Delete(uint32_t flags);
    volatile long refCount;
    long a;
};

struct Elem
{
    char pad[0x48];
    Ref* ref;
    char pad2[0x80 - 0x50];
};

void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);
void BSTArrayBase_dtor(void* self);
void BSTAlignedScrapArrayAllocatorBase_dtor(void* self);

struct Container
{
    void* field0;
    Elem* data;
    char pad[0x18 - 0x10];
    uint32_t count;

    void BSTArray_dtor_MovementPlannerArbiter();
};

void Container::BSTArray_dtor_MovementPlannerArbiter()
{
    Elem* e = data;
    if (e)
    {
        uint32_t n0 = count;
        if (n0)
        {
            uint64_t n = n0;
            do
            {
                Ref* r = e->ref;
                if (r)
                {
                    if (_InterlockedDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
                --n;
            } while (n);
        }
        BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    BSTAlignedScrapArrayAllocatorBase_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MovementPlannerArbiter

// @f4 0x14253dcd0
namespace ns_BSTSmallArray_VelocitySample_10_dtor {
// BSTSmallArray_VelocitySample_10_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_VelocitySample_10_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTSmallArray_VelocitySample_10_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_VelocitySample_10_dtor

// @f4 0x14253de00
namespace ns_BSTSmartPointer_operator_assign_MovementPlannerArbiter {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_MovementPlannerArbiter(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_MovementPlannerArbiter(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementPlannerArbiter

// @f4 0x14253de40
namespace ns_BSTSmartPointer_operator_assign_MovementPlannerArbiter_2 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_MovementPlannerArbiter_2(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_MovementPlannerArbiter_2(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementPlannerArbiter_2

// @f4 0x14253de80
namespace ns_BSTSmartPointer_operator_assign_MovementPlannerArbiter_3 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_MovementPlannerArbiter_3(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_MovementPlannerArbiter_3(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementPlannerArbiter_3

// @f4 0x142b3cb10
namespace ns_init_IMovementPlannerAgent_StageString {
class BSFixedString;

extern BSFixedString IMovementPlannerAgent_StageString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementPlannerAgent_StageString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementPlannerAgent_StageString()
{
    BSFixedString_ctor_char(&IMovementPlannerAgent_StageString, "Planner Stage");
    atexit_atonexit(atexit_IMovementPlannerAgent_StageString);
}
}   // namespace ns_init_IMovementPlannerAgent_StageString

// @f4 0x142b3cb40
namespace ns_init_IMovementPlannerSetArbitration_TypeString {
class BSFixedString;

extern BSFixedString IMovementPlannerSetArbitration_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementPlannerSetArbitration_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementPlannerSetArbitrationFixedString()
{
    BSFixedString_ctor_char(&IMovementPlannerSetArbitration_TypeString, "IMovementPlannerSetArbitration");
    atexit_atonexit(atexit_IMovementPlannerSetArbitration_TypeString);
}
}   // namespace ns_init_IMovementPlannerSetArbitration_TypeString

// @f4 0x142b3cb70
namespace ns_init_DEG_15_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_41700000;
extern float DEG_15_MovementPlannerArbiter;

void init_DEG_15_MovementPlannerArbiter()
{
	DEG_15_MovementPlannerArbiter = real_41700000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_15_MovementPlannerArbiter

// @f4 0x142b3cb90
namespace ns_init_DEG_1_MovementPlannerArbiter {
extern float DEG_TO_RAD_MovementPlannerArbiter;
extern float DEG_1_MovementPlannerArbiter;

void init_DEG_1_MovementPlannerArbiter()
{
    DEG_1_MovementPlannerArbiter = DEG_TO_RAD_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_1_MovementPlannerArbiter

// @f4 0x142b3cbb0
namespace ns_init_DEG_360_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_43b40000;
extern float DEG_360_MovementPlannerArbiter;

void init_DEG_360_MovementPlannerArbiter()
{
	DEG_360_MovementPlannerArbiter = real_43b40000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_360_MovementPlannerArbiter

// @f4 0x142b3cbd0
namespace ns_init_DEG_45_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_42340000;
extern float DEG_45_MovementPlannerArbiter;

void init_DEG_45_MovementPlannerArbiter()
{
	DEG_45_MovementPlannerArbiter = real_42340000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_45_MovementPlannerArbiter

// @f4 0x142b3cbf0
namespace ns_init_DEG_90_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float real_42b40000;
extern float DEG_90_MovementPlannerArbiter;

void init_DEG_90_MovementPlannerArbiter()
{
	DEG_90_MovementPlannerArbiter = real_42b40000 * DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_DEG_90_MovementPlannerArbiter

// @f4 0x142b3cd90
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerArbiter {
extern float DEG_15_MovementPlannerArbiter;
extern float fMaxAngleToConsiderForwardC_MovementPlannerArbiter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerArbiter()
{
    fMaxAngleToConsiderForwardC_MovementPlannerArbiter = DEG_15_MovementPlannerArbiter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerArbiter

// @f4 0x142b3cf00
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float fSmallAngleS_MovementPlannerArbiter;

void init_Movement_Constants_fSmallAngleS_MovementPlannerArbiter()
{
    fSmallAngleS_MovementPlannerArbiter = DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPlannerArbiter

// @f4 0x142b3cf20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerArbiter {
extern float DEG_1_MovementPlannerArbiter;
extern float fSmallAngleSpeedS_MovementPlannerArbiter;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerArbiter()
{
    fSmallAngleSpeedS_MovementPlannerArbiter = DEG_1_MovementPlannerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerArbiter

// @f4 0x142c032d0
namespace ns_atexit_IMovementPlannerAgent_StageString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlannerAgent_StageString;
void BSFixedString_dtor(void *object);

void atexit_IMovementPlannerAgent_StageString() { BSFixedString_dtor(&IMovementPlannerAgent_StageString); }
}   // namespace ns_atexit_IMovementPlannerAgent_StageString

// @f4 0x142c032e0
namespace ns_atexit_IMovementPlannerSetArbitration_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPlannerSetArbitration_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementPlannerSetArbitration_TypeString() { BSFixedString_dtor(&IMovementPlannerSetArbitration_TypeString); }
}   // namespace ns_atexit_IMovementPlannerSetArbitration_TypeString

// @f4 0x142c032f0
namespace ns_atexit_autoRegisterMovementPlannerArbiter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementArbiter_vftable;
extern void* autoRegisterMovementPlannerArbiter;

void atexit_autoRegisterMovementPlannerArbiter()
{
    autoRegisterMovementPlannerArbiter = &IBSTCreator_MovementArbiter_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementPlannerArbiter

// @f4 0x142c03400
namespace ns_atexit_BSTSingletonImplicit_instance_MovementPlannerArbiter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementAgentDataTracker_vftable_5;
extern void* BSTSingletonImplicit_instance_51;

void atexit_BSTSingletonImplicit_instance_MovementPlannerArbiter()
{
    BSTSingletonImplicit_instance_51 = &IMovementAgentDataTracker_vftable_5;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementPlannerArbiter

// @f4 0x142c03410
namespace ns_atexit_MovementPlannerArbiter_QClassArbiterType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPlannerArbiter;
void BSFixedString_dtor(void *object);

void atexit_MovementPlannerArbiter_QClassArbiterType_typeString() { BSFixedString_dtor(&typeString_MovementPlannerArbiter); }
}   // namespace ns_atexit_MovementPlannerArbiter_QClassArbiterType_typeString
