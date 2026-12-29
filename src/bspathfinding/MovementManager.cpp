// Functions of bspathfinding/MovementManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x142518550
namespace ns_MovementManager_ctor {
struct EngineHeap;
extern EngineHeap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(EngineHeap*,unsigned*);
extern void* MemoryManager_Allocate(EngineHeap*,size_t,unsigned,bool);
inline void* movementStorage(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,size,0,false);
}

struct MovementArbitrator {
    virtual ~MovementArbitrator();
    long references;
    MovementArbitrator() : references(0) {}
};
struct MovementArbitrationAverageFloat : MovementArbitrator { virtual ~MovementArbitrationAverageFloat(); };
struct MovementArbitrationMaxWeightPoint : MovementArbitrator { virtual ~MovementArbitrationMaxWeightPoint(); };
struct MovementArbitrationMaxWeightParameters : MovementArbitrator { virtual ~MovementArbitrationMaxWeightParameters(); };
struct IdleResult {
    virtual ~IdleResult();
    virtual void release() = 0;
    virtual void retain() = 0;
};
struct NullMovementSelectIdleResult : IdleResult {
    virtual ~NullMovementSelectIdleResult();
    virtual void release();
    virtual void retain();
};
struct MovementState { long references; };
struct MovementDefaults {
    MovementArbitrator* primary;
    MovementArbitrator* average;
    MovementArbitrator* point;
    MovementArbitrator* parameters;
    MovementArbitrator* secondary;
    IdleResult* idle;
    MovementState* state;
};
extern MovementDefaults* BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;
extern MovementArbitrator* MovementArbitrationVectorAdd_ctor(void*);
extern MovementArbitrator* MovementMessageBlocked_ctor(void*);
extern MovementState* BSPathingSolution_ctor(void*);
inline void retainArbitrator(MovementArbitrator*& slot,MovementArbitrator* value) {
    slot=value;
    if(value) _InterlockedIncrement(&value->references);
}

MovementDefaults* MovementManager_ctor(MovementDefaults* defaults) {
    BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS=defaults;
    void* block=movementStorage(16);
    retainArbitrator(defaults->primary,block ? MovementArbitrationVectorAdd_ctor(block) : 0);
    retainArbitrator(defaults->average,new(movementStorage(sizeof(MovementArbitrationAverageFloat))) MovementArbitrationAverageFloat);
    retainArbitrator(defaults->point,new(movementStorage(sizeof(MovementArbitrationMaxWeightPoint))) MovementArbitrationMaxWeightPoint);
    retainArbitrator(defaults->parameters,new(movementStorage(sizeof(MovementArbitrationMaxWeightParameters))) MovementArbitrationMaxWeightParameters);
    block=movementStorage(16);
    retainArbitrator(defaults->secondary,block ? MovementMessageBlocked_ctor(block) : 0);
    IdleResult* result=new(movementStorage(sizeof(NullMovementSelectIdleResult))) NullMovementSelectIdleResult;
    defaults->idle=result;
    if(result) result->retain();
    block=movementStorage(176);
    MovementState* state=block ? BSPathingSolution_ctor(block) : 0;
    defaults->state=state;
    if(state) _InterlockedIncrement(&state->references);
    return defaults;
}
}   // namespace ns_MovementManager_ctor

// @f4 0x1425187d0
namespace ns_MovementManager_dtor {
struct Object;
struct Type1_30;
class Type2_28;
class Type3_20;
class Type4_18;
class Type5_10;
class Type6_8;
class Type7_0;

struct Object
{
	Type7_0* p0;
	Type6_8* p8;
	Type5_10* p10;
	Type4_18* p18;
	Type3_20* p20;
	Type2_28* p28;
	Type1_30* p30;
};

struct Type1_30
{
	volatile long u0;
};

class Type2_28
{

public:
	virtual void V0(unsigned int);
	virtual void V1();
	virtual void V2();
	virtual unsigned int V3();
};

class Type3_20
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_18
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type5_10
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type6_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type7_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS;
void BSPathingSolution_dtor(Type1_30*);
void MemoryManager_UpdateInitState(void*, void*);

void MovementManager_dtor(Object* apThis)
{
	Type1_30* p302 = apThis->p30;
	if (p302)
	{
	if (!_InterlockedDecrement(&p302->u0))
	{
	BSPathingSolution_dtor(p302);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p302, false);
	}
	}
	Type2_28* p282 = apThis->p28;
	if (p282)
	{
	unsigned int r3 = p282->V3();
	if (!(unsigned int)r3)
	{
	p282->V0(1);
	}
	}
	Type3_20* p202 = apThis->p20;
	if (p202)
	{
	if (!_InterlockedDecrement(&p202->u8))
	{
	p202->V0(1);
	}
	}
	Type4_18* p182 = apThis->p18;
	if (p182)
	{
	if (!_InterlockedDecrement(&p182->u8))
	{
	p182->V0(1);
	}
	}
	Type5_10* p102 = apThis->p10;
	if (p102)
	{
	if (!_InterlockedDecrement(&p102->u8))
	{
	p102->V0(1);
	}
	}
	Type6_8* v5 = apThis->p8;
	if (v5)
	{
	if (!_InterlockedDecrement(&v5->u8))
	{
	v5->V0(1);
	}
	}
	Type7_0* v6 = apThis->p0;
	if (v6)
	{
	if (!_InterlockedDecrement(&v6->u8))
	{
	v6->V0(1);
	}
	}
	BSTSingletonExplicit_MovementManager_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_MovementManager_dtor

// @f4 0x1425188e0
namespace ns_BSTSmartPointer_ctor_NullMovementSelectIdleResult {
extern "C" {
    void BSTSmartPointer_ctor_IMovementPlayIdleResult_BSTSmartPointerIntrusiveRefCount_Callee(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSTSmartPointer_ctor_NullMovementSelectIdleResult(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {

        void** vtable = *(void***)value;
        void (*func)(void*) = (void (*)(void*))vtable[2];
        func(value);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_ctor_NullMovementSelectIdleResult

// @f4 0x142518c70
namespace ns_MovementArbitrationAverage_float_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_float_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationAverage_float_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_float_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementArbitrationAverage_float_scalar_deleting_dtor

// @f4 0x142518cc0
namespace ns_MovementArbitrationMaxWeight_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationMaxWeight_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementArbitrationMaxWeight_scalar_deleting_dtor

// @f4 0x142518d10
namespace ns_MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationMaxWeight_NiPoint3_scalar_deleting_dtor

// @f4 0x142518d60
namespace ns_MovementArbitrationScheme_float_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const MovementArbitrationScheme_float_vftable[];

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

    EventSink* MovementArbitrationScheme_float_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::MovementArbitrationScheme_float_scalar_deleting_dtor(uint32_t flags)
{
    vftable = MovementArbitrationScheme_float_vftable;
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
}   // namespace ns_MovementArbitrationScheme_float_scalar_deleting_dtor

// @f4 0x142518db0
namespace ns_MovementArbitrationScheme_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationScheme_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementArbitrationScheme_scalar_deleting_dtor

// @f4 0x142518e00
namespace ns_MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationScheme_NiPoint3_scalar_deleting_dtor

// @f4 0x142518e50
namespace ns_MovementArbitrationAverageFloat_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementArbitrationScheme_float_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementArbitrationAverageFloat_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = MovementArbitrationScheme_float_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementArbitrationAverageFloat_scalar_deleting_dtor

// @f4 0x142518ea0
namespace ns_MovementArbitrationMaxWeightParameters_scalar_deleting_dtor {
struct MovementArbitrationMaxWeightParameters_scalar_deleting_dtor_Object {
    void** vtable;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* MovementArbitrationScheme_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: resets the vtable to the base scheme and releases the object on request.
MovementArbitrationMaxWeightParameters_scalar_deleting_dtor_Object* MovementArbitrationMaxWeightParameters_scalar_deleting_dtor(MovementArbitrationMaxWeightParameters_scalar_deleting_dtor_Object* object, uint32_t flags)
{
    object->vtable = MovementArbitrationScheme_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementArbitrationMaxWeightParameters_scalar_deleting_dtor

// @f4 0x142518ef0
namespace ns_MovementArbitrationMaxWeightPoint_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class NiPoint3;

// src: RTTI (MovementArbitrationScheme<NiPoint3>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class MovementArbitrationScheme
{
public:
	virtual ~MovementArbitrationScheme() {}

	void* MovementArbitrationMaxWeightPoint_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* MovementArbitrationScheme<NiPoint3>::MovementArbitrationMaxWeightPoint_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbitrationScheme::~MovementArbitrationScheme();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbitrationMaxWeightPoint_scalar_deleting_dtor

// @f4 0x142518f40
namespace ns_NullMovementSelectIdleResult_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMovementPlayIdleResult_dtor(void*, int);

void* NullMovementSelectIdleResult_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMovementPlayIdleResult_dtor(apArg1, apArg2);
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
}   // namespace ns_NullMovementSelectIdleResult_scalar_deleting_dtor

// @f4 0x142518ff0
namespace ns_BSTSmartPointerIntrusiveRefCount_NullMovementSelectIdleResult_Acquire {
struct Self {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Notify();
};

// Calls the object's third virtual function when the object is not null; returns the object.
Self* BSTSmartPointerIntrusiveRefCount_NullMovementSelectIdleResult_Acquire(Self* object)
{
    if (object) {
        object->Notify();
    }
    return object;
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_NullMovementSelectIdleResult_Acquire

// @f4 0x142519110
namespace ns_MovementArbitrationMaxWeight_Arbitrate {
void MovementArbitrationMaxWeight_DoArbitrate(void*, void*, void*);

void MovementArbitrationMaxWeight_Arbitrate(void* apArg1, void* apArg2, void* apArg3)
{
    MovementArbitrationMaxWeight_DoArbitrate(apArg2, apArg3, apArg3);
}
}   // namespace ns_MovementArbitrationMaxWeight_Arbitrate

// @f4 0x142519120
namespace ns_MovementArbitrationMaxWeight_NiPoint3_Arbitrate {
void MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(void *first, void *second);

void MovementArbitrationMaxWeight_NiPoint3_Arbitrate(void *, void *first, void *second) {
  MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(first, second);
}
}   // namespace ns_MovementArbitrationMaxWeight_NiPoint3_Arbitrate

// @f4 0x142519260
namespace ns_MovementArbitrationMaxWeight_NiPoint3_DoArbitrate {
struct Sample
{
    float weight;
    float x;
    float y;
    float z;
};

struct Vec3
{
    float x;
    float y;
    float z;
};

class Iter
{
public:
    virtual void Dummy00();
    virtual bool First(Sample* out);
    virtual bool Next(Sample* out);

    bool MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(Vec3* best);
};

// Finds the sample with the largest weight; returns whether that weight is positive.
bool Iter::MovementArbitrationMaxWeight_NiPoint3_DoArbitrate(Vec3* best)
{
    Sample s;
    s.weight = 0.0f;
    bool result = false;
    if (First(&s)) {
        float bestWeight = s.weight;
        best->x = s.x;
        best->y = s.y;
        best->z = s.z;
        while (Next(&s)) {
            if (s.weight > bestWeight) {
                bestWeight = s.weight;
                best->x = s.x;
                best->y = s.y;
                best->z = s.z;
            }
        }
        result = bestWeight > 0.0f;
    }
    return result;
}
}   // namespace ns_MovementArbitrationMaxWeight_NiPoint3_DoArbitrate

// @f4 0x142519340
namespace ns_NullMovementSelectIdleResult_OnPlayIdleResult {
class NullMovementSelectIdleResult;

void NullMovementSelectIdleResult_OnPlayIdleResult(NullMovementSelectIdleResult*)
{
}
}   // namespace ns_NullMovementSelectIdleResult_OnPlayIdleResult

// @f4 0x142519350
namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationAverageFloat_Release {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_MovementArbitrationAverageFloat_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationAverageFloat_Release

// @f4 0x142519370
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightParameters {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightParameters(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightParameters

// @f4 0x142519390
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightPoint {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightPoint(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_MovementArbitrationMaxWeightPoint

// @f4 0x1425193b0
namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationVectorAdd_Release {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_MovementArbitrationVectorAdd_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_MovementArbitrationVectorAdd_Release

// @f4 0x1425193d0
namespace ns_BSTSmartPointerIntrusiveRefCount_MovementMessageBlocked_Release {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_MovementMessageBlocked_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_MovementMessageBlocked_Release

// @f4 0x142b3b380
namespace ns_init_MovementManager_CurrentMovementStateInterfaceName {
class BSFixedString;

extern BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_MovementManager_CurrentMovementStateInterfaceName();

// src: The initializer's string literal supplies the name.
void InitializeCurrentMovementStateFixedString()
{
    BSFixedString_ctor_char(&MovementManager_CurrentMovementStateInterfaceName, "CurrentMovementState");
    atexit_atonexit(atexit_MovementManager_CurrentMovementStateInterfaceName);
}
}   // namespace ns_init_MovementManager_CurrentMovementStateInterfaceName

// @f4 0x142b3b3b0
namespace ns_init_DEG_15_MovementManager {
extern float DEG_1_MovementManager;
extern float real_41700000;
extern float DEG_15_MovementManager;

void init_DEG_15_MovementManager()
{
	DEG_15_MovementManager = real_41700000 * DEG_1_MovementManager;
}
}   // namespace ns_init_DEG_15_MovementManager

// @f4 0x142b3b3d0
namespace ns_init_DEG_1_MovementManager {
extern float DEG_TO_RAD_MovementManager;
extern float DEG_1_MovementManager;

void init_DEG_1_MovementManager()
{
    DEG_1_MovementManager = DEG_TO_RAD_MovementManager;
}
}   // namespace ns_init_DEG_1_MovementManager

// @f4 0x142b3b3f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementManager {
extern float DEG_15_MovementManager;
extern float fMaxAngleToConsiderForwardC_MovementManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementManager()
{
    fMaxAngleToConsiderForwardC_MovementManager = DEG_15_MovementManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementManager

// @f4 0x142b3b410
namespace ns_init_Movement_Constants_fSmallAngleS_MovementManager {
extern float DEG_1_MovementManager;
extern float fSmallAngleS_MovementManager;

void init_Movement_Constants_fSmallAngleS_MovementManager()
{
    fSmallAngleS_MovementManager = DEG_1_MovementManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementManager

// @f4 0x142b3b430
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementManager {
extern float DEG_1_MovementManager;
extern float fSmallAngleSpeedS_MovementManager;

void init_Movement_Constants_fSmallAngleSpeedS_MovementManager()
{
    fSmallAngleSpeedS_MovementManager = DEG_1_MovementManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementManager

// @f4 0x142c02aa0
namespace ns_atexit_MovementManager_CurrentMovementStateInterfaceName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementManager_CurrentMovementStateInterfaceName;
void BSFixedString_dtor(void *object);

void atexit_MovementManager_CurrentMovementStateInterfaceName() { BSFixedString_dtor(&MovementManager_CurrentMovementStateInterfaceName); }
}   // namespace ns_atexit_MovementManager_CurrentMovementStateInterfaceName
