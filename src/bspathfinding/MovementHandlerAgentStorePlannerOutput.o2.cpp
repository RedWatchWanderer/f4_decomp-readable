// Functions of bspathfinding/MovementHandlerAgentStorePlannerOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x142551040
namespace ns_MovementHandlerAgentStorePlannerOutput_dtor {
// MovementHandlerAgentStorePlannerOutput_dtor: runs IMovementQueryDesiredDeltas_dtor on its part at +0x20, then MovementHandlerAgent_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void IMovementQueryDesiredDeltas_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner part;  // 20

    void MovementHandlerAgent_dtor();
    void MovementHandlerAgentStorePlannerOutput_dtor();
};

void Object::MovementHandlerAgentStorePlannerOutput_dtor()
{
    part.IMovementQueryDesiredDeltas_dtor();
    MovementHandlerAgent_dtor();
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_dtor

// @f4 0x142551080
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput {
class MovementAgent;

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
//   AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput

// @f4 0x1425510d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142551120
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput

// @f4 0x142551170
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput {
class MovementAgent;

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
//   BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStorePlannerOutput

// @f4 0x1425511c0
namespace ns_MovementHandlerAgentStorePlannerOutput_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void IMovementQueryDesiredDeltas_dtor(void* ptr);
void MovementHandlerAgent_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementHandlerAgentStorePlannerOutput_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    IMovementQueryDesiredDeltas_dtor(self + 32);
    MovementHandlerAgent_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementHandlerAgentStorePlannerOutput_scalar_deleting_dtor

// @f4 0x142551230
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentStorePlannerOutput {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStorePlannerOutput;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementHandlerAgentStorePlannerOutput_ctor(void* memory);  // MovementHandlerAgentStorePlannerOutput's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerAgentStorePlannerOutput on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return MovementHandlerAgentStorePlannerOutput_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentStorePlannerOutput

// @f4 0x142551280
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentStorePlannerOutput {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentStorePlannerOutput(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentStorePlannerOutput
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3f480
namespace ns_init_DEG_15_MovementHandlerAgentStorePlannerOutput {
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentStorePlannerOutput;

void init_DEG_15_MovementHandlerAgentStorePlannerOutput()
{
	DEG_15_MovementHandlerAgentStorePlannerOutput = real_41700000 * DEG_1_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentStorePlannerOutput

// @f4 0x142b3f4a0
namespace ns_init_DEG_1_MovementHandlerAgentStorePlannerOutput {
extern float DEG_TO_RAD_MovementHandlerAgentStorePlannerOutput;
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;

void init_DEG_1_MovementHandlerAgentStorePlannerOutput()
{
    DEG_1_MovementHandlerAgentStorePlannerOutput = DEG_TO_RAD_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentStorePlannerOutput

// @f4 0x142b3f5e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput {
extern float DEG_15_MovementHandlerAgentStorePlannerOutput;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput = DEG_15_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStorePlannerOutput

// @f4 0x142b3f600
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStorePlannerOutput {
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;
extern float fSmallAngleS_MovementHandlerAgentStorePlannerOutput;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStorePlannerOutput()
{
    fSmallAngleS_MovementHandlerAgentStorePlannerOutput = DEG_1_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStorePlannerOutput

// @f4 0x142b3f620
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput {
extern float DEG_1_MovementHandlerAgentStorePlannerOutput;
extern float fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput()
{
    fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput = DEG_1_MovementHandlerAgentStorePlannerOutput;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStorePlannerOutput

// @f4 0x142c03cc0
namespace ns_atexit_autoRegisterMovementHandlerAgentStorePlannerOutput {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentStorePlannerOutput;

void atexit_autoRegisterMovementHandlerAgentStorePlannerOutput()
{
    autoRegisterMovementHandlerAgentStorePlannerOutput = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentStorePlannerOutput

// @f4 0x142c03cd0
namespace ns_atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentStorePlannerOutput;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentStorePlannerOutput); }
}   // namespace ns_atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString
