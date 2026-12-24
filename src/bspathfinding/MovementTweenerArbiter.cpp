// Functions of bspathfinding/MovementTweenerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1424f7330
namespace ns_MovementTweenerAgent_ctor {
extern void* MovementTweenerAgent_vftable[];
extern void* MovementTweenerAgent_vftable_2[];
void MovementAgent_ctor(void* apThis);

void** MovementTweenerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = MovementTweenerAgent_vftable;
	apThis[3] = MovementTweenerAgent_vftable_2;
	return apThis;
}
}   // namespace ns_MovementTweenerAgent_ctor

// @f4 0x1424f7370
namespace ns_MovementTweenerAgent_dtor {
// IMovementTweenerAgent subobject of MovementTweenerAgent: only its vtable is touched here
struct MovementTweenerAgent_IMovementTweenerAgent {
    const void* const* vtable;
};

// MovementTweenerAgent: a MovementAgent (vtable at +0) implementing IMovementTweenerAgent (vtable at +0x18).  src: RTTI
struct MovementTweenerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementTweenerAgent_IMovementTweenerAgent iface;
};

// vtables of MovementTweenerAgent and of its IMovementTweenerAgent subobject (src: RTTI)
extern const void* const MovementTweenerAgent_vftable[];
extern const void* const MovementTweenerAgent_vftable_2[];
// IMovementTweenerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementTweenerAgent_IMovementTweenerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementTweenerAgent* agent);

// src: RTTI: destructor of MovementTweenerAgent
void DestroyMovementTweenerAgent(MovementTweenerAgent* agent)
{
    agent->vtable = MovementTweenerAgent_vftable;
    agent->iface.vtable = MovementTweenerAgent_vftable_2;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace ns_MovementTweenerAgent_dtor

// @f4 0x1424f73b0
namespace ns_MovementTweenerAgent_GetPipelineStageInterface {
extern "C" {
    extern const void* IMovementTweenerAgent_StageString;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* MovementTweenerAgent_GetPipelineStageInterface(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == IMovementTweenerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace ns_MovementTweenerAgent_GetPipelineStageInterface

// @f4 0x1424f73d0
namespace ns_MovementTweenerAgent_GetTweenerAgentType {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementTweenerAgent_GetTweenerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace ns_MovementTweenerAgent_GetTweenerAgentType

// @f4 0x1424f73e0
namespace ns_BSTArray_ConstructItems_u_int_u_int_IMovementTweenerAgent {
// Fills `count` pointer slots starting at slot `start` of the array's storage with the value given (placement copies).
void BSTArray_ConstructItems_u_int_u_int_IMovementTweenerAgent(void*** storage, uint32_t start, uint32_t count, void* const* value)
{
    void** slot = *storage + start;
    if (count) {
        size_t left = count;
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_IMovementTweenerAgent

// @f4 0x1424f7410
namespace ns_Find_MovementTweenerArbiter {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MovementTweenerArbiter(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MovementTweenerArbiter

// @f4 0x1424f7460
namespace ns_Find_IMovementTweenerAgent_BSTArrayHeapAllocator_IMovementTweenerAgent {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementTweenerAgentPtrArray& array, IMovementTweenerAgent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementTweenerAgent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IMovementTweenerAgent_BSTArrayHeapAllocator_IMovementTweenerAgent

// @f4 0x1424f74b0
namespace ns_AutoRegisterCreator_ctor_MovementTweenerArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementTweenerArbiter;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter > {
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
class AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementTweenerArbiter

// @f4 0x1424f7500
namespace ns_AutoRegisterFactory_ctor_MovementTweenerArbiter {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementTweenerArbiter;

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
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_MovementControllerNPC_2()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementTweenerArbiter

// @f4 0x1424f7550
namespace ns_AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_565;
extern void* AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_vftable;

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
CreatorObject* AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_565;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementControllerNPC_2(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementArbiter(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_vftable;
    MovementArbiter_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_ctor

// @f4 0x1424f75c0
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_ctor

// @f4 0x1424f7760
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor {
struct IMovementTweenerAgent;  // IMovementTweenerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementTweenerAgentPtrArray::BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor

// @f4 0x1424f7860
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f78b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f7900
namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter {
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

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f7950
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerArbiter {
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
//   BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementTweenerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f79a0
namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementTweenerArbiter {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;

// src: RTTI (??_7?$IMovementAgentDataTracker@UIMovementTweenerAgent@@UMovementTweenerAgentOutputData@@@@6B@)
template <class A, class B>
struct IMovementAgentDataTracker {
    virtual void tick();
};

extern "C" {
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

typedef IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> Tracker;

// src: RTTI, virtual function slot 0
Tracker* IMovementAgentDataTracker_scalar_deleting_dtor_MovementTweenerArbiter(Tracker* self, bool flag) {
    Tracker tmp;
    *(void**)self = *(void**)&tmp;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f79f0
namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementTweenerArbiter {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_3[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_dtor_MovementTweenerArbiter(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_3;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f7a40
namespace ns_IMovementQueryTweener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryTweener
{
public:
	virtual ~IMovementQueryTweener() { IMovementInterface_dtor(this); }

	void* IMovementQueryTweener_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryTweener::IMovementQueryTweener_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryTweener::~IMovementQueryTweener();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryTweener_scalar_deleting_dtor

// @f4 0x1424f7aa0
namespace ns_IMovementSetTweener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementSetTweener
{
public:
	virtual ~IMovementSetTweener() { IMovementInterface_dtor(this); }

	void* IMovementSetTweener_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetTweener::IMovementSetTweener_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetTweener::~IMovementSetTweener();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetTweener_scalar_deleting_dtor

// @f4 0x1424f7b00
namespace ns_MovementTweenerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementTweenerAgent (src: RTTI)
struct MovementTweenerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementTweenerAgent;
};

// src: RTTI vtable ??_7MovementTweenerAgent@@6B@
extern const void* const MovementTweenerAgent_vftable[];
// src: RTTI vtable ??_7MovementTweenerAgent@@6BIMovementTweenerAgent@@@
extern const void* const MovementTweenerAgent_vftable_2[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementTweenerAgent vtable)
MovementTweenerAgent* MovementTweenerAgent_ScalarDeletingDestructor(MovementTweenerAgent* object, uint32_t flags)
{
    object->vtable = MovementTweenerAgent_vftable;
    object->vtableIMovementTweenerAgent = MovementTweenerAgent_vftable_2;
    IPipelineStageInterface_dtor(&object->vtableIMovementTweenerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementTweenerAgent_scalar_deleting_dtor

// @f4 0x1424f7b80
namespace ns_MovementTweenerArbiter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerArbiter_dtor(void*, int);

void* MovementTweenerArbiter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementTweenerArbiter_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementTweenerArbiter_scalar_deleting_dtor

// @f4 0x1424f7be0
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Add {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(IMovementTweenerAgent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t IMovementTweenerAgentPtrArray::Add(IMovementTweenerAgent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(IMovementTweenerAgent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<IMovementTweenerAgent**>(data)[index]) IMovementTweenerAgent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Add

// @f4 0x1424f7c40
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_AddUninitialized {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementTweenerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementTweenerAgent*));
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424f7c80
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Clear {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementTweenerAgentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Clear

// @f4 0x1424f7cb0
namespace ns_BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementArbiter;

class MovementTweenerArbiter;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementTweenerArbiter_ctor(void* memory);  // MovementTweenerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return MovementTweenerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Create

// @f4 0x1424f7d00
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
class MovementArbiter {
public:
    virtual ~MovementArbiter();
};
#endif

void BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Destroy
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x1424f7d20
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_DestructItems

// @f4 0x1424f7d30
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_MoveItems {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementTweenerAgentPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IMovementTweenerAgent*));
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1424f7da0
namespace ns_BSTSingletonImplicit_QInstance_MovementTweenerArbiter {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int BSTSingletonImplicit_initBarrier_51;
extern uint32_t BSTSingletonImplicit_local_static_guard_60;
extern StaticObject BSTSingletonImplicit_instance_50;
extern char MovementAgentNullTracker_vftable_3;
extern void atexit_BSTSingletonImplicit_instance_MovementTweenerArbiter();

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
StaticObject* BSTSingletonImplicit_QInstance_MovementTweenerArbiter()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_51);
    if ((BSTSingletonImplicit_local_static_guard_60 & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_60 |= 1;
        BSTSingletonImplicit_instance_50.vtable = &MovementAgentNullTracker_vftable_3;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_MovementTweenerArbiter);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_51 = 2;
    }
    return &BSTSingletonImplicit_instance_50;
}

}   // namespace ns_BSTSingletonImplicit_QInstance_MovementTweenerArbiter

// @f4 0x1424f7e50
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_RemoveFast {
struct ArrayItem8 {
    uint8_t data[8];
};

class ArrayItem8Array {
public:
    void RemoveRangeUnordered(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// src: reasoned name (BSTArray range erase that fills the hole with elements from the end)
void ArrayItem8Array::RemoveRangeUnordered(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moved = tail < count ? tail : count;
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(ArrayItem8));
    base.size -= count;
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1424f7eb0
namespace ns_MovementAgentNullTracker_TrackAgentData_IMovementTweenerAgent_MovementTweenerAgentOutputData {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData_IMovementTweenerAgent_MovementTweenerAgentOutputData(MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>*)
{
}
}   // namespace ns_MovementAgentNullTracker_TrackAgentData_IMovementTweenerAgent_MovementTweenerAgentOutputData

// @f4 0x142b3a060
namespace ns_init_IMovementTweenerAgent_StageString {
class BSFixedString;

extern BSFixedString IMovementTweenerAgent_StageString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementTweenerAgent_StageString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementTweenerAgent_StageString()
{
    BSFixedString_ctor_char(&IMovementTweenerAgent_StageString, "Tweener Stage");
    atexit_atonexit(atexit_IMovementTweenerAgent_StageString);
}
}   // namespace ns_init_IMovementTweenerAgent_StageString

// @f4 0x142b3a090
namespace ns_init_IMovementQueryTweener_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryTweener_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryTweener_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryTweenerFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryTweener_TypeString, "IMovementQueryTweener");
    atexit_atonexit(atexit_IMovementQueryTweener_TypeString);
}
}   // namespace ns_init_IMovementQueryTweener_TypeString

// @f4 0x142b3a0c0
namespace ns_init_DEG_15_MovementTweenerArbiter {
extern float DEG_1_MovementTweenerArbiter;
extern float real_41700000;
extern float DEG_15_MovementTweenerArbiter;

void init_DEG_15_MovementTweenerArbiter()
{
	DEG_15_MovementTweenerArbiter = real_41700000 * DEG_1_MovementTweenerArbiter;
}
}   // namespace ns_init_DEG_15_MovementTweenerArbiter

// @f4 0x142b3a0e0
namespace ns_init_DEG_1_MovementTweenerArbiter {
extern float DEG_TO_RAD_MovementTweenerArbiter;
extern float DEG_1_MovementTweenerArbiter;

void init_DEG_1_MovementTweenerArbiter()
{
    DEG_1_MovementTweenerArbiter = DEG_TO_RAD_MovementTweenerArbiter;
}
}   // namespace ns_init_DEG_1_MovementTweenerArbiter

// @f4 0x142b3a220
namespace ns_init_bUseTweenedAnimationsSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseTweenedAnimationsSC;   // INISetting "bUseTweenedAnimations:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseTweenedAnimationsSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTweenedAnimations:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTweenedAnimations:Pathfinding" (the key of the setting at bUseTweenedAnimationsSC)
void InitINISetting_bUseTweenedAnimations_Pathfinding()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseTweenedAnimationsSC);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bUseTweenedAnimationsSC);
}
}   // namespace ns_init_bUseTweenedAnimationsSC

// @f4 0x142b3a280
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerArbiter {
extern float DEG_15_MovementTweenerArbiter;
extern float fMaxAngleToConsiderForwardC_MovementTweenerArbiter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerArbiter()
{
    fMaxAngleToConsiderForwardC_MovementTweenerArbiter = DEG_15_MovementTweenerArbiter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerArbiter

// @f4 0x142b3a2a0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerArbiter {
extern float DEG_1_MovementTweenerArbiter;
extern float fSmallAngleS_MovementTweenerArbiter;

void init_Movement_Constants_fSmallAngleS_MovementTweenerArbiter()
{
    fSmallAngleS_MovementTweenerArbiter = DEG_1_MovementTweenerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerArbiter

// @f4 0x142b3a2c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerArbiter {
extern float DEG_1_MovementTweenerArbiter;
extern float fSmallAngleSpeedS_MovementTweenerArbiter;

void init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerArbiter()
{
    fSmallAngleSpeedS_MovementTweenerArbiter = DEG_1_MovementTweenerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerArbiter

// @f4 0x142c025b0
namespace ns_atexit_IMovementTweenerAgent_StageString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementTweenerAgent_StageString;
void BSFixedString_dtor(void *object);

void atexit_IMovementTweenerAgent_StageString() { BSFixedString_dtor(&IMovementTweenerAgent_StageString); }
}   // namespace ns_atexit_IMovementTweenerAgent_StageString

// @f4 0x142c025c0
namespace ns_atexit_IMovementQueryTweener_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryTweener_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryTweener_TypeString() { BSFixedString_dtor(&IMovementQueryTweener_TypeString); }
}   // namespace ns_atexit_IMovementQueryTweener_TypeString

// @f4 0x142c025d0
namespace ns_atexit_autoRegisterMovementTweenerArbiter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementArbiter_vftable;
extern void* autoRegisterMovementTweenerArbiter;

void atexit_autoRegisterMovementTweenerArbiter()
{
    autoRegisterMovementTweenerArbiter = &IBSTCreator_MovementArbiter_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementTweenerArbiter

// @f4 0x142c025e0
namespace ns_atexit_bUseTweenedAnimationsSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseTweenedAnimationsSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseTweenedAnimations:Pathfinding" (the key of the setting at bUseTweenedAnimationsSC)
void DestroyINISetting_bUseTweenedAnimations_Pathfinding()
{
	bUseTweenedAnimationsSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseTweenedAnimationsSC));
	Setting_dtor(&bUseTweenedAnimationsSC);
}
}   // namespace ns_atexit_bUseTweenedAnimationsSC

// @f4 0x142c02620
namespace ns_atexit_BSTSingletonImplicit_instance_MovementTweenerArbiter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementAgentDataTracker_vftable_3;
extern void* BSTSingletonImplicit_instance_50;

void atexit_BSTSingletonImplicit_instance_MovementTweenerArbiter()
{
    BSTSingletonImplicit_instance_50 = &IMovementAgentDataTracker_vftable_3;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementTweenerArbiter

// @f4 0x142c02630
namespace ns_atexit_MovementTweenerArbiter_QClassArbiterType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementTweenerArbiter;
void BSFixedString_dtor(void *object);

void atexit_MovementTweenerArbiter_QClassArbiterType_typeString() { BSFixedString_dtor(&typeString_MovementTweenerArbiter); }
}   // namespace ns_atexit_MovementTweenerArbiter_QClassArbiterType_typeString
