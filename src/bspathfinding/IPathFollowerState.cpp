// Functions of bspathfinding/IPathFollowerState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x142567810
namespace ns_IPathFollowerState_ctor {
struct DispatchObject142567810 { const void* dispatch; };
extern const char IPathFollowerState_vftable[];

DispatchObject142567810* IPathFollowerState_ctor(DispatchObject142567810* self)
{
    self->dispatch = IPathFollowerState_vftable;
    return self;
}
}   // namespace ns_IPathFollowerState_ctor

// @f4 0x142567830
namespace ns_IPathFollowerState_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathFollowerState_vftable[];
}

void IPathFollowerState_dtor(void* self)
{
    *(void**)self = IPathFollowerState_vftable;
}
}   // namespace ns_IPathFollowerState_dtor

// @f4 0x142567850
namespace ns_PathFollowerStateUpdateData_ctor {
struct Arg1;
struct Type1_0;
struct Object;
struct Arg2;
struct Type4_0;
class Arg3;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x8];
	volatile long u8;
};

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Type1_0* p20;
	Type4_0* p28;
	Arg3* p30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	float f48;
	float f4c;
	float f50;
};

struct Arg2
{
	Type4_0* p0;
};

struct Type4_0
{
	volatile long u0;
};

class Arg3
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(Object*);
	virtual void V4(void*);
};

Object* PathFollowerStateUpdateData_ctor(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, float afArg6, float afArg7, float afArg8)
{
	apThis->p20 = apArg1->p0;
	Type1_0* v0 = (Type1_0*)apArg1->p0;
	if (v0)
	{
	_InterlockedIncrement(&v0->u8);
	}
	apThis->p28 = apArg2->p0;
	Type4_0* v1 = (Type4_0*)apArg2->p0;
	if (v1)
	{
	_InterlockedIncrement(&v1->u0);
	}
	apThis->u38 = auiArg4;
	apThis->p30 = apArg3;
	apThis->f48 = afArg6;
	apThis->f4c = afArg7;
	apThis->u40 = auiArg5;
	apThis->f50 = afArg8;
	apArg3->V3(apThis);
	apThis->p30->V4(&apThis->k10);
	return apThis;
}
}   // namespace ns_PathFollowerStateUpdateData_ctor

// @f4 0x1425678e0
namespace ns_ICheckEndReachedFunctor_ctor {
struct DispatchObject1425678e0 { const void* dispatch; };
extern const char ICheckEndReachedFunctor_vftable[];

DispatchObject1425678e0* ICheckEndReachedFunctor_ctor(DispatchObject1425678e0* self)
{
    self->dispatch = ICheckEndReachedFunctor_vftable;
    return self;
}
}   // namespace ns_ICheckEndReachedFunctor_ctor

// @f4 0x142567900
namespace ns_ICheckEndReachedFunctor_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char ICheckEndReachedFunctor_vftable[];
}

void ICheckEndReachedFunctor_dtor(void* self)
{
    *(void**)self = ICheckEndReachedFunctor_vftable;
}
}   // namespace ns_ICheckEndReachedFunctor_dtor

// @f4 0x142567920
namespace ns_ICheckEndReachedFunctor_SaveGame {
struct CheckStoppedMovingFunctor;

// src: RTTI (slot 2 of CheckStoppedMovingFunctor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ICheckEndReachedFunctor_SaveGame(CheckStoppedMovingFunctor* object)
{
}
}   // namespace ns_ICheckEndReachedFunctor_SaveGame

// @f4 0x142567930
namespace ns_ICheckEndReachedFunctor_LoadGame {
struct CheckStoppedMovingFunctor;

// src: RTTI (slot 3 of CheckStoppedMovingFunctor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ICheckEndReachedFunctor_LoadGame(CheckStoppedMovingFunctor* object)
{
}
}   // namespace ns_ICheckEndReachedFunctor_LoadGame

// @f4 0x142567940
namespace ns_ICheckEndReachedFunctorMapper_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char ICheckEndReachedFunctorMapper_vftable[];
}

void ICheckEndReachedFunctorMapper_dtor(void* self)
{
    *(void**)self = ICheckEndReachedFunctorMapper_vftable;
}
}   // namespace ns_ICheckEndReachedFunctorMapper_dtor

// @f4 0x1425679a0
namespace ns_ICheckEndReachedFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ICheckEndReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class ICheckEndReachedFunctor
{
public:
	virtual ~ICheckEndReachedFunctor() {}

	void* ICheckEndReachedFunctor_scalar_deleting_dtor(unsigned int flags);
};

void* ICheckEndReachedFunctor::ICheckEndReachedFunctor_scalar_deleting_dtor(unsigned int flags)
{
	this->ICheckEndReachedFunctor::~ICheckEndReachedFunctor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ICheckEndReachedFunctor_scalar_deleting_dtor

// @f4 0x1425679f0
namespace ns_IPathFollowerState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathFollowerState, vtable slot 0 is its scalar deleting destructor)
class IPathFollowerState
{
public:
	virtual ~IPathFollowerState() {}

	void* IPathFollowerState_scalar_deleting_dtor(unsigned int flags);
};

void* IPathFollowerState::IPathFollowerState_scalar_deleting_dtor(unsigned int flags)
{
	this->IPathFollowerState::~IPathFollowerState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IPathFollowerState_scalar_deleting_dtor

// @f4 0x142b40610
namespace ns_init_DEG_15_IPathFollowerState {
extern float DEG_1_IPathFollowerState;
extern float DEG_15_IPathFollowerState;

// Derives one global setting from another at startup.
void init_DEG_15_IPathFollowerState()
{
    DEG_15_IPathFollowerState = DEG_1_IPathFollowerState * 15.0f;
}
}   // namespace ns_init_DEG_15_IPathFollowerState

// @f4 0x142b40630
namespace ns_init_DEG_1_IPathFollowerState {
extern float DEG_TO_RAD_IPathFollowerState;
extern float DEG_1_IPathFollowerState;

void init_DEG_1_IPathFollowerState()
{
    DEG_1_IPathFollowerState = DEG_TO_RAD_IPathFollowerState;
}
}   // namespace ns_init_DEG_1_IPathFollowerState

// @f4 0x142b40650
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IPathFollowerState {
extern float DEG_15_IPathFollowerState;
extern float fMaxAngleToConsiderForwardC_IPathFollowerState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_IPathFollowerState()
{
    fMaxAngleToConsiderForwardC_IPathFollowerState = DEG_15_IPathFollowerState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IPathFollowerState

// @f4 0x142b40670
namespace ns_init_Movement_Constants_fSmallAngleS_IPathFollowerState {
extern float DEG_1_IPathFollowerState;
extern float fSmallAngleS_IPathFollowerState;

void init_Movement_Constants_fSmallAngleS_IPathFollowerState()
{
    fSmallAngleS_IPathFollowerState = DEG_1_IPathFollowerState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_IPathFollowerState

// @f4 0x142b40690
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IPathFollowerState {
extern float DEG_1_IPathFollowerState;
extern float fSmallAngleSpeedS_IPathFollowerState;

void init_Movement_Constants_fSmallAngleSpeedS_IPathFollowerState()
{
    fSmallAngleSpeedS_IPathFollowerState = DEG_1_IPathFollowerState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IPathFollowerState
