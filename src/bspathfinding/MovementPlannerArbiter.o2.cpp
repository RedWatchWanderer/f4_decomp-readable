// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x14253e08c
namespace ns_MovementPlannerAgent_vector_deleting_dtor {
struct MovementPlannerAgentPrimaryBase {
    virtual ~MovementPlannerAgentPrimaryBase();
    char pad[0x10];
};

struct MovementPlannerAgentSecondaryBase {
    virtual ~MovementPlannerAgentSecondaryBase();
};

class MovementPlannerAgent : public MovementPlannerAgentPrimaryBase, public MovementPlannerAgentSecondaryBase {
public:
    // src: RTTI 0x14253e08c
    virtual ~MovementPlannerAgent();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementPlannerAgent>();
}   // namespace ns_MovementPlannerAgent_vector_deleting_dtor

// @f4 0x14253e098
namespace ns_MovementPlannerArbiter_vector_deleting_dtor {
struct MovementPlannerArbiterPrimaryBase {
    virtual ~MovementPlannerArbiterPrimaryBase();
    char pad[0x10];
};

struct MovementPlannerArbiterSecondaryBase {
    virtual ~MovementPlannerArbiterSecondaryBase();
};

class MovementPlannerArbiter : public MovementPlannerArbiterPrimaryBase, public MovementPlannerArbiterSecondaryBase {
public:
    // src: RTTI 0x14253e098
    virtual ~MovementPlannerArbiter();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementPlannerArbiter>();
}   // namespace ns_MovementPlannerArbiter_vector_deleting_dtor

// @f4 0x14253e0b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e100
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e150
namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e1a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerArbiter {
class MovementArbiter;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementPlannerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e1f0
namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementPlannerArbiter {
// The event sink's virtual table.
extern const void* const IMovementAgentDataTracker_vftable_5[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* IMovementAgentDataTracker_scalar_deleting_dtor_MovementPlannerArbiter(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = IMovementAgentDataTracker_vftable_5;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e240
namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementPlannerArbiter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_5[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_dtor_MovementPlannerArbiter(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_5;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e290
namespace ns_VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t WeightedModifierVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter(void** self, uint32_t flags) {
    *self = WeightedModifierVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter

// @f4 0x14253e2e0
namespace ns_VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (WeightedModifierVisitor<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_2(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<MovementVector>::VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_2(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_2

// @f4 0x14253e330
namespace ns_VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (WeightedModifierVisitor<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_3(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<NiPoint3>::VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_3(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_VisitReturnData_scalar_deleting_dtor_MovementPlannerArbiter_3

// @f4 0x14253e380
namespace ns_WeightedModifierVisitor_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const WeightedModifierVisitor_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* WeightedModifierVisitor_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::WeightedModifierVisitor_scalar_deleting_dtor(uint32_t flags)
{
    vftable = WeightedModifierVisitor_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_WeightedModifierVisitor_scalar_deleting_dtor

// @f4 0x14253e3d0
namespace ns_WeightedModifierVisitor_MovementVector_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementVector;

// src: RTTI (WeightedModifierVisitor<MovementVector>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* WeightedModifierVisitor_MovementVector_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<MovementVector>::WeightedModifierVisitor_MovementVector_scalar_deleting_dtor(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WeightedModifierVisitor_MovementVector_scalar_deleting_dtor

// @f4 0x14253e420
namespace ns_WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (WeightedModifierVisitor<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class WeightedModifierVisitor
{
public:
	virtual ~WeightedModifierVisitor() {}

	void* WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* WeightedModifierVisitor<NiPoint3>::WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor(unsigned int flags)
{
	this->WeightedModifierVisitor::~WeightedModifierVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_WeightedModifierVisitor_NiPoint3_scalar_deleting_dtor

// @f4 0x14253e470
namespace ns_IMovementPlannerSetArbitration_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementPlannerSetArbitration, vtable slot 0 is its scalar deleting destructor)
class IMovementPlannerSetArbitration
{
public:
	virtual ~IMovementPlannerSetArbitration() { IMovementInterface_dtor(this); }

	void* IMovementPlannerSetArbitration_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementPlannerSetArbitration::IMovementPlannerSetArbitration_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementPlannerSetArbitration::~IMovementPlannerSetArbitration();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementPlannerSetArbitration_scalar_deleting_dtor

// @f4 0x14253e4d0
namespace ns_MovementPlannerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementPlannerAgent (src: RTTI)
struct MovementPlannerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPlannerAgent;
};

// src: RTTI vtable ??_7MovementPlannerAgent@@6B@
extern const void* const MovementPlannerAgent_vftable[];
// src: RTTI vtable ??_7MovementPlannerAgent@@6BIMovementPlannerAgent@@@
extern const void* const MovementPlannerAgent_vftable_2[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementPlannerAgent vtable)
MovementPlannerAgent* MovementPlannerAgent_ScalarDeletingDestructor(MovementPlannerAgent* object, uint32_t flags)
{
    object->vtable = MovementPlannerAgent_vftable;
    object->vtableIMovementPlannerAgent = MovementPlannerAgent_vftable_2;
    IPipelineStageInterface_dtor(&object->vtableIMovementPlannerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgent_scalar_deleting_dtor

// @f4 0x14253e550
namespace ns_MovementPlannerAgentReturnDataSmallDelta_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MovementPlannerAgentReturnDataSmallDelta_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace ns_MovementPlannerAgentReturnDataSmallDelta_scalar_deleting_dtor

// @f4 0x14253e5c0
namespace ns_MovementPlannerArbiter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPlannerArbiter_dtor(void*, int);

void* MovementPlannerArbiter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementPlannerArbiter_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementPlannerArbiter_scalar_deleting_dtor

// @f4 0x14253e650
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Add {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of pointers.  src: reasoned name
class EntryArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

uint32_t BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Add(EntryArray* array, void* const& entry)
{
    const uint32_t available = array->capacity;
    HeapAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != UINT32_MAX)
    {
        void** slot = static_cast<void**>(array->data) + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Add

// @f4 0x14253e6b0
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_AddUninitialized {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementPlannerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementPlannerAgent*));
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14253e6f0
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized {
// The storage of a small array: elements live in place until they outgrow the in-place buffer.  src: RTTI (functor's
// template argument)
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[InlineBytes];
    };
};

// A small array of 12-byte elements with room for ten in place, laid out as the engine's dynamic array.
struct SmallRecordArray : BSTSmallArrayHeapAllocator<120>, BSTArrayBase {
    uint32_t BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized();
};

// Appends room for one element and returns its index, or -1 when the array could not grow.
uint32_t SmallRecordArray::BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > functor(this);
    return AddUninitialized(functor, capacity, 12);
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_AddUninitialized

// @f4 0x14253e730
namespace ns_BSTArray_AddUninitialized_MovementPlannerArbiter {
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedScrapEntryOfSize80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x18)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementPlannerArbiter

// @f4 0x14253e770
namespace ns_BSTObjectArena_Begin_MovementPlannerArbiter {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary380(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x380) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x380);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_MovementPlannerArbiter

// @f4 0x14253e7e0
namespace ns_BSTObjectArena_Begin_MovementPlannerArbiter_2 {
struct Page
{
    unsigned char data[0x1500];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1500 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin_MovementPlannerArbiter(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin_MovementPlannerArbiter(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_MovementPlannerArbiter_2

// @f4 0x14253e850
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Clear {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementPlannerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_Clear

// @f4 0x14253e880
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear {
// BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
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

struct SmallArray {
    void BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray::BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_Clear

// @f4 0x14253e8c0
namespace ns_BSTArray_Clear_MovementPlannerArbiter {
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

// BSTAlignedScrapArrayAllocatorBase::Deallocate
void BSTAlignedScrapArrayAllocatorBase_Deallocate(void* self);

// src: PC_PDB_2019 0x14253e8c0
struct Container
{
    void* field0;
    Elem* data;
    char pad[0x18 - 0x10];
    uint32_t count;

    void Clear(bool abFreeMemory);
};

void Container::Clear(bool abFreeMemory)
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
        if (abFreeMemory)
            BSTAlignedScrapArrayAllocatorBase_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementPlannerArbiter

// @f4 0x14253e940
namespace ns_BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementPlannerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementPlannerArbiter_ctor(void* memory);  // MovementPlannerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementPlannerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementPlannerArbiter, MovementArbiter>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return MovementPlannerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Create

// @f4 0x14253e990
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementPlannerArbiter_MovementArbiter_Destroy
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x14253e9b0
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_DestructItems

// @f4 0x14253e9c0
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_DestructItems()
{
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_DestructItems

// @f4 0x14253e9d0
namespace ns_BSTArray_DestructItems_MovementPlannerArbiter {
class BSIntrusiveRefCountedMovementData {
public:
    virtual ~BSIntrusiveRefCountedMovementData();
    long refCount;
};

class __declspec(align(16)) MovementPlannerAgentReturnDataSmallDelta {
public:
    ~MovementPlannerAgentReturnDataSmallDelta()
    {
        BSIntrusiveRefCountedMovementData* object = movementData;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    unsigned char beforeMovementData[0x48];
    BSIntrusiveRefCountedMovementData* movementData;
    unsigned char afterMovementData[0x30];
};

template<unsigned Alignment>
class BSTAlignedScrapArrayAllocator {
public:
    class Allocator {
    public:
        void* scrapHeap;
        void* data;
        unsigned capacity;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef MovementPlannerAgentReturnDataSmallDelta Delta;
template<>
// src: PC_PDB_2019 0x14253e9d0
void BSTArray<Delta, BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Delta* first = static_cast<Delta*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Delta();
}
}   // namespace ns_BSTArray_DestructItems_MovementPlannerArbiter

// @f4 0x14253eaa0
namespace ns_VisitReturnData_GetFirst_MovementPlannerArbiter {
// Refcounted object stored by the visited array: vptr at +0, refcount at +8.
// src: reasoned (same pointee shape as the other intrusive-refcount BSTSmartPointer claims)
class RefObject {
public:
    virtual ~RefObject();
    volatile long refCount;   // +0x08
};

// The visited container: byte data block at +8, element count at +0x18.
// src: reasoned
struct VisitContainer {
    uint32_t unk00;    // +0x00
    uint32_t unk04;    // +0x04
    char*    data;     // +0x08, raw byte block
    uint32_t unk10;    // +0x10
    uint32_t unk14;    // +0x14
    uint32_t count;    // +0x18
};

// One element of the visited block: dword value at +0, refcounted pointer at +8 (16-byte stride).
// src: reasoned
struct VisitElement {
    uint32_t   value;    // +0x00
    uint32_t   unk04;    // +0x04
    RefObject* object;   // +0x08
};

// The visitor's out value: dword + refcounted pointer.
// src: reasoned
struct VisitOut {
    uint32_t   value;    // +0x00
    uint32_t   unk04;    // +0x04
    RefObject* object;   // +0x08
};

// The VisitReturnData<BSTSmartPointer<...>, Allocator> stand-in; vtable slot 1 is the target.
// src: RTTI (owner name in the pack)
class VisitReturnData {
public:
    virtual void v00();          // slot 0 (not modelled further)
    bool GetFirst(VisitOut* out);

    VisitContainer* container;   // +0x08
    int32_t         field10;     // +0x10, reset before the read
    int32_t         offset;      // +0x14, byte offset into container->data
};

bool VisitReturnData::GetFirst(VisitOut* out)
{
    VisitContainer* c = container;
    bool empty = c->count == 0;
    if (!empty) {
        field10 = 0;
        VisitElement* e = (VisitElement*)(c->data + offset);
        out->value = e->value;
        RefObject* pNew = e->object;
        RefObject* pOld = out->object;
        if (pNew != pOld) {
            if (pNew != nullptr) {
                _InterlockedIncrement(&pNew->refCount);
            }
            out->object = pNew;
            if (pOld != nullptr && _InterlockedDecrement(&pOld->refCount) == 0) {
                delete pOld;
            }
        }
    }
    return !empty;
}
}   // namespace ns_VisitReturnData_GetFirst_MovementPlannerArbiter

// @f4 0x14253eb10
namespace ns_VisitReturnData_GetFirst_WeightedModifier_MovementVector {
// src: PC_PDB_2019 0x14253eb10
struct W4Mod
{
    uint32_t f00;   // 0x00
    char     pad[0xc];
    __m128   v10;   // 0x10
    uint32_t f20;   // 0x20
};

struct W4Inner
{
    char     pad0[8];
    uint64_t arrayBase; // 0x08
    char     pad10[8];
    uint32_t flags;     // 0x18
};

struct W4Self
{
    char     pad0[8];
    W4Inner* pInner;  // 0x08
    uint32_t field10; // 0x10
    int32_t  index;   // 0x14
};


bool VisitReturnData_GetFirst_WeightedModifier_MovementVector(W4Self* self, W4Mod* out) {
    W4Inner* inner = self->pInner;
    bool empty = (inner->flags == 0);
    if (!empty) {
        int64_t idx = self->index;
        self->field10 = 0;
        const W4Mod* src = (const W4Mod*)(inner->arrayBase + idx);
        out->f00 = src->f00;
        out->v10 = src->v10;
        out->f20 = src->f20;
    }
    return !empty;
}
}   // namespace ns_VisitReturnData_GetFirst_WeightedModifier_MovementVector

// @f4 0x14253eb50
namespace ns_VisitReturnData_GetFirst_WeightedModifier_NiPoint3 {
struct Values
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Source
{
    uint8_t unknown000[8];
    uint8_t* data;
    uint8_t unknown010[8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[8];
    Source* source;
    uint32_t unknown010;
    int32_t index;
};

bool VisitReturnData_GetFirst_WeightedModifier_NiPoint3(Object* object, Values* output)
{
    Source* source = object->source;
    bool empty = (source->count == 0);
    if (!empty)
    {
        int32_t index = object->index;
        object->unknown010 = 0;
        const Values* values = (const Values*)(source->data + index);
        output->unknown000 = values->unknown000;
        output->unknown004 = values->unknown004;
        output->unknown008 = values->unknown008;
        output->unknown00c = values->unknown00c;
    }
    return !empty;
}
}   // namespace ns_VisitReturnData_GetFirst_WeightedModifier_NiPoint3

// @f4 0x14253eb90
namespace ns_VisitReturnData_GetNext_MovementPlannerArbiter {
struct RefObj
{
	void** vtable;
	volatile long ref;
};

struct SmartPtr
{
	RefObj* ptr;
	SmartPtr& operator=(const SmartPtr& other)
	{
		RefObj* next = other.ptr;
		RefObj* old = ptr;
		if (next != old)
		{
			if (next)
				_InterlockedIncrement(&next->ref);
			ptr = next;
			if (old)
			{
				if (!_InterlockedDecrement(&old->ref))
				{
					void** vt = old->vtable;
					typedef void (Fn)(RefObj*, unsigned int);
					((Fn*)vt[0])(old, 1);
				}
			}
		}
		return *this;
	}
};

struct DeltaArray
{
	char* f0;
	char* data;
	char* f10;
	unsigned int count;
};

struct Delta
{
	unsigned int weight;
	unsigned int pad;
	SmartPtr value;
};

struct VisitData
{
	void* vptr;
	DeltaArray* arr;
	unsigned int index;
	int deltaOffset;
};

struct WeightedModifier
{
	unsigned int weight;
	unsigned int pad;
	SmartPtr value;
};

// src: PC_PDB_2019 0x14253eb90
bool VisitReturnData_GetNext_MovementPlannerArbiter(VisitData* self, WeightedModifier* out)
{
	++self->index;
	bool b = self->arr->count > self->index;
	if (b)
	{
		Delta* d = (Delta*)((char*)self->arr->data + ((unsigned __int64)self->index << 7) + (unsigned __int64)(__int64)self->deltaOffset);
		out->weight = d->weight;
		out->value = d->value;
	}
	return b;
}
}   // namespace ns_VisitReturnData_GetNext_MovementPlannerArbiter

// @f4 0x14253ec00
namespace ns_VisitReturnData_GetNext_WeightedModifier_MovementVector {
template <int Alignment>
struct BSTAlignedScrapArrayAllocator
{
    class Allocator
    {
    public:
        void* heap;
        void* data;
        uint32_t capacity;
    };
};

class MovementVector
{
public:
    MovementVector& operator=(const MovementVector& other)
    {
        direction = other.direction;
        speed = other.speed;
        return *this;
    }

    __m128 direction;
    float speed;
};

class IMovementParameters;

template <class T>
struct WeightedValue
{
    float weight;
    T value;
};

struct MovementParametersPointer
{
    IMovementParameters* object;
};

// One modifier's weighted results; the visitors walk one member of each.
__declspec(align(16)) struct MovementModifierData
{
    WeightedValue<MovementVector> vector;
    WeightedValue<NiPoint3> point;
    WeightedValue<MovementParametersPointer> parameters;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

template <class Allocator>
struct MovementModifierArray : Allocator, BSTArrayBase
{
    MovementModifierData* GetData() const { return static_cast<MovementModifierData*>(this->data); }
};

template <class T>
class WeightedModifierVisitor
{
public:
    virtual ~WeightedModifierVisitor();
};

template <class T, class Allocator>
class VisitReturnData : public WeightedModifierVisitor<T>
{
public:
    const MovementModifierArray<Allocator>* array;
    uint32_t index;
    WeightedValue<T> MovementModifierData::*member;

    bool GetNext(WeightedValue<T>& out);
};

// Steps to the next modifier and copies its weighted vector out; false past the end.
template <>
bool VisitReturnData<MovementVector, BSTAlignedScrapArrayAllocator<16>::Allocator>::GetNext(WeightedValue<MovementVector>& out)
{
    ++index;
    bool valid = array->size > index;
    if (valid)
        out = array->GetData()[index].*member;
    return valid;
}
}   // namespace ns_VisitReturnData_GetNext_WeightedModifier_MovementVector

// @f4 0x14253ec40
namespace ns_VisitReturnData_GetNext_WeightedModifier_NiPoint3 {
struct VisitReturnData_GetNext_WeightedModifier_NiPoint3_Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct VisitReturnData_GetNext_WeightedModifier_NiPoint3_Outer {
    uint64_t unk00;
    VisitReturnData_GetNext_WeightedModifier_NiPoint3_Inner* inner;
    uint32_t unk10;
    int32_t unk14;
};

extern "C" bool VisitReturnData_GetNext_WeightedModifier_NiPoint3(VisitReturnData_GetNext_WeightedModifier_NiPoint3_Outer* self, uint32_t* out)
{
    ++self->unk10;
    VisitReturnData_GetNext_WeightedModifier_NiPoint3_Inner* inner = self->inner;
    uint32_t count = self->unk10;
    bool valid = inner->unk18 > count;
    if (valid) {
        uint8_t* base = reinterpret_cast<uint8_t*>(inner->unk08);
        uint64_t offset = static_cast<uint64_t>(count) << 7;
        offset += static_cast<int64_t>(self->unk14);
        uint32_t* src = reinterpret_cast<uint32_t*>(base + offset);
        out[0] = src[0];
        out[1] = src[1];
        out[2] = src[2];
        out[3] = src[3];
    }
    return valid;
}
}   // namespace ns_VisitReturnData_GetNext_WeightedModifier_NiPoint3

// @f4 0x14253ec90
namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_InitialReserve {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, count, 0xc);
}
}   // namespace ns_BSTArray_VelocitySample_BSTSmallArrayHeapAllocator_120_InitialReserve

// @f4 0x14253ecd0
namespace ns_BSTArray_InitialReserve_MovementPlannerArbiter {
extern const void* const BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor80ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x80);
}
}   // namespace ns_BSTArray_InitialReserve_MovementPlannerArbiter

// @f4 0x14253ed10
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_MoveItems {
struct IMovementPlannerAgent;  // IMovementPlannerAgent

// BSTArray<IMovementPlannerAgent*, BSTArrayHeapAllocator>
struct IMovementPlannerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementPlannerAgentPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IMovementPlannerAgent*));
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_MoveItems

// @f4 0x14253ed80
namespace ns_BSTSingletonImplicit_QInstance_MovementPlannerArbiter {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int BSTSingletonImplicit_initBarrier_53;
extern uint32_t BSTSingletonImplicit_local_static_guard_62;
extern StaticObject BSTSingletonImplicit_instance_51;
extern char MovementAgentNullTracker_vftable_4;
extern void atexit_BSTSingletonImplicit_instance_MovementPlannerArbiter();

void atexit_atonexit(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance_MovementPlannerArbiter()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_53);
    if ((BSTSingletonImplicit_local_static_guard_62 & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_62 |= 1;
        BSTSingletonImplicit_instance_51.vtable = &MovementAgentNullTracker_vftable_4;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_MovementPlannerArbiter);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_53 = 2;
    }
    return &BSTSingletonImplicit_instance_51;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_MovementPlannerArbiter

// @f4 0x14253eec0
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14253ef40
namespace ns_MovementAgentNullTracker_TrackAgentData_MovementPlannerArbiter {
struct IMovementPlannerAgent;
class MovementPlannerAgentReturnDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData_MovementPlannerArbiter(MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>*)
{
}
}   // namespace ns_MovementAgentNullTracker_TrackAgentData_MovementPlannerArbiter

// @f4 0x14253ef50
namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_IMovementPlannerAgent_BSTArrayHeapAllocator_begin

// @f4 0x14253ef70
namespace ns_BSTObjectArena_begin_MovementPlannerArbiter_3 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary380(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x380) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x380);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_MovementPlannerArbiter_3

// @f4 0x14253efe0
namespace ns_BSTObjectArena_begin_MovementPlannerArbiter_4 {
struct Page
{
    unsigned char data[0x1500];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1500 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_void_MovementPlannerArbiter(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_void_MovementPlannerArbiter(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_MovementPlannerArbiter_4
