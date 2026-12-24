// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "hkPlanarPrelude.h"

// @f4 0x140014a00
namespace ns_BGSProcedureRange_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureRange_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureRange_lambda_3763db3e_ctor

// @f4 0x140014a20
namespace ns_BGSProcedureRange_lambda_3763db3e_operator_call {
void BSTSmartPointerPrivate_IfHelperDummy();

struct Entry
{
    void* refCount;
};

struct Holder
{
    Entry* current;
    Entry** slot;
};

bool BGSProcedureRange_lambda_3763db3e_operator_call(Holder* self, Entry* other)
{
    void (*currentHelper)() = BSTSmartPointerPrivate_IfHelperDummy;
    if (self->current->refCount == 0)
    {
        currentHelper = nullptr;
    }
    void (*otherHelper)() = BSTSmartPointerPrivate_IfHelperDummy;
    if (other->refCount == 0)
    {
        otherHelper = nullptr;
    }
    if (otherHelper == currentHelper)
    {
        *self->slot = other;
    }
    return *self->slot == nullptr;
}
}   // namespace ns_BGSProcedureRange_lambda_3763db3e_operator_call

// @f4 0x140014a60
namespace ns_hkMath_quadReciprocal_BGSProcedureRange {
extern const __m128 hkMath_hkSse_floatTwo;

__m128 hkMath_quadReciprocal_BGSProcedureRange(const __m128* value)
{
    __m128 c = hkMath_hkSse_floatTwo;
    __m128 r = _mm_rcp_ps(*value);
    __m128 p = _mm_mul_ps(*value, r);
    __m128 q = _mm_sub_ps(c, p);
    return _mm_mul_ps(q, r);
}
}   // namespace ns_hkMath_quadReciprocal_BGSProcedureRange

// @f4 0x140014a80
namespace ns_BGSProcedureRange_lambda_3917b636_ctor {
// A 32-bit value wrapper.
struct Value {
    uint32_t value;

    Value& BGSProcedureRange_lambda_3917b636_ctor(const Value& other);
};

// Copies the value from another wrapper and returns this one.
Value& Value::BGSProcedureRange_lambda_3917b636_ctor(const Value& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_BGSProcedureRange_lambda_3917b636_ctor

// @f4 0x140014a90
namespace ns_BGSProcedureRange_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureRange_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureRange_lambda_3917b636_operator_call

// @f4 0x140014ae0
namespace ns_BGSProcedureRange_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureRange_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureRange_lambda_4b841932_operator_call

// @f4 0x140014b50
namespace ns_BGSProcedureRange_lambda_b4f61d57_operator_call {
// A visitor step: when an item is given, asks the checker about it and keeps the running answer true only while
// every answer is true. Always asks to continue.

typedef unsigned int uint32_t;

class Item;

class Checker
{
public:
    // Slots 0-2 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual bool Check(Item* item);
};

class AllCheck
{
public:
    uint32_t BGSProcedureRange_lambda_b4f61d57_operator_call(uint32_t index, Item* item);

    bool* allPassed;
    Checker* checker;
};

uint32_t AllCheck::BGSProcedureRange_lambda_b4f61d57_operator_call(uint32_t index, Item* item)
{
    if (item)
        *allPassed &= checker->Check(item);
    return 1;
}
}   // namespace ns_BGSProcedureRange_lambda_b4f61d57_operator_call

// @f4 0x140014bb0
namespace ns_BGSProcedureRange_lambda_8070c6ed_operator_call {
struct Validator
{
    virtual void* unknown000();
    virtual void* unknown008();
    virtual void* unknown010();
    virtual void* unknown018();
    virtual bool unknown020(void* argument);
};

struct ValidationContext
{
    bool* accepted;
    Validator* validator;
};

int BGSProcedureRange_lambda_8070c6ed_operator_call(ValidationContext* context, void* category, void* argument)
{
    if (argument == NULL)
        return 1;
    Validator* validator = context->validator;
    bool* accepted = context->accepted;
    bool valid = validator->unknown020(argument);
    *accepted &= valid;
    return 1;
}
}   // namespace ns_BGSProcedureRange_lambda_8070c6ed_operator_call

// @f4 0x140014bf0
namespace ns_BGSProcedureRange_ctor {
struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t allocationFlags;
    bool active;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
        active = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable BGSProcedureBase_vftable;
extern ProcedureVTable BGSProcedureRange_vftable;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ConditionArray conditions;

    void Initialize()
    {
        vtable = &BGSProcedureBase_vftable;
        conditions.Initialize();
    }
};

struct BGSProcedureRange : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        void Clear()
        {
            id = 0;
            object = 0;
        }
    };

    Target target;

    BGSProcedureRange* BGSProcedureRange_ctor();
};

BGSProcedureRange* BGSProcedureRange::BGSProcedureRange_ctor()
{
    Initialize();
    target.Clear();
    vtable = &BGSProcedureRange_vftable;
    return this;
}
}   // namespace ns_BGSProcedureRange_ctor

// @f4 0x140014c70
namespace ns_BGSProcedureRange_GetNumParamsExpected {
// BGSProcedureRange_GetNumParamsExpected: returns the constant 15.
// src: reasoned â€” immediate-return shape.
int BGSProcedureRange_GetNumParamsExpected(void* self) { return 15; }
}   // namespace ns_BGSProcedureRange_GetNumParamsExpected

// @f4 0x140014c80
namespace ns_BGSProcedureRange_GetCanSucceed {
// Always true (a trivial override).
bool BGSProcedureRange_GetCanSucceed()
{
    return true;
}
}   // namespace ns_BGSProcedureRange_GetCanSucceed

// @f4 0x140014c90
namespace ns_BGSProcedureRange_Process {
void BGSProcedureRange_ProcessLow(void*, void*);
void BGSProcedureRange_UpdateLeader(void*, void*);
void BGSProcedureRange_UpdateStartIdlingCooldown(void*, void*);
bool BGSProcedureRange_DoGuidedRanging(void*, void*);
void BGSProcedureRange_DoDynamicRanging(void*, void*);

struct VClass {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9(void* arg) = 0;
};

struct Inner {
    char pad[0x2c];
    int field2c;
};

struct Arg2 {
    Inner* ptr;
};

void BGSProcedureRange_Process(VClass* self, Arg2* arg2)
{
    self->v9(arg2);
    int v = arg2->ptr->field2c;
    if (v < 0)
        return;
    if (v > 1) {
        if (v <= 3)
            BGSProcedureRange_ProcessLow(self, arg2);
    } else {
        BGSProcedureRange_UpdateLeader(self, arg2);
        BGSProcedureRange_UpdateStartIdlingCooldown(self, arg2);
        if (!BGSProcedureRange_DoGuidedRanging(self, arg2))
            BGSProcedureRange_DoDynamicRanging(self, arg2);
    }
}
}   // namespace ns_BGSProcedureRange_Process

// @f4 0x140014d10
namespace ns_BGSProcedureRange_ProcessHigh {
struct FormProcessor;
struct FormContext;

void BGSProcedureRange_UpdateLeader(FormProcessor* processor, FormContext* context);
void BGSProcedureRange_UpdateStartIdlingCooldown(FormProcessor* processor, FormContext* context);
bool BGSProcedureRange_DoGuidedRanging(FormProcessor* processor, FormContext* context);
void BGSProcedureRange_DoDynamicRanging(FormProcessor* processor, FormContext* context);

void BGSProcedureRange_ProcessHigh(FormProcessor* processor, FormContext* context)
{
    BGSProcedureRange_UpdateLeader(processor, context);
    BGSProcedureRange_UpdateStartIdlingCooldown(processor, context);
    if (!BGSProcedureRange_DoGuidedRanging(processor, context))
    {
        BGSProcedureRange_DoDynamicRanging(processor, context);
    }
}
}   // namespace ns_BGSProcedureRange_ProcessHigh

// @f4 0x140014d60
namespace ns_BGSProcedureRange_ProcessLow {
extern const float real_44000000;
extern float NormalRangingSettingsSC_MaxRangingSpeed;
extern float DefaultRotationSpeedMultS_BGSProcedureRange;
extern float DefaultRotationSpeedMultS_y_BGSProcedureRange;
extern float DefaultRotationSpeedMultS_z_BGSProcedureRange;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

class BGSProcessParams;
class IProcedureTreeExecState;
class Actor;
class TESObjectREFR;
class TESWorldSpace;
class IPackageData;
class PathingRequest;

class BGSProcessContext {
public:
	BGSProcessParams* rParams;            // 0x00
	IProcedureTreeExecState* rExecState;  // 0x08
	bool bNodeDone;                       // 0x10
	bool bNodeSucceeded;                  // 0x11
	bool bSuccessCompletesPackage;        // 0x12
};

class BGSProcedureRange;

void BGSProcedureRange_UpdateLeader(const BGSProcedureRange* self, BGSProcessContext* context); // BGSProcedureRange::UpdateLeader  // src: PDB 1.10.155
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* ref); // TESObjectREFR::GetWorldSpace  // src: PDB 1.10.155
IPackageData* BGSProcedureBase_ParameterArray_GetParam_2(void* parameters, unsigned int index, void* packageData); // BGSProcedureBase::ParameterArray::GetParam  // src: PDB 1.10.155
PathingRequest* PathingRequest_ctor(PathingRequest* request); // PathingRequest::PathingRequest  // src: PDB 1.10.155
void* Actor_GetLocationOnActor(Actor* actor); // Actor::GetLocationOnActor  // src: PDB 1.10.155
float Actor_GetNormalizedAcceleration(Actor* actor); // Actor::GetNormalizedAcceleration  // src: PDB 1.10.155
float Actor_GetNormalizedDeceleration(Actor* actor); // Actor::GetNormalizedDeceleration  // src: PDB 1.10.155
float Actor_GetNormalizedAngleAcceleration(Actor* actor); // Actor::GetNormalizedAngleAcceleration  // src: PDB 1.10.155
void Actor_SetPathfindingGoal_BSTSmartPointer(Actor* actor, void* goal); // Actor::SetPathfindingGoal  // src: PDB 1.10.155
void Actor_BuildRequest_TESObjectCELL(Actor* actor, void* request, void* location, void* parentCell, TESWorldSpace* worldSpace, float targetRadius, void* goal, bool a8); // Actor::BuildRequest  // src: PDB 1.10.155
char Actor_IsPathingComplete(Actor* actor); // Actor::IsPathingComplete  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* initFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void BSPathingSolution_dtor(void* solution); // BSPathingSolution::~BSPathingSolution  // src: PDB 1.10.155

class BGSProcedureRange {
public:
	void ProcessLow(BGSProcessContext& arContext) const; // src: PC_PDB_2019 0x140014d60
};

// src: PC_PDB_2019 0x140014d60
void BGSProcedureRange::ProcessLow(BGSProcessContext& arContext) const
{
	IProcedureTreeExecState* rExecState = arContext.rExecState;
	if (*(unsigned int*)((char*)rExecState + 0xC0) != 3) {
		*(unsigned int*)((char*)rExecState + 0xC0) = 3;
		void** pV5 = (void**)((char*)rExecState + 0xA0);
		void* v5 = *pV5;
		if (v5 != 0) {
			*pV5 = 0;
			if (_InterlockedDecrement((long*)((char*)v5 + 8)) == 0) {
				(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)v5))(v5, 1);
			}
		}
		void* pathingSolution = *(void**)((char*)rExecState + 0xC8);
		if (pathingSolution != 0) {
			*(void**)((char*)rExecState + 0xC8) = 0;
			if (_InterlockedDecrement((long*)pathingSolution) == 0) {
				BSPathingSolution_dtor(pathingSolution);
				if (MemoryManager_Instance_uiinitFence != 2) {
					MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
				}
				MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pathingSolution, false);
			}
		}
	}

	void** requestSlot = (void**)((char*)rExecState + 0xA0);
	Actor* processingActor = *(Actor**)arContext.rParams;
	if (*requestSlot == 0 || Actor_IsPathingComplete(processingActor) != 0) {
		BGSProcedureRange_UpdateLeader(this, &arContext);
		void* targetRef = *(void**)((char*)rExecState + 0xF8);
		if (targetRef != 0) {
			Actor* locationActor = 0;
			if (*((unsigned char*)targetRef + 0x1A) == 0x41) {
				locationActor = (Actor*)targetRef;
			}
			if (MemoryManager_Instance_uiinitFence != 2) {
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			}
			PathingRequest* newRequest = (PathingRequest*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0, false);
			if (newRequest != 0) {
				newRequest = PathingRequest_ctor(newRequest);
			}
			PathingRequest* oldRequest = (PathingRequest*)*requestSlot;
			if (newRequest != oldRequest) {
				if (newRequest != 0) {
					_InterlockedIncrement((long*)((char*)newRequest + 8));
				}
				*requestSlot = newRequest;
				if (oldRequest != 0) {
					if (_InterlockedDecrement((long*)((char*)oldRequest + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)oldRequest))(oldRequest, 1);
					}
				}
			}

			BGSProcessParams* p2 = arContext.rParams;
			void* packageData = *(void**)((char*)p2 + 0x10);
			IPackageData* param = BGSProcedureBase_ParameterArray_GetParam_2((char*)this + 8, 1, packageData);
			float targetRadius;
			if (param != 0) {
				targetRadius = *(float*)((char*)param + 0x10);
			} else {
				targetRadius = real_44000000;
			}

			void* location;
			if (locationActor != 0) {
				location = Actor_GetLocationOnActor(locationActor);
			} else {
				location = (char*)*(void**)((char*)rExecState + 0xF8) + 0xD0;
			}

			TESObjectREFR* targetObject = (TESObjectREFR*)*(void**)((char*)rExecState + 0xF8);
			void* parentCell = *(void**)((char*)targetObject + 0xB8);
			TESWorldSpace* worldSpace = TESObjectREFR_GetWorldSpace(targetObject);
			Actor_BuildRequest_TESObjectCELL(processingActor, requestSlot, location, parentCell, worldSpace, targetRadius, 0, false);

			void* execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x10) = DefaultRotationSpeedMultS_BGSProcedureRange;
			*(float*)((char*)execData + 0x14) = DefaultRotationSpeedMultS_y_BGSProcedureRange;
			*(float*)((char*)execData + 0x18) = DefaultRotationSpeedMultS_z_BGSProcedureRange;
			void* execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x20) = Actor_GetNormalizedAcceleration(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x24) = Actor_GetNormalizedDeceleration(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x28) = Actor_GetNormalizedAngleAcceleration(processingActor);
			execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x1C) = NormalRangingSettingsSC_MaxRangingSpeed;

			void* desiredGoal = *(void**)((char*)rExecState + 0xA8);
			if (desiredGoal != 0) {
				_InterlockedIncrement((long*)((char*)desiredGoal + 8));
			}
			void* requestObject = *requestSlot;
			void* currentGoal = *(void**)((char*)requestObject + 0x100);
			if (desiredGoal != currentGoal) {
				if (desiredGoal != 0) {
					_InterlockedIncrement((long*)((char*)desiredGoal + 8));
				}
				*(void**)((char*)requestObject + 0x100) = desiredGoal;
				if (currentGoal != 0) {
					if (_InterlockedDecrement((long*)((char*)currentGoal + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)currentGoal))(currentGoal, 1);
					}
				}
			}
			if (desiredGoal != 0) {
				if (_InterlockedDecrement((long*)((char*)desiredGoal + 8)) == 0) {
					(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)desiredGoal))(desiredGoal, 1);
				}
			}

			requestObject = *requestSlot;
			*((unsigned char*)requestObject + 0x83) &= 0xFE;
			*((unsigned char*)requestObject + 0x83) |= 2;
			Actor_SetPathfindingGoal_BSTSmartPointer(processingActor, requestSlot);
		}
	}
}
}   // namespace ns_BGSProcedureRange_ProcessLow

// @f4 0x1400151e0
namespace ns_BGSProcedureRange_UpdateStartIdlingCooldown {
struct Subobject128 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual float Slot5();
};

struct Object;
typedef bool (*ObjectPredicate)(Object*);

struct Object {
    ObjectPredicate* vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1B[0x10D];
    Subobject128 subobject;
    uint8_t pad130[0x1D0];
    void* state;
};

struct Reference {
    uint8_t pad00[0xF8];
    Object* baseForm;
};

struct Arguments {
    Object** source;
    Reference* target;
};

extern "C" {
extern float real_40a00000;
extern void* pPlayer_2;
Object* PlayerCharacter_GetActorDoingPlayerCommand(void* manager);
void AIProcess_StartRangeWaypointIdleTimer(void* state);
}

void BGSProcedureRange_UpdateStartIdlingCooldown(void*, const Arguments* args)
{
    Object* form = args->target->baseForm;
    Object* target = form->formType == 0x41 ? form : 0;
    if (target) {
        Object* source = *args->source;
        if (source->state) {
            if (target->subobject.Slot5() > real_40a00000 ||
                source->vtable[0xFE](source) ||
                target->vtable[0xFE](target) ||
                PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) == source) {
                AIProcess_StartRangeWaypointIdleTimer(source->state);
            }
        }
    }
}
}   // namespace ns_BGSProcedureRange_UpdateStartIdlingCooldown

// @f4 0x140017870
namespace ns_BGSProcedureRange_InitExecState {
extern int BSUntypedPointerHandle_21_5_hNull;
void* Actor_GetActorHandle(void*, void*);
void BSTEventSource_MovementMessageUpdateRequestImmediate_RegisterSink(void*, void*);

struct A {
    char pad[0x9c];
    int field9c;
};

struct Arg2 {
    void* field0;
    A* field8;
};

void BGSProcedureRange_InitExecState(void*, Arg2* arg2)
{
    A* a = arg2->field8;
    if (a->field9c != BSUntypedPointerHandle_21_5_hNull)
        return;
    void** p0 = (void**)arg2->field0;
    void* b = *p0;
    void* tmp;
    void* r = Actor_GetActorHandle(b, &tmp);
    a->field9c = *(int*)r;
    BSTEventSource_MovementMessageUpdateRequestImmediate_RegisterSink((char*)b + 0x170, (char*)a + 8);
}
}   // namespace ns_BGSProcedureRange_InitExecState

// @f4 0x140017a80
namespace ns_BGSProcedureRange_InitSDM {
class BGSProcedureRange; // src: RTTI
class IProcedure;        // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureRange, IProcedure>        ProcedureRangeCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
extern "C" uint64_t      autoRegBGSProcedureRange;
extern "C" uint32_t      S31_BGSProcedureRange;
extern "C" void          atexit_BGSProcedureRange_InitSDM_autoRegBGSProcedureRange();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureRangeFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes.Assign( "Range" );

    if ( ( S31_BGSProcedureRange & 1 ) == 0 )
    {
        S31_BGSProcedureRange |= 1;
        void* self = new ( &autoRegBGSProcedureRange )
            AutoRegisterFactory<ProcedureRangeCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureRange ) AutoRegisterCreator<BGSProcedureRange, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureRange_InitSDM_autoRegBGSProcedureRange );
    }
}
}   // namespace ns_BGSProcedureRange_InitSDM

// @f4 0x140017e00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSProcedureRangeExecState_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class MovementMessageUpdateRequestImmediate;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *);
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x140];
  BSTEventSource<MovementMessageUpdateRequestImmediate> immediateUpdates;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class NiNode : public NiRefObject {};
class BSPathingLocation {
public:
  char location[48];
  ~BSPathingLocation();
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
class MovementParameters {
public:
  virtual ~MovementParameters();
  long refCount;
};
class BSActorPathingMessageQueue;
extern void *BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue *, unsigned);
class BSActorPathingMessageQueue {
public:
  long refCount;
  void Release() {
    if (!_InterlockedDecrement(&refCount))
      BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
  }
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  void Release() {
    if (!_InterlockedDecrement(&refCount)) {
      BSPathingSolution_dtor(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
};
template <>
inline BSTSmartPointer<BSActorPathingMessageQueue>::~BSTSmartPointer() {
  if (ptr)
    ptr->Release();
}
template <> inline BSTSmartPointer<BSPathingSolution>::~BSTSmartPointer() {
  if (ptr)
    ptr->Release();
}
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState() {}
};
template <class T, class Base> class BGSTypedItem : public Base {};
class BGSProcedureRangeExecState
    : public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,
      public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
  virtual ~BGSProcedureRangeExecState() throw();
  virtual void RecycleChildren();
  class WaypointRecord;
  NiPointer<NiNode> spWaypointGeometry;
  BSPathingLocation CurrentTargetLocation;
  BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints,
      InvalidWaypoints;
  char CurrentWaypoint[20], WarpUtil[12];
  float fLastWaypointEvalTime;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<MovementParameters> spParameters;
  BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
  BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
  int eState, eDestination;
  BSTSmartPointer<BSPathingSolution> spSolution;
  int iSpliceStartIndex, iSpliceEndIndex;
  float MovementTimer, GoToLeaderCooldown, SideSwitchCooldown;
  NiPoint3 IdleWanderPoint;
  bool bDoSplice, bPreferRightSide, RequiresDirectPathFromLeader, IsVisible;
  NiPointer<TESObjectREFR> spLeaderRef;
};

// src: PC_PDB_2019 0x140017e00
BGSProcedureRangeExecState::~BGSProcedureRangeExecState() throw() {
  NiPointer<Actor> spactor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hActor, spactor);
  Actor *actor = spactor.m_pObject;
  if (actor)
    actor->immediateUpdates.UnregisterSink(this);
  RecycleChildren();
}
}   // namespace ns_BGSProcedureRangeExecState_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140018010
namespace ns_BGSProcedureRangeExecState_CleanUp {
// Does nothing (an empty override or callback).
void BGSProcedureRangeExecState_CleanUp()
{
}
}   // namespace ns_BGSProcedureRangeExecState_CleanUp

// @f4 0x140018020
namespace ns_BGSProcedureRangeExecState_RecycleChildren {
// addr: 0x140018020
// src: public symbol PC_PDB_2019 0x140018020
// BGSProcedureRangeExecState::RecycleChildren()

extern unsigned int uRangingCompanionFailsBeforeWarpAttempt_uValue_str;
extern float fRangingCompanionFailsAtDistanceRatio_uValue_str;

struct LocalNiPoint3
{
    float x;
    float y;
    float z;
};

struct BSNavmeshWaypoint
{
    LocalNiPoint3 Position;
    unsigned short usTriangleIndex;
    unsigned int uiFlags;
};

class LocalBSPathingLocation;
class LocalCompanionWarpUtil;

// BSPathingLocation::ClearTriangleData, CompanionWarpUtil::Initialize
extern void BSPathingLocation_ClearTriangleData(LocalBSPathingLocation* self);
extern void CompanionWarpUtil_Initialize(LocalCompanionWarpUtil* self, unsigned int uiMaxAttempts, float fDistance, unsigned int uiType, bool bEnabled);

class LocalBSPathingLocation
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
};

class LocalCompanionWarpUtil
{
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};

class NiNode;

class BSHandleRefObject
{
public:
    virtual void Unused();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class TESObjectREFR
{
public:
    virtual void Unused0();

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject handleRef;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            m_pObject = p;
            if (old)
            {
                BSHandleRefObject* pRef = &old->handleRef;
                if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                    pRef->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long m_refCount;
};

class MovementParameters
{
public:
    virtual ~MovementParameters();

    long m_refCount;
};

class BSActorPathingMessageList
{
public:
    ~BSActorPathingMessageList();

    int unk00;
};

class BSIntrusiveRefCounted
{
public:
    long m_refCount;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    ~BSActorPathingMessageQueue()
    {
        ClearMessages();
        ClearMessages();
        ClearMessages();
    }
    void ClearMessages();

    BSActorPathingMessageList Pending;
    BSActorPathingMessageList Active;
    BSActorPathingMessageList Free;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            if (p)
                _InterlockedIncrement(&p->m_refCount);
            T* old = m_pObject;
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pObject;
};

class LocalBGSProcedureRangeExecState
{
public:
    void* vtable;
    unsigned long long unk08;
    NiPointer<NiNode> spWaypointGeometry;
    LocalBSPathingLocation CurrentTargetLocation;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    BSNavmeshWaypoint CurrentWaypoint;
    LocalCompanionWarpUtil WarpUtil;
    float fLastWaypointEvalTime;
    unsigned int hActor;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<MovementParameters> spParameters;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
    int eState;
    int eDestination;
    unsigned long long spSolution;
    int iSpliceStartIndex;
    int iSpliceEndIndex;
    int MovementTimer;
    int GoToLeaderCooldown;
    int SideSwitchCooldown;
    LocalNiPoint3 IdleWanderPoint;
    bool bDoSplice;
    bool bPreferRightSide;
    bool RequiresDirectPathFromLeader;
    bool IsVisible;
    int unkF4;
    NiPointer<TESObjectREFR> spLeaderRef;
};

void BGSProcedureRangeExecState_RecycleChildren(LocalBGSProcedureRangeExecState* self)
{
    BSPathingLocation_ClearTriangleData(&self->CurrentTargetLocation);
    self->CurrentWaypoint.usTriangleIndex = 0xffff;
    CompanionWarpUtil_Initialize(&self->WarpUtil, uRangingCompanionFailsBeforeWarpAttempt_uValue_str, fRangingCompanionFailsAtDistanceRatio_uValue_str, 2, true);
    self->fLastWaypointEvalTime = -FLT_MAX;
    self->spLeaderRef = 0;
    self->spRequest = 0;
    self->spParameters = 0;
    self->spMessageQueue = 0;
    self->eState = 0;
}
}   // namespace ns_BGSProcedureRangeExecState_RecycleChildren

// @f4 0x140018130
namespace ns_BGSProcedureRangeExecState_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(ActorHandle handle)
{
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);   // SaveDataEndian
    void SaveFormID(const TESForm* form, uint32_t flags);                                   // SaveFormID
    void ExpandBuffer(uint32_t size);                                                         // ExpandBuffer

    // writes count copies of value
    template <class T>
    void Write(T value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t size = m_size + sizeof(T);
            if (size > m_capacity)
                ExpandBuffer(size);
            *(T*)(m_buffer + m_size) = value;
            m_size = size;
        }
    }

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    T* m_pointer;
};

class BSPathingRequest;

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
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
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation
{
public:
    void Write(BSPathingStreamWrite& stream) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);   // slot 6
};

// src: PC_PDB_2019 (BSTEventSink<MovementMessageUpdateRequestImmediate>)
class MovementMessageUpdateRequestImmediateSink
{
public:
    virtual ~MovementMessageUpdateRequestImmediateSink();
};

// src: PC_PDB_2019 (BGSProcedureRangeExecState)
class BGSProcedureRangeExecState : public IProcedureTreeExecState, public MovementMessageUpdateRequestImmediateSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    void* spWaypointGeometry;                                       // 10
    BSPathingLocation CurrentTargetLocation;                        // 18
    uint8_t pad48[0x9c - 0x48];
    ActorHandle hActor;                                             // 9c
    BSTSmartPointer<BSPathingRequest> spRequest;                    // a0
    void* spParameters;                                             // a8
    void* spMessageQueue;                                           // b0
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;  // b8
    int32_t eState;                                                 // c0
    int32_t eDestination;                                           // c4
    void* spSolution;                                               // c8
    int32_t iSpliceStartIndex;                                      // d0
    int32_t iSpliceEndIndex;                                        // d4
    AITimeStamp MovementTimer;                                      // d8
    AITimeStamp GoToLeaderCooldown;                                 // dc
    AITimeStamp SideSwitchCooldown;                                 // e0
    NiPoint3 IdleWanderPoint;                                       // e4
    bool bDoSplice;                                                 // f0
    bool bPreferRightSide;                                          // f1
    bool RequiresDirectPathFromLeader;                              // f2
    bool IsVisible;                                                 // f3
    void* spLeaderRef;                                              // f8
};

// src: PC_PDB_2019 0x140018130
void BGSProcedureRangeExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    PathingStreamSaveGame requestStream;
    requestStream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    CurrentTargetLocation.Write(requestStream.Stream());
    requestStream.Stream().WriteRequest(spRequest);
    requestStream.Stream().WriteRequest(spRequestFromLeaderToLocation);
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eDestination, sizeof(eDestination), sizeof(eDestination), 0);
    MovementTimer.SaveGame(apSaveGameBuffer);
    GoToLeaderCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(IdleWanderPoint);
    SideSwitchCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bPreferRightSide);
    ActorPointer actor = LookupActor(hActor);
    apSaveGameBuffer->SaveFormID(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    apSaveGameBuffer->Write(RequiresDirectPathFromLeader);
    apSaveGameBuffer->Write(IsVisible);
    requestStream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureRangeExecState_SaveGame

// @f4 0x140018590
namespace ns_BGSProcedureRangeExecState_InitLoadGame {
extern unsigned int uRangingCompanionFailsBeforeWarpAttempt_uValue_str;
extern float fRangingCompanionFailsAtDistanceRatio_uValue_str;
extern NiPoint3 NiPoint3_ZERO;
extern float real_42800000;

class BGSLoadFormBuffer;
class NiNode;
class TESObjectREFR;
class BSPathingCell;
class BSNavmeshInfo;
class BSNavmesh;
class BSActorPathingMessageQueue;
class Actor;
class HandleManager;
class MovementMessageUpdateRequestImmediate;

// src: reasoned from the virtual destructor and intrusive reference count
class BSPathingRefObject {
public:
    virtual ~BSPathingRefObject() throw(); // Q14: The scoped intrusive reference uses a non-throwing release.

    long refCount;

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};

// src: PC_PDB_2019 (smart pointer types)
struct BSTSmartPointerIntrusiveRefCount;

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            ptr->IncRef();
    }

    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw()
    {
        Assign(other.ptr);
        return *this;
    }

    BSTSmartPointer& operator=(T* replacement)
    {
        Assign(replacement);
        return *this;
    }

    T* ptr;

private:
    void Assign(T* replacement) throw()
    {
        // Q14: Test the incoming pointer against the current pointer before replacing it.
        if (replacement == ptr)
            return;

        T* previous = ptr;
        if (replacement)
            replacement->IncRef();
        ptr = replacement;
        if (previous)
            previous->DecRef();
    }
};

// src: PC_PDB_2019 (handle and event types)
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                NiPointer<T>& result);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

// src: PC_PDB_2019 (location and filter types)
struct FindTriangleForLocationFilter {
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(unsigned char traversal, float minHeight, float maxHeight);
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);

private:
    unsigned char traversal;
    float minHeight;
    float maxHeight;
};

class BSPathingLocation {
public:
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);

private:
    NiPoint3 position;
    unsigned int locationFlags;
    BSTSmartPointer<BSPathingCell> cell;
    const BSNavmeshInfo* navMeshInfo;
    const BSNavmesh* navMesh;
    unsigned short triangle;
    float navMeshHeight;
};

// src: reasoned from the movement parameters reset
class MovementParameters : public BSPathingRefObject {
public:
    NiPoint3 targetDirection;
    float targetSpeed;
    float turnSpeed;
    float acceleration;
    float deceleration;
};

// src: PC_PDB_2019 (request type and pathing members)
class BSPathingRequest : public BSPathingRefObject {
public:
    BSPathingLocation start;
    BSPathingLocation destination;
    std::aligned_storage<0x6c, 4>::type searchParameters;
    unsigned char traversal;
    std::aligned_storage<0x20, 1>::type smoothingParameters;
    BSTSmartPointer<MovementParameters> movementParameters;
};

class BSPathingSolution {
public:
    ~BSPathingSolution();

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

private:
    long refCount;
};

// src: PC_PDB_2019 (path manager singleton)
class BSPathManager {
public:
    BSPathManager();
    ~BSPathManager();

    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request,
                   const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool rebuild);
};

extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned int BSPathManager_QInstance_local_static_guard;
extern void atexit_BSPathManager_QInstance_instance();

unsigned char* InitializeFields8And10And19And0(unsigned char* manager);

// src: modding community (handle reference count and mask)
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: reasoned from the actor handle and immediate movement event source
class Actor {
public:
    std::aligned_storage<0x20, 8>::type form;
    BSHandleRefObject handleRef;
    std::aligned_storage<0x140, 8>::type referenceAndActorInterfaces;
    BSTEventSource<MovementMessageUpdateRequestImmediate> movementUpdateRequests;

    void DecRefCount()
    {
        handleRef.DecRefCount();
    }
};

// src: PC_PDB_2019 (range procedure members)
class CompanionWarpUtil {
public:
    void Initialize(unsigned int attempts, float distance, unsigned int mode, bool enabled);

private:
    unsigned int attempts;
    float distance;
    unsigned int modeAndFlags;
};

class BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned int navMeshID;
    unsigned short triangle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class IProcedureTreeExecState {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer*) = 0;
};

class BGSProcedureRangeExecState : public IProcedureTreeExecState,
                                   public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer*);

private:
    struct WaypointRecord;

    enum RANGE_STATE {
        kIdle,
        kMoving,
        kPathPending
    };

    enum DESTINATION_MODE {};

    NiPointer<NiNode> spWaypointGeometry;
    BSPathingLocation CurrentTargetLocation;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;
    BSNavmeshWaypoint CurrentWaypoint;
    CompanionWarpUtil WarpUtil;
    float fLastWaypointEvalTime;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<MovementParameters> spParameters;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
    RANGE_STATE eState;
    DESTINATION_MODE eDestination;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 0x140018590
void BGSProcedureRangeExecState::InitLoadGame(BGSLoadFormBuffer*)
{
    WarpUtil.Initialize(uRangingCompanionFailsBeforeWarpAttempt_uValue_str, fRangingCompanionFailsAtDistanceRatio_uValue_str, 2, true);

    BSPathingRequest* request = spRequest.ptr;
    if (!request) {
        spParameters.ptr->targetSpeed = 0.0f;
        // Q14: The direction components are assigned as scalars.
        MovementParameters* parameters = spParameters.ptr;
        parameters->targetDirection.x = NiPoint3_ZERO.x;
        parameters->targetDirection.y = NiPoint3_ZERO.y;
        parameters->targetDirection.z = NiPoint3_ZERO.z;
        spParameters.ptr->turnSpeed = 0.0f;
        spParameters.ptr->acceleration = 0.0f;
        spParameters.ptr->deceleration = 0.0f;
    } else {
        BSTSmartPointer<MovementParameters> parameters(request->movementParameters);
        spParameters = parameters;
    }

    CurrentTargetLocation.ClearTriangleData();
    if (BSPathingRequest* currentRequest = spRequest.ptr) {
        FindTriangleForLocationTraversableFilter filter(currentRequest->traversal, 0.0f, real_42800000);
        CurrentTargetLocation.ResolveNavMeshInfo(filter);
    }

    if (eState == kPathPending) {
        // Q14: Use the existing path manager singleton and its initialization guard.
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
            BSPathManager_QInstance_local_static_guard |= 1;
            InitializeFields8And10And19And0(reinterpret_cast<unsigned char*>(&BSPathManager_QInstance_instance));
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        if (!BSPathManager_QInstance_instance.BuildPath(spRequestFromLeaderToLocation, spMessageQueue, true))
            eState = kIdle;
    } else if (eState == kMoving) {
        eState = kIdle;
        spRequest = static_cast<BSPathingRequest*>(0);
        spSolution = static_cast<BSPathingSolution*>(0);
    }

    NiPointer<Actor> spactor = {0};
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (Actor* actor = spactor.ptr) {
        actor->movementUpdateRequests.RegisterSink(this);
        actor->DecRefCount();
    }
}
}   // namespace ns_BGSProcedureRangeExecState_InitLoadGame

// @f4 0x140018b60
namespace ns_BGSProcedureRangeExecState_ShouldIdle {
class AIProcess
{
public:
    bool CheckRangeWaypointIdleTimer() const;
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t unk30[0x300 - 0x30];
    AIProcess* currentProcess;   // 0x300
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        if (ptr)
        {
            ptr->handleRef.DecRefCount();
        }
    }
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t& handle, Actor*& outActor);

class BGSProcedureRangeExecState
{
public:
    uint8_t unk00[0x9c];
    uint32_t hActor; // 0x9c

    bool ShouldIdle() const;
};

// src: PC_PDB_2019 0x140018b60
bool BGSProcedureRangeExecState::ShouldIdle() const
{
    Actor* spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(hActor, spactor);
    NiPointerHolder<Actor> actor = { spactor };
    bool result = actor.ptr && actor.ptr->currentProcess && actor.ptr->currentProcess->CheckRangeWaypointIdleTimer();
    actor.Release();
    return result;
}
}   // namespace ns_BGSProcedureRangeExecState_ShouldIdle

// @f4 0x140018c00
namespace ns_BGSProcedureRangeExecState_ProcessEvent {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" float BSPathingSolution_ComputeDistanceBetweenNodes(const void* path, uint32_t a, uint32_t b);
extern "C" void SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange(void* self, float value);
extern "C" float real_34000000;

struct Cls {
    uint8_t unk00[0x94];
    uint8_t unk94[0x24];
    uint32_t unk_b8;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct PathHolder {
    uint8_t unk00[0x18];
    void* path;
};

extern "C" int BGSProcedureRangeExecState_ProcessEvent(Cls* self, PathHolder* holder)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&self->unk94, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (self->unk_b8 == 4U) {
            float len = BSPathingSolution_ComputeDistanceBetweenNodes(holder->path, 0, 0xFFFFFFFFU);
            if (len > real_34000000) {
                SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange(ptr, len);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 0;
}
}   // namespace ns_BGSProcedureRangeExecState_ProcessEvent

// @f4 0x140018ca0
namespace ns_BGSProcedureRangeExecState_SelectBestWaypointForActor {
extern uint64_t appTimer_uiLastTime;     // tick counter
extern const float real_3a83126f;  // tick scale
extern const float fRangingSearchDistanceSC_uValue_str;
extern const float fRangingearchHeightSC_uValue_str;

struct CandidateInfo
{
	CandidateInfo& operator=(const CandidateInfo& a_rhs)
	{
		a = a_rhs.a;
		b = a_rhs.b;
		c = a_rhs.c;
		d = a_rhs.d;
		e = a_rhs.e;
		return *this;
	}

	uint32_t a;  // 00
	uint32_t b;  // 04
	uint32_t c;  // 08
	uint16_t d;  // 0C
	uint16_t pad0E;
	uint32_t e;  // 10
};

struct Candidate
{
	float         score;  // 00
	uint32_t      unk04;  // 04
	CandidateInfo info;   // 08
};

struct CandidateArray
{
	Candidate* begin() const { return size == 0 ? 0 : data; }
	Candidate* end() const { return size == 0 ? 0 : data + size; }

	Candidate* data;      // 00
	uint32_t   capacity;  // 08
	uint32_t   pad0C;     // 0C
	uint32_t   size;      // 10
};

struct TargetData
{
	uint8_t unk00[0xD0];
	uint8_t position[0x10];  // D0
};

class CandidatePicker
{
public:
	void BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor(void* a_context, void* a_position, float a_first, float a_second);
	bool BGSProcedureRangeExecState_SelectBestWaypointForActor(void* a_context, CandidateInfo* a_best);

	uint8_t        unk000[0x48];
	CandidateArray candidates;  // 48
	uint8_t        unk060[0x38];
	float          time;        // 98
	uint8_t        unk09C[0x5C];
	TargetData*    target;      // F8
};

bool CandidatePicker::BGSProcedureRangeExecState_SelectBestWaypointForActor(void* a_context, CandidateInfo* a_best)
{
	bool found = false;
	time = static_cast<float>(appTimer_uiLastTime) * real_3a83126f;
	BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor(a_context, target->position, fRangingSearchDistanceSC_uValue_str, fRangingearchHeightSC_uValue_str);
	if (candidates.size != 0) {
		float best = 0.0f;
		for (Candidate* it = candidates.begin(), *end = candidates.end(); it != end; ++it) {
			if (it->score > best) {
				found = true;
				best = it->score;
				*a_best = it->info;
			}
		}
	}
	return found;
}
}   // namespace ns_BGSProcedureRangeExecState_SelectBestWaypointForActor

// @f4 0x140019680
namespace ns_RangeFollowerInfo_SaveGame {
struct Payload {
    uint32_t header;
    uint32_t value;
    float x;
    float y;
    float z;
};

struct WriteBuffer {
    void* header;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" {
void AITimeStamp_SaveGame(const Payload* self, WriteBuffer* buffer);
void BGSSaveGameBuffer_ExpandBuffer(WriteBuffer* buffer, uint32_t requiredSize);
}

void FUN_ADDRESS(const Payload* self, WriteBuffer* buffer)
{
    AITimeStamp_SaveGame(self, buffer);

    uint32_t end = buffer->size;
    const uint32_t value = self->value;
    end += 4;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->size) = value;
    buffer->size = end;

    end += 4;
    const float x = self->x;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = x;
    buffer->size = end;

    end += 4;
    const float y = self->y;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = y;
    buffer->size = end;

    end += 4;
    const float z = self->z;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = z;
    buffer->size = end;
}
}   // namespace ns_RangeFollowerInfo_SaveGame

// @f4 0x140019760
namespace ns_RangeFollowerInfo_LoadGame {
void AITimeStamp_LoadGame(void*, void*);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void RangeFollowerInfo_LoadGame(int* self, void* arg2)
{
    AITimeStamp_LoadGame(self, arg2);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 1, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 2, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 3, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 4, 4, 4);
}
}   // namespace ns_RangeFollowerInfo_LoadGame

// @f4 0x140019a00
namespace ns_RangeLeaderInfo_LoadGame {
void AITimeStamp_LoadGame(void*, void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSTArray_SetSize_Actor(void*, uint32_t);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void*, void*);

struct S {
    char pad[8];
    int* arr;
};

void RangeLeaderInfo_LoadGame(S* self, void* arg2)
{
    AITimeStamp_LoadGame(self, arg2);
    uint32_t n = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    BSTArray_SetSize_Actor(&self->arr, n);
    for (uint32_t i = 0; i < n; i++)
        BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(arg2, &self->arr[i]);
}
}   // namespace ns_RangeLeaderInfo_LoadGame

// @f4 0x14001a710
namespace ns_BGSRangeFormationsSingleton_SaveGame {
class TESForm;
class Actor;
class RangeFollowerInfo;
class RangeLeaderInfo;
class HandleManager;
class BSTSingletonSDMOpStaticBuffer;
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE> class BSUntypedPointerHandle;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int auiFormID);
    template <class T, class Handle> void SaveFormID(BSPointerHandle<T, Handle> a_handle, unsigned int auiFormID);
    void SaveVariableSizedValue(unsigned int auiValue);
};

// A reference-counted object as NiPointer sees it: the low ten bits of the count record changes since the last one
class BSRefObject
{
public:
    virtual ~BSRefObject();
    virtual void OnRefCountChanged();   // slot 1

    void Release()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            OnRefCountChanged();
    }

    unsigned int m_uiRefCount;   // 0x8
};

class TESForm {};

class Actor : public TESForm
{
public:
    void Release() { refCounted.Release(); }

    unsigned char unused000[0x20];
    BSRefObject refCounted;   // 0x20
};

// A handle to an actor, and the smart pointer the handle manager resolves it into
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

// The part of the engine's smart pointer that the handle manager fills (the release is written out below)
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Without aliasing: the callers of the game keep the resolved pointer in a register across their later calls
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& a_handle, NiPointer<T>& a_ptr);
};

// The engine's hash table (BSTScatterTable). The shared headers do not carry it yet, so this is the part
// SaveGame uses; the constructor, the destructor, Kernel::SetAt and Rehash are the game's own functions.
struct BSTScatterTableDefaultKVStorage {};

// A slot of the table: the key, the value and the chain pointer (null while the slot is empty)
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

// The table's hash policy: a CRC of the key
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, unsigned int GROW = 8>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type Entry;

    template <class F>
    bool SetAt(Entry* a_table, unsigned int auiHash, const key_type& a_key, const value_type& a_value, F& a_functor);

    unsigned int unused000;          // 0x00
    unsigned int m_size;             // 0x04
    unsigned int m_freeCount;        // 0x08
    unsigned int m_growThreshold;    // 0x0C
    Entry* m_chainEnd;               // 0x10
    Entry* unused018;                // 0x18
    Entry* m_table;                  // 0x20
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
public:
    struct ConstIterator
    {
        Entry* m_entry;
        Entry* m_bufferEnd;

        ConstIterator(Entry* a_entry, Entry* a_bufferEnd) : m_entry(a_entry), m_bufferEnd(a_bufferEnd) {}

        ConstIterator& operator++()
        {
            do
            {
                ++m_entry;
            }
            while (m_entry < m_bufferEnd && m_entry->IsEmpty());
            return *this;
        }
        const Entry& operator*() const { return *m_entry; }
        const Entry* operator->() const { return m_entry; }
        bool operator!=(const ConstIterator& a_other) const { return m_entry != a_other.m_entry; }
    };

    // Advance a_entry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(Entry*& a_entry, Entry* a_bufferEnd)
    {
        if (a_entry < a_bufferEnd && a_entry->IsEmpty())
        {
            ++a_entry;
            return true;
        }
        return false;
    }

    // The first occupied slot; past the buffer when every slot is empty
    ConstIterator begin() const
    {
        Entry* pEntry = nullptr;
        Entry* pBufferEnd = nullptr;
        if (m_table)
        {
            pBufferEnd = m_table + m_size;
            pEntry = m_table;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return ConstIterator(pEntry, pBufferEnd);
    }

    ConstIterator end() const
    {
        Entry* pBufferEnd = m_table ? m_table + m_size : nullptr;
        return ConstIterator(pBufferEnd, pBufferEnd);
    }

    unsigned int size() const { return m_size - m_freeCount; }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

private:
    void Rehash();
};

// The 8 bytes a hash table container has in front of its scatter table (this function does not touch them)
struct BSTScatterTablePrefix
{
    void* unused000;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<Entry> > Traits;
};

template <class K, class V, template <class, class> class T = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTablePrefix, public BSTScatterTableBase<typename T<K, V>::Traits>
{
    typedef BSTScatterTableBase<typename T<K, V>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::value_type value_type;
    typedef typename Base::ConstIterator ConstIterator;

    BSTHashMap(unsigned int auiSize) : Base(auiSize) {}

    ConstIterator begin() const { return Base::begin(); }
    ConstIterator end() const { return Base::end(); }
    unsigned int size() const { return Base::size(); }
};

class RangeFollowerInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class RangeLeaderInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// The lock the game holds while it uses the two maps
struct BSReadWriteLock
{
    unsigned int owningThread;
    unsigned int readCount;
    unsigned int writeCount;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int unused000;
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSTHashMap<ActorHandle, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
typedef BSTHashMap<ActorHandle, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSReadWriteLock MapsLock;       // 0x4
    FollowerInfoMap FollowerInfo;   // 0x10
    LeaderInfoMap LeaderInfo;       // 0x40
};

// src: PC_PDB_2019 0x14001a710
void BGSRangeFormationsSingleton::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveVariableSizedValue(FollowerInfo.size());
    for (auto iter = FollowerInfo.begin(); iter != FollowerInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeFollowerInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }

    apSaveGameBuffer->SaveVariableSizedValue(LeaderInfo.size());
    for (auto iter = LeaderInfo.begin(); iter != LeaderInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeLeaderInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_BGSRangeFormationsSingleton_SaveGame

// @f4 0x14001ae50
namespace ns_BGSRangeFormationsSingleton_Revert {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(__int64, __int64, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void BGSRangeFormationsSingleton_Revert(__int64 a0)
{
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    unsigned int v1045;
    unsigned int v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned int v1049;
    {
        __int64 v_lh0;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 56));
    v1008 = (__int64)((__int64)(a0));
    if (v1007 != (__int64)0) {
        v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 28));
        if (v1009 == (unsigned int)0) goto LocalL;
        v1010 = (__int64)(v1007 + (__int64)16);
        v1011 = (unsigned int)((unsigned int)0);
        do {
            v1009 = (unsigned int)(v1009 - (unsigned int)1);
            if ((__int64)*(__int64*)((char*)(v1010)) != v1011) {
                v1012 = (__int64)(*(__int64*)((char*)(v1010) - 8));
                if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                    v1013 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                    v1014 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                    MemoryManager_UpdateInitState((__int64)(v1014), (__int64)(v1013));
                }
                v1028 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                v1029 = (unsigned int)((unsigned int)0);
                v1030 = (__int64)(v1012);
                MemoryManager_Deallocate((__int64)(v1028), (__int64)(v1030), (int)((int)(v1029)));
                *(__int64*)((char*)(v1010)) = (__int64)(v1011);
            }
            v1010 = (__int64)(v1010 + (__int64)24);
        } while (v1009 != (unsigned int)0);
        goto LocalL;
    }
    v1045 = (unsigned int)((unsigned int)0);
    *(int*)((char*)((__int64)(a0)) + 28) = (int)(v1045);
    LocalL:;
    v1046 = (unsigned int)(*(int*)((char*)(v1008) + 28));
    v1047 = (__int64)(v1008 + (__int64)72);
    v1048 = (__int64)((__int64)&v_lh0);
    v1049 = (unsigned int)((unsigned int)0);
    *(int*)((char*)(v1008) + 32) = (int)(v1046);
    *(int*)((char*)(v1008) + 36) = (int)(v1046);
    }
    BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2((__int64)(v1047), (__int64)(v1048), (int)((int)(v1049)));
    return;
}
}   // namespace ns_BGSRangeFormationsSingleton_Revert

// @f4 0x14001b0c0
namespace ns_BGSProcedureRange_lambda_86af4137_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);

int BGSProcedureRange_lambda_86af4137_operator_call(void** self)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self);
    return 1;
}
}   // namespace ns_BGSProcedureRange_lambda_86af4137_operator_call

// @f4 0x14001b0f0
namespace ns_BGSProcedureRange_lambda_78ddb681_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int BGSProcedureRange_lambda_78ddb681_operator_call(void** self)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*self);
    return 1;
}
}   // namespace ns_BGSProcedureRange_lambda_78ddb681_operator_call

// @f4 0x14001b790
namespace ns_SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange {
extern float fMinDistToRunC_uValue_str;
extern float fMinDistToJogC_uValue_str;
extern float fMinDistToWalkFastC_uValue_str;

extern "C" void AIProcess_SetActorsAnimation(void* sink, void* owner, uint32_t flags, uint32_t extra);

struct Owner300 {
    char pad[0x300];
    void* sink;
};

void SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange(Owner300* self, float value)
{
    uint32_t flags = 0x41;
    if (value > fMinDistToRunC_uValue_str)
        flags = 0x81;
    else if (value > fMinDistToJogC_uValue_str)
        flags = 0x1001;
    else if (value > fMinDistToWalkFastC_uValue_str)
        flags = 0x2001;

    void* sink = self->sink;
    if (sink)
        AIProcess_SetActorsAnimation(sink, self, flags, 0);
}
}   // namespace ns_SetDesiredMoveModeAndPathingSpeed_BGSProcedureRange

// @f4 0x14001b8e0
namespace ns_IsPlayerInDialogue {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
bool PlayerCamera_QCameraEquals(void*, int);

struct Obj {
    char pad[0x4c];
    char field4c;
};

bool IsPlayerInDialogue()
{
    Obj* p = (Obj*)BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
    if (p->field4c != 0 || PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0xc))
        return true;
    return false;
}
}   // namespace ns_IsPlayerInDialogue

// @f4 0x14001b920
namespace ns_FixPathingLocationZ {
extern "C" bool BSPathingLocation_IsWaterLocation(void*, bool);
extern "C" bool BSPathingLocation_GetNavMeshZRange(void*, float*);

struct Vec3 {
    float x, y, z;
    void FixPathingLocationZ(float target, bool flag);
};

void Vec3::FixPathingLocationZ(float target, bool flag)
{
    Vec3 v = *this;
    if (BSPathingLocation_IsWaterLocation(this, true) || flag)
        v.z = target;
    else {
        float out;
        if (BSPathingLocation_GetNavMeshZRange(this, &out))
            v.z = out;
    }
    *this = v;
}
}   // namespace ns_FixPathingLocationZ

// @f4 0x14001b9c0
namespace ns_BGSProcedureRange_lambda_544a6126_operator_call {
struct R { char pad[4]; uint32_t d; };
extern "C" R* BGSRangeFormationsSingleton_QFollowerInfo(void*, int*);
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

int BGSProcedureRange_lambda_544a6126_operator_call(void* self, int* a, int* b)
{
    int v;
    v = *a;
    R* r1 = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, &v);
    v = *b;
    R* r2 = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, &v);
    uint32_t d1 = r1 ? r1->d : 0xffffffffu;
    uint32_t d2 = r2 ? r2->d : 0xffffffffu;
    int r = 0;
    if (d1 > d2) {
        r = 1;
    } else {
        if (d2 > d1) r = -1;
    }
    return r;
}
}   // namespace ns_BGSProcedureRange_lambda_544a6126_operator_call

// @f4 0x14001ba50
namespace ns_BGSProcedureRange_lambda_544a6126_helper_func_cdecl {
extern "C" int BGSProcedureRange_lambda_544a6126_operator_call(void*, void*, void*);

int BGSProcedureRange_lambda_544a6126_helper_func_cdecl(int* self, int* a)
{
    int v1 = *a;
    int v2 = *self;
    return BGSProcedureRange_lambda_544a6126_operator_call(0, &v2, &v1);
}
}   // namespace ns_BGSProcedureRange_lambda_544a6126_helper_func_cdecl

// @f4 0x14001bc00
namespace ns_BGSProcedureRange_lambda_295e0008_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureRange_lambda_295e0008_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureRange_lambda_295e0008_operator_call

// @f4 0x14001bc80
namespace ns_BGSProcedureRange_lambda_07d5c107_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureRange_lambda_07d5c107_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureRange_lambda_07d5c107_operator_call

// @f4 0x14001bd30
namespace ns_BGSProcedureRange_lambda_4ff0e854_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureRange_lambda_4ff0e854_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureRange_lambda_4ff0e854_operator_call

// @f4 0x14001bd80
namespace ns_BGSProcedureRange_lambda_4ff0e854_helper_func_cdecl {
struct AnimationSingleton;

// Singleton instance pointer for the animation entry database.
extern AnimationSingleton* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Forces the given entry to load. // src: PDB 1.10.155
extern void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* aDatabase, void* aEntry);

// State word of a resource entry. // src: PDB 1.10.155
struct EntryCtrl
{
    volatile unsigned int Value;
};

// BSResource::EntryBase layout up to the state word. // src: PDB 1.10.155
struct ResourceEntry
{
    char Reserved[0xC];
    EntryCtrl Ctrl;
};

// Handle holding a pointer to its resource entry. // src: PDB 1.10.155
struct EntryHandle
{
    ResourceEntry* pEntry;
};

// Entry database embedded in the animation singleton. // src: PDB 1.10.155
struct EntryDBBase
{
    char Opaque[1];
};

// Animation database singleton layout. // src: PDB 1.10.155
struct AnimationSingleton
{
    char Reserved[0x100];
    EntryDBBase Database;
};

// Lambda helper for BGSProcedureRange: force-loads entries still in a
// pending state, then reports success. // src: PDB 1.10.155
bool BGSProcedureRange_lambda_4ff0e854_helper_func_cdecl(const EntryHandle* aHandle)
{
    AnimationSingleton* instance = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    ResourceEntry* entry = aHandle->pEntry;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        void* db = &instance->Database;
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(db, entry);
        (void)entry->Ctrl.Value;
    }
    return true;
}
}   // namespace ns_BGSProcedureRange_lambda_4ff0e854_helper_func_cdecl

// @f4 0x14001be00
namespace ns_BGSProcedureRange_lambda_7036b973_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSProcedureRange_lambda_7036b973_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureRange_lambda_7036b973_operator_call

// @f4 0x14001be20
namespace ns_BGSProcedureRange_lambda_7036b973_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureRange_lambda_7036b973_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureRange_lambda_7036b973_helper_func_cdecl

// @f4 0x14001beb0
namespace ns_BGSProcedureRange_lambda_4f851cc7_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSProcedureRange_lambda_4f851cc7_operator_call

// @f4 0x14001bef0
namespace ns_BGSProcedureRange_lambda_ab1a202e_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int BGSProcedureRange_lambda_ab1a202e_operator_call(void** self)
{
    void* p = *self;
    void* q = *(void**)p;
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(q);
    return 1;
}
}   // namespace ns_BGSProcedureRange_lambda_ab1a202e_operator_call

// @f4 0x14001bf30
namespace ns_BGSProcedureRange_lambda_fecbe090_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSProcedureRange_lambda_fecbe090_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_BGSProcedureRange_lambda_fecbe090_operator_call

// @f4 0x14001bfc0
namespace ns_AddUnique_BGSProcedureRangeExecState {
extern int Find_BGSProcedureRangeExecState(void*, void*, int, void*);
extern void BSTArray_Add_BGSProcedureRangeExecState(void*, void*);

void AddUnique_BGSProcedureRangeExecState(void* p1, void* p2)
{
    uint64_t tmp;
    int r = Find_BGSProcedureRangeExecState(p1, p2, 0, &tmp);
    if (r == -1) {
        BSTArray_Add_BGSProcedureRangeExecState(p1, p2);
    }
}
}   // namespace ns_AddUnique_BGSProcedureRangeExecState

// @f4 0x14001c000
namespace ns_ArrayPartitionRecursive_lambda_544a6126 {

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct RangeFollowerInfo
{
    float fExpiration;
    unsigned int iGroup;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
RangeFollowerInfo* BGSRangeFormationsSingleton_QFollowerInfo(void*, const ActorHandle&);

struct FollowerGroupLess
{
    bool operator()(ActorHandle a, ActorHandle b) const
    {
        ActorHandle tmp = a;
        RangeFollowerInfo* infoA = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, tmp);
        tmp = b;
        RangeFollowerInfo* infoB = BGSRangeFormationsSingleton_QFollowerInfo(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, tmp);
        unsigned int ga = infoA ? infoA->iGroup : -1;
        unsigned int gb = infoB ? infoB->iGroup : -1;
        return ga > gb;
    }
};

template <class T>
inline void Swap(T& a, T& b)
{
    unsigned int ta = a.iBits, tb = b.iBits;
    b.iBits = ta;
    a.iBits = tb;
}

unsigned int ArrayPartitionRecursive_lambda_544a6126(BSTArray<ActorHandle, BSTArrayHeapAllocator>& arArray, const FollowerGroupLess& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int i = aiLowIndex;
    unsigned int j = aiHighIndex;
    const ActorHandle& pivot = ((ActorHandle*)arArray.data)[aiLowIndex];
    while (i < j)
    {
        while (i < j && arFunctor(((ActorHandle*)arArray.data)[j], pivot))
        {
            --j;
        }
        while (i < j)
        {
            if (arFunctor(((ActorHandle*)arArray.data)[i], pivot))
            {
                Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[i]);
                break;
            }
            ++i;
        }
    }
    Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[aiLowIndex]);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_544a6126

// @f4 0x14001c170
namespace ns_ArrayQuickSortRecursive_lambda_544a6126 {
// Sorts the items from first to last of an array with a comparison: partitions the range around a pivot and
// sorts both sides.


class Comparison;

// A BSTArray; a private stand-in until include/ has the BSTArray template.
class SortedArray
{
public:
    uint32_t ArrayPartitionRecursive_lambda_544a6126(Comparison& compare, uint32_t first, uint32_t last);  // partitions, returns the pivot
    void ArrayQuickSortRecursive_lambda_544a6126(Comparison& compare, uint32_t first, uint32_t last);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void SortedArray::ArrayQuickSortRecursive_lambda_544a6126(Comparison& compare, uint32_t first, uint32_t last)
{
    if (first < last)
    {
        uint32_t pivot = ArrayPartitionRecursive_lambda_544a6126(compare, first, last);
        if (pivot != 0)
            ArrayQuickSortRecursive_lambda_544a6126(compare, first, pivot - 1);
        if (pivot < items.size - 1)
            ArrayQuickSortRecursive_lambda_544a6126(compare, pivot + 1, last);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_544a6126

// @f4 0x14001c250
namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BGSProcedureRange {
extern "C" void BSCRC32_GenerateCRC_2(int*, int, int);

int BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BGSProcedureRange(int* self, int a)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *self, a);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BGSProcedureRange

// @f4 0x14001c270
namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSIntToType {
extern "C" void BSCRC32_GenerateCRC_2(int*, int, int);

int BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSIntToType(int* self, int a, int unused)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *self, a);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSIntToType

// @f4 0x14001c290
namespace ns_BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// Lets the ray cross every edge.  src: modding community (Buffout 4 PDB)
struct NullEdgeTraversalFunctor {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE) { return true; }
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            if (!matchEdge(current, next)) {
                success = false;
                break;
            }
            success = canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, NullEdgeTraversalFunctor>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, NullEdgeTraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor

// @f4 0x14001c700
namespace ns_BSTBTreePolicy_ClearEachImpl_Setting {
extern "C" void BSTBTreePolicy_ClearNode_Setting(void*, void*, void*, bool);
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);

struct Node { char pad[0x40]; Node* next; };
struct S { uint32_t f0; char pad4[0xc]; Node* list; };

void BSTBTreePolicy_ClearEachImpl_Setting(S* self, void* a, bool flag)
{
    BSTBTreePolicy_ClearNode_Setting(self, (char*)self + 8, a, flag);
    if (flag && self->list) {
        Node* p = self->list;
        do {
            Node* old = p;
            p = p->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, old);
        } while (p);
    }
    self->f0 = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_Setting

// @f4 0x14001c7c0
namespace ns_BSTBTreePolicy_ClearNode_Setting {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);

struct P {
    char pad[0x40];
    char arr[0x28];
    uint32_t count;
};
struct M {
    char pad[4];
    uint32_t f4;
    char pad2[8];
    P* list;
};

void BSTBTreePolicy_ClearNode_Setting(M* self, P** slot, void* arg3, bool flag)
{
    P* p = *slot;
    if (p) {
        uint32_t n = p->count;
        if (n) {
            P** a = (P**)((char*)p + 0x40);
            char* q = (char*)p;
            do {
                BSTBTreePolicy_ClearNode_Setting(self, a, arg3, flag);
                BSFixedString_dtor(q);
                q += 0x10;
                a++;
            } while (--n);
            BSTBTreePolicy_ClearNode_Setting(self, a, arg3, flag);
        }
        if (flag) {
            BSTObjectArenaHeapAlloc_Deallocate(self, p);
            self->f4 -= 4;
        } else {
            *(P**)((char*)p + 0x40) = self->list;
            p->count = 0;
            self->list = p;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_Setting

// @f4 0x14001c8a0
namespace ns_BSTArray_ConditionalRemove_lambda_53988c36 {
extern "C" int BGSProcedureRange_lambda_53988c36_operator_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter {
    uint32_t* ptr;
    UInt32EndIter(const UInt32Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: PC_PDB_2019 0x14001c8a0
void UInt32Array::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter(this).ptr && result == 1) {
        removeItem = false;
        result = BGSProcedureRange_lambda_53988c36_operator_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_53988c36

// @f4 0x14001ca10
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo

// @f4 0x14001cb30
namespace ns_BSTArray_ConstructItems_BGSProcedureRangeExecState {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned flags;
};

class BGSProcedureRangeExecState {
public:
    struct WaypointRecord {
        float score, evaluationTime;
        BSNavmeshWaypoint waypoint;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x14001cb30
void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructItems<const BGSProcedureRangeExecState::WaypointRecord&>(
    unsigned aiStartIndex, unsigned aiCount, const BGSProcedureRangeExecState::WaypointRecord& aP0)
{
    BGSProcedureRangeExecState::WaypointRecord* next = static_cast<BGSProcedureRangeExecState::WaypointRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSProcedureRangeExecState::WaypointRecord(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BGSProcedureRangeExecState

// @f4 0x14001ccf0
namespace ns_BSTArray_ConstructItems_BGSProcedureRange {
// A 0x48-byte element with an out-of-line copy constructor.
struct LargeElement {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

void BSPathingNode_ctor_2(LargeElement* element, const LargeElement* source);

struct ElementArray {
    LargeElement* data;
};

// Copy-constructs count elements from source starting at index.
void BSTArray_ConstructItems_BGSProcedureRange(ElementArray* array, uint32_t index, uint32_t count, const LargeElement* source) {
    LargeElement* element = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        LargeElement* slot = &element[i];
        if (slot) {
            BSPathingNode_ctor_2(slot, source);
        }
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSProcedureRange

// @f4 0x14001cef0
namespace ns_Find_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, uint32_t start, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor

// @f4 0x14001cf40
namespace ns_Find_BSTEventSink_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_MovementMessageUpdateRequestImmediate(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MovementMessageUpdateRequestImmediate

// @f4 0x14001cf90
namespace ns_Find_BGSProcedureRangeExecState {
extern const float real_3c23d70a;  // squared position tolerance

struct LocationPoint {
    float x, y, z;
    float DistanceSquared(const LocationPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
};

struct SearchLocation {
    LocationPoint point;
    unsigned short kind;
    unsigned int context;
};

struct ScoredLocation {
    float score, weight;
    SearchLocation position;
};

struct LocationEqual {
    bool operator()(const SearchLocation& lhs, const SearchLocation& rhs) const {
        if (lhs.kind == rhs.kind) {
            if (!(lhs.point.DistanceSquared(rhs.point) >= real_3c23d70a))
                return true;
        }
        return false;
    }
};

struct LocationArray : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_BGSProcedureRangeExecState(const LocationArray* locations, const ScoredLocation& target,
                  unsigned start, const LocationEqual& equal) {
    int result = -1;
    for (unsigned i = start; i < locations->size && result == -1; ++i) {
        const ScoredLocation& entry = static_cast<const ScoredLocation*>(locations->data)[i];
        if (equal(entry.position, target.position))
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BGSProcedureRangeExecState

// @f4 0x14001d1d0
namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray {
// BSTArray<uint32_t> (public modding-community layout): heap allocator, then the element count.
struct IdArray
{
    struct Allocator
    {
        uint32_t* data;
        uint32_t capacity;
    };

    Allocator allocator;
    uint32_t size;
};

// Index of the first element equal to value at or after start, or -1.
int Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray(const IdArray* array, const uint32_t* value, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i)
    {
        if (array->allocator.data[i] == *value)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray

// @f4 0x14001d260
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001d2d0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2

// @f4 0x14001d340
namespace ns_BGSProcedureBase_GetParam_BGSPackageDataInt_int {
struct Result {
    char pad[0x10];
    uint32_t val;
};
extern Result* BGSProcedureBase_ParameterArray_GetParam_2(void*, uint32_t, void*, uint32_t);

struct Self { char pad[8]; char a; };
struct Obj { char pad[0x10]; char b; };

uint32_t BGSProcedureBase_GetParam_BGSPackageDataInt_int(Self* self, void** pp, uint32_t arg3, uint32_t def)
{
    Obj* obj = (Obj*)*pp;
    void* x = *(void**)((char*)obj + 0x10);
    Result* r = BGSProcedureBase_ParameterArray_GetParam_2((char*)self + 8, arg3, x, def);
    if (r)
        return r->val;
    return def;
}
}   // namespace ns_BGSProcedureBase_GetParam_BGSPackageDataInt_int

// @f4 0x14001d870
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Setting {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_InsertEntryAtRoot_Setting(S* self, void* a, void* b, void* c, bool d)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(self, &self->cur, a, b, c, d);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Setting

// @f4 0x14001d910
namespace ns_IsInArray_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MovementMessageUpdateRequestImmediate_ArrayEqualFunctor

// @f4 0x14001d970
namespace ns_IsInArray_BSTEventSink_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_MovementMessageUpdateRequestImmediate(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MovementMessageUpdateRequestImmediate

// @f4 0x14001d9d0
namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BGSProcedureRange {
struct SearchArray
{
    uint32_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BGSProcedureRange

// @f4 0x14001da30
namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange {
struct Arr {
    int* data;
    char pad[8];
    uint32_t size;
};

bool IsInArray_BGSProcedureRange(Arr* self, int* value)
{
    int n = (int)self->size;
    int found = -1;
    uint32_t i = 0;
    uint64_t idx = 0;
    if (n == 0)
        goto done;
    do {
        if (found != -1)
            break;
        if (self->data[idx] == *value)
            found = (int)i;
        ++i;
        ++idx;
    } while (i < (uint32_t)n);
done:
    return found != -1;
}
}   // namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange

// @f4 0x14001da90
namespace ns_BSTBTreePolicy_IterateNode_lambda_8070c6ed {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class SettingRef;

class SettingTester
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool Test(SettingRef* apSetting);
};

struct SettingEntry
{
    uint64_t key;
    SettingRef* value;
};

struct SettingLambda
{
    bool* pResult;
    SettingTester* pTester;
};

struct SettingNode
{
    SettingEntry entries[4];
    SettingNode* children[5];
    uint32_t count;
};

// src: PC_PDB_2019 0x14001da90
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_8070c6ed(const SettingNode* apNode, const SettingLambda& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        SettingNode* const* child = apNode->children;
        const SettingEntry* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_lambda_8070c6ed(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            if (entry->value)
                *arFunctor.pResult &= arFunctor.pTester->Test(entry->value);
            ++entry;
            ++child;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_lambda_8070c6ed(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_8070c6ed

// @f4 0x14001db40
namespace ns_BSTBTreePolicy_IterateNode_lambda_b4f61d57 {
// Decides whether a key passes.
class KeyChecker {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual bool Check(void* key);
};

// Visits keys and keeps whether all of them passed the checker.
struct AllKeysPass {
    uint32_t operator()(void* key) const
    {
        *result &= checker->Check(key);
        return 1;
    }

    bool* result;
    KeyChecker* checker;
};

// A key with its value.
struct TreeEntry {
    void* key;
    void* value;
};

// A node of a search tree: up to three entries with a child before, between and after them.
struct TreeNode {
    uint32_t BSTBTreePolicy_IterateNode_lambda_b4f61d57(AllKeysPass& visitor);

    uint64_t unk00;
    TreeEntry entries[3];
    uint64_t unk38;
    TreeNode* children[4];
    uint64_t unk60;
    uint32_t count;
};

// Visits every key of the subtree in order.  Returns 1 when the walk ran to the end, else the value that stopped it.
uint32_t TreeNode::BSTBTreePolicy_IterateNode_lambda_b4f61d57(AllKeysPass& visitor)
{
    uint32_t remaining = count;
    if (remaining != 0) {
        TreeNode** child = children;
        TreeEntry* entry = entries;
        do {
            if (*child) {
                uint32_t result = (*child)->BSTBTreePolicy_IterateNode_lambda_b4f61d57(visitor);
                if (result != 1) {
                    return result;
                }
            }
            if (entry->key) {
                visitor(entry->key);
            }
            ++entry;
            ++child;
        } while (--remaining != 0);
        return *child ? (*child)->BSTBTreePolicy_IterateNode_lambda_b4f61d57(visitor) : 1;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_b4f61d57

// @f4 0x14001dbf0
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, int);

struct Elem {
    char pad[8];
    void* obj;
    void* ptr;
};
struct Self {
    uint32_t a;
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    char pad[0x10];
    Elem* list;
};

static void log_release(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
}

void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Self* self, void* unused, bool releaseList)
{
    Elem* e = self->list;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->ptr) {
                    log_release(e->obj);
                    e->ptr = nullptr;
                }
                ++e;
            } while (n);
        }
        if (releaseList) {
            log_release(self->list);
            self->count = 0;
            self->list = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t v = self->count;
    self->f8 = v;
    self->fc = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001de00
namespace ns_BGSLoadGameBuffer_LoadFormID_Actor {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char Actor_RTTI_Type_Descriptor;
extern char TESForm_RTTI_Type_Descriptor;

bool BGSLoadGameBuffer_LoadFormID_Actor(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* casted = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &Actor_RTTI_Type_Descriptor, 0);
    *out = casted;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Actor

// @f4 0x14001de60
namespace ns_BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5 {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t*, void*);
extern char Actor_RTTI_Type_Descriptor;
extern char TESForm_RTTI_Type_Descriptor;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct A {
    char pad[0x28];
    uint32_t flags;
};

bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* self, uint32_t* out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    A* actor = (A*)__RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &Actor_RTTI_Type_Descriptor, 0);
    uint32_t result;
    if (actor && (actor->flags & 0x3ff) == 0) {
        result = BSUntypedPointerHandle_21_5_hNull;
    } else {
        uint32_t tmp;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, actor);
        result = tmp;
    }
    *out = result;
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5

// @f4 0x14001df00
namespace ns_QuickSort_lambda_544a6126 {
struct SortEntry;
struct SortOrder;

struct EntryArray
{
    SortEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;

    void QuickSort_lambda_544a6126(const SortOrder& order);
};

uint32_t ArrayPartitionRecursive_lambda_544a6126(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_544a6126(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);

void EntryArray::QuickSort_lambda_544a6126(const SortOrder& order)
{
    if (size <= 1)
        return;

    const uint32_t last = size - 1;
    if (last == 0)
        return;

    const uint32_t pivot = ArrayPartitionRecursive_lambda_544a6126(this, order, 0, last);
    if (pivot != 0)
        ArrayQuickSortRecursive_lambda_544a6126(this, order, 0, pivot - 1);
    if (pivot < size - 1)
        ArrayQuickSortRecursive_lambda_544a6126(this, order, pivot + 1, last);
}
}   // namespace ns_QuickSort_lambda_544a6126

// @f4 0x14001dfa0
namespace ns_BSPathingStreamRead_Read_BSPathingLocation {
void BSPathingLocation_Read(void* object, void* source);

bool BSPathingStreamRead_Read_BSPathingLocation(void* first, void* second)
{
    BSPathingLocation_Read(second, first);
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSPathingLocation

// @f4 0x14001dfc0
namespace ns_BSTBTreePolicy_RemoveEntry_BSFixedString_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc {
extern "C" bool BSTBTreePolicy_RemoveEntry_Setting(void* self, void* node, uint32_t* changed,
                             void* key, void* context);

// src: target disassembly
bool RemoveEntry(void* self, void** link, void* key, void* context)
{
    void* node = *link;
    uint32_t changed = 0;
    bool removed = BSTBTreePolicy_RemoveEntry_Setting(self, node, &changed, key, context);

    if (changed != 0) {
        uint8_t* nodeBytes = static_cast<uint8_t*>(node);
        uint32_t& count = *reinterpret_cast<uint32_t*>(nodeBytes + 0x68);
        if (count == 0) {
            void*& next = *reinterpret_cast<void**>(nodeBytes + 0x40);
            if (next) {
                *link = next;
                void*& freeHead =
                    *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x10);
                next = freeHead;
                count = 0;
                freeHead = node;
            }
        }
    }

    *static_cast<uint32_t*>(self) -= removed;
    return removed;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntry_BSFixedString_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc

// @f4 0x14001e040
namespace ns_BSTBTreePolicy_RemoveEntry_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc_uint {
struct NameTree;

struct InternedName
{
    const void* entry;
};

struct NameRecord
{
    InternedName name;
    void* value;
};

struct NameNode
{
    NameRecord records[4];
    NameNode* children[5];
    uint32_t count;
};

const char* BSFixedString_QString(const InternedName* name);
void BSFixedString_dtor(InternedName* name);
void BSTBTreePolicy_ShiftLeft_Setting(NameNode* node, uint32_t index, uint32_t newCount);
void BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);
void BSTBTreePolicy_HandleUnderflow_Setting(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);

bool BSTBTreePolicy_RemoveEntry_Setting(NameTree* tree, NameNode* node, uint32_t* needsRebalance,
                  const InternedName* name, void* removalContext)
{
    uint32_t count = node->count;
    uint32_t lower = 0;
    uint32_t upper = count;
    // Find the first record whose interned text address is at or above the target.
    while (lower < upper)
    {
        uint32_t midpoint = (upper + lower) / 2;
        const char* target = BSFixedString_QString(name);
        if (target <= BSFixedString_QString(&node->records[midpoint].name))
            upper = midpoint;
        else
            lower = midpoint + 1;
    }

    NameNode* child = node->children[upper];
    if (upper < count && node->records[upper].name.entry == name->entry)
    {
        BSFixedString_dtor(&node->records[upper].name);
        if (!child)
        {
            --count;
            BSTBTreePolicy_ShiftLeft_Setting(node, upper, count);
            node->count = count;
            *needsRebalance = count < 2;
        }
        else
        {
            BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(tree, node, child, needsRebalance, upper);
            if (*needsRebalance)
                BSTBTreePolicy_HandleUnderflow_Setting(tree, node, child, needsRebalance, upper);
        }
        return true;
    }

    if (child)
    {
        bool removed = BSTBTreePolicy_RemoveEntry_Setting(tree, child, needsRebalance, name, removalContext);
        if (*needsRebalance)
            BSTBTreePolicy_HandleUnderflow_Setting(tree, node, child, needsRebalance, upper);
        return removed;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntry_Setting_SettingCollectionMap_BSTObjectArenaHeapAlloc_uint

// @f4 0x14001e1d0
namespace ns_BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct LocalBSHandleRefObject {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct LocalHazard {
    char pad00[0x20];
    LocalBSHandleRefObject handleRefObject; // 0x20
};

struct LocalBGSSaveGameBuffer;

__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, LocalHazard** smartPointer) throw();
void BGSSaveGameBuffer_SaveFormID_TESForm(LocalBGSSaveGameBuffer* buffer, const LocalHazard* form, uint32_t flags) throw();

void BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(LocalBGSSaveGameBuffer* buffer, uint32_t* handle, uint32_t flags)
{
    LocalHazard* hazard = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, &hazard);
    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, hazard, flags);
    if (hazard)
    {
        LocalBSHandleRefObject* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5

// @f4 0x14001e240
namespace ns_BGSSaveGameBuffer_SaveSimpleData_int {
// A growable byte buffer: makes room for one more 32-bit word and stores it.
// src: reasoned name (byte buffer writer)

struct ByteBuffer {
    void* vtable;        // 0x00
    char* data;          // 0x08
    uint32_t size;       // 0x10
    uint32_t position;   // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t newSize);

void BGSSaveGameBuffer_SaveSimpleData_int(ByteBuffer* buffer, uint32_t value)
{
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_int

// @f4 0x14001e290
namespace ns_BSTBTreePolicy_Search_Setting {
// A key that compares by the value BSFixedString_QString reads from it.
struct MapKey
{
	unsigned long long m_handle;

	unsigned long long BSFixedString_QString() const;
};

struct MapEntry
{
	MapKey m_key;
	void* m_value;
};

// B-tree node: up to four sorted entries, five children, the entry count.
struct MapNode
{
	MapEntry m_entries[4];
	MapNode* m_children[5];
	unsigned int m_count;

	bool BSTBTreePolicy_Search_Setting(const MapKey& a_key, void**& a_result);
};

bool MapNode::BSTBTreePolicy_Search_Setting(const MapKey& a_key, void**& a_result)
{
	MapNode* node = this;
	do
	{
		unsigned int count = node->m_count;
		unsigned int low = 0;
		unsigned int high = count;
		while (low < high)
		{
			unsigned int mid = (high + low) >> 1;
			unsigned long long key = a_key.BSFixedString_QString();
			if (key <= node->m_entries[mid].m_key.BSFixedString_QString())
				high = mid;
			else
				low = mid + 1;
		}
		if (high < count && node->m_entries[high].m_key.m_handle == a_key.m_handle)
		{
			*a_result = node->m_entries[high].m_value;
			return true;
		}
		node = node->m_children[high];
	} while (node);
	return false;
}
}   // namespace ns_BSTBTreePolicy_Search_Setting

// @f4 0x14001e370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001e4e0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2 {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2

// @f4 0x14001e650
namespace ns_BSTBTreePolicy_SetAtImpl_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor {
extern "C" void BSTBTreePolicy_InsertEntryAtRoot_Setting(void*, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(void* a, void* b, void* c, void* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_Setting(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor

// @f4 0x14001e670
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RangeFollowerInfo(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RangeFollowerInfo(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange

// @f4 0x14001e700
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RangeLeaderInfo(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_RangeLeaderInfo(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2

// @f4 0x14001e7b0
namespace ns_BSPathingStreamWrite_Write_BSPathingLocation {
extern "C" void BSPathingLocation_Write(void*, void*);

bool BSPathingStreamWrite_Write_BSPathingLocation(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSPathingLocation

// @f4 0x14001e880
namespace ns_AutoRegisterCreator_ctor_BGSProcedureRange {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureRange;
// vtable of AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSProcedureRange;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureRange;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSProcedureRange;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureRange

// @f4 0x14001e8d0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureRange {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureRange;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureRange;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureRange

// @f4 0x14001e990
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_BGSProcedureRange {
extern "C" void BSReadWriteLock_LockForRead(void*);

struct S990 {
    void* ptr;
};

S990* BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor(S990* self, void* p)
{
    self->ptr = p;
    BSReadWriteLock_LockForRead(p);
    return self;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_BGSProcedureRange

// @f4 0x14001e9b0
namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSProcedureRange {
extern "C" void BSSpinLock_Lock(void*, int);

struct S9b0 {
    void* ptr;
};

S9b0* BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSProcedureRange(S9b0* self, void* p)
{
    self->ptr = p;
    BSSpinLock_Lock(p, 0);
    return self;
}
}   // namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_ctor_BGSProcedureRange

// @f4 0x14001ea30
namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);

struct Sea30 {
    void* ptr;
};

Sea30* BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange(Sea30* self, void* p)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(p, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange

// @f4 0x14001ea60
namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange_2 {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);

struct Sea60 {
    void* ptr;
};

Sea60* BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange_2(Sea60* self, void* p)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(p, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_Actor_BGSProcedureRange_2

// @f4 0x14001eac0
namespace ns_BSTArray_ctor_BGSProcedureRangeExecState_WaypointRecord_uint {
class BSTArrayHeapAllocator;

class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
        virtual ~IAllocatorFunctor() throw() {}
    };
};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

struct OuterEac0 {
    char pad[0x10];
    char array[0x30];
};

OuterEac0* BSTArray_ctor_BGSProcedureRangeExecState_WaypointRecord_uint(OuterEac0* self, uint32_t arg)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(self->array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(self->array, &functor, arg, 0x1c);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureRangeExecState_WaypointRecord_uint

// @f4 0x14001eb20
namespace ns_BSTArray_ctor_BGSProcedureRangeExecState {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSProcedureRangeExecState(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureRangeExecState

// @f4 0x14001eb40
namespace ns_BSTArray_ctor_BGSProcedureRange {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSProcedureRange(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureRange

// @f4 0x14001ec00
namespace ns_BSTBTree_ctor_Setting {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTBTree_ctor_Setting();
};

// BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTree<BSFixedString,Setting * __ptr64,SettingCo in the 2019 PC symbols; placeholder name kept (template: BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::)
RecordQueue* RecordQueue::BSTBTree_ctor_Setting()
{
    storage.Initialize();
    return this;
}
}   // namespace ns_BSTBTree_ctor_Setting

// @f4 0x14001ec60
namespace ns_BSTBTreePolicy_ctor_Setting {
struct ResultEc60 {
    char pad40[0x40];
    void* f40;
    char pad48[0x20];
    uint32_t f68;
};

struct OuterEc60 {
    uint32_t f0;
    uint32_t f4;
    uint64_t f8;
    uint64_t f10;
};

extern "C" ResultEc60* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);

OuterEc60* BSTBTreePolicy_ctor_Setting(OuterEc60* self)
{
    uint64_t zero = 0;
    self->f0 = (uint32_t)zero;
    self->f8 = zero;
    self->f10 = zero;
    self->f4 = 4;
    ResultEc60* r = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
    r->f68 = (uint32_t)zero;
    r->f40 = (void*)zero;
    self->f8 = (uint64_t)r;
    return self;
}
}   // namespace ns_BSTBTreePolicy_ctor_Setting

// @f4 0x14001ecd0
namespace ns_BSTHashMapBase_ctor_Setting {
struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTHashMapBase_ctor_Setting();
};

RecordQueue* RecordQueue::BSTHashMapBase_ctor_Setting()
{
    storage.Initialize();
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_Setting

// @f4 0x14001ed30
namespace ns_BSTObjectArena_ctor_BSNavmesh {
struct Node;

struct NodeList
{
    uint8_t unknown000[0x8];
    Node* headNode;
    Node** headLink;
    void* tailNode;
    void* owner;
    void* allocator;
    void* storage;
    uint32_t count;
};

void BSTObjectArenaScrapAllocBase_ctor(NodeList* object);

NodeList* BSTObjectArena_ctor_BSNavmesh(NodeList* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->tailNode = 0;
    object->owner = 0;
    object->headNode = 0;
    object->headLink = &object->headNode;
    object->allocator = 0;
    object->storage = 0;
    object->count = 0;
    return object;
}
}   // namespace ns_BSTObjectArena_ctor_BSNavmesh

// @f4 0x14001ef00
namespace ns_SettingCollectionMap_Setting_ctor {
// vftable of SettingCollectionMap<Setting>  src: RTTI
// (??_7?$SettingCollectionMap@VSetting@@@@6B@)
extern char SettingCollectionMap_Setting_vftable[];

// The 0x80-byte table the map constructor allocates and then clears.
struct AllocResult {
    char pad00[0x40];
    uint64_t field40;
    char pad48[0x20];
    uint32_t field68;
    char pad6c[0x14];
};

// The map embedded in the collection at offset 0x120.
struct SubMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void* obj, uint32_t size);

struct Obj {
    char pad0[8];
    bool flag8;
    char pad09[0x107];
    void* field110;
    char pad118[8];
    SubMap map;
};

// Constructs a SettingCollectionMap<Setting>: installs its vftable, clears its
// fields, and allocates and links an empty table into the embedded map.
// src: RTTI (vftable of SettingCollectionMap<Setting>)
void* SettingCollectionMapCtor(Obj* self) {
    self->field110 = nullptr;
    self->flag8 = false;
    ((void**)self)[0] = SettingCollectionMap_Setting_vftable;
    SubMap* map = &self->map;
    map->count = 0;
    map->capacity = 4;
    map->entries = nullptr;
    map->allocator = nullptr;
    AllocResult* result = (AllocResult*)BSTObjectArenaHeapAlloc_Allocate(map, 0x80);
    result->field68 = 0;
    result->field40 = 0;
    map->entries = result;
    return self;
}
}   // namespace ns_SettingCollectionMap_Setting_ctor

// @f4 0x14001ef70
namespace ns_SettingT_GameSettingCollection_ctor_uint {
class GameSettingCollection;

// Interface of the global settings collection: slot 1 takes a setting that registers itself.
class SettingRegistry {
public:
    virtual void Slot0() = 0;
    virtual void Register(void* setting) = 0;
};

extern SettingRegistry* SettingT_GameSettingCollection_pCollection;
extern __declspec(thread) uint32_t etMemContextS;
void SettingT_GameSettingCollection_InitCollection(void);

// src: RTTI (vtable symbol ??_7?$SettingT@VGameSettingCollection@@@@6B@)
template <class T>
class SettingT {
public:
    SettingT(const char* settingName, int32_t settingType);
    virtual void Refresh();

    int32_t type;
    const char* name;
};

template <class T>
SettingT<T>::SettingT(const char* settingName, int32_t settingType)
{
    name = settingName;
    type = settingType;

    // Raise the thread-local marker while the setting joins the collection, then restore the previous value.
    uint32_t previous = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(this);
    etMemContextS = previous;
}

template SettingT<GameSettingCollection>::SettingT(const char*, int32_t);
}   // namespace ns_SettingT_GameSettingCollection_ctor_uint

// @f4 0x14001eff0
namespace ns_SettingT_GameSettingCollection_ctor_float {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char SettingT_GameSettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_GameSettingCollection_pCollection;
extern "C" void SettingT_GameSettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_GameSettingCollection_ctor(S* self, void* arg, float val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(float*)((char*)self + 8) = val;
    void* vt = SettingT_GameSettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    Global* g = SettingT_GameSettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace ns_SettingT_GameSettingCollection_ctor_float

// @f4 0x14001f070
namespace ns_SettingT_INISettingCollection_ctor_float {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char SettingT_INISettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_INISettingCollection_ctor_float(S* self, void* arg, float val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(float*)((char*)self + 8) = val;
    void* vt = SettingT_INISettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_float

// @f4 0x14001f0f0
namespace ns_SettingT_INISettingCollection_ctor_bool {
// src: RTTI ??_7?$SettingT@VINISettingCollection@@@@6B@
extern char SettingT_INISettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_INISettingCollection_ctor_bool(S* self, void* arg, uint8_t val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(uint32_t*)((char*)self + 8) = 0;
    *(uint8_t*)((char*)self + 8) = val;
    void* vt = SettingT_INISettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_bool

// @f4 0x14001f380
namespace ns_BSTObjectArenaScrapAlloc_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

void* BSTObjectArenaScrapAlloc_ctor(void* first)
{
    BSTObjectArenaScrapAllocBase_ctor(first);
    return first;
}
}   // namespace ns_BSTObjectArenaScrapAlloc_ctor

// @f4 0x14001f3a0
namespace ns_hknpCollisionResult_BodyInfo_ctor {
// Hands the object pointer straight back.
void* hknpCollisionResult_BodyInfo_ctor(void* object)
{
    return object;
}
}   // namespace ns_hknpCollisionResult_BodyInfo_ctor

// @f4 0x14001f3b0
namespace ns_CFilter_ctor {
// CFilter_ctor: set dword field to value, return self (fluent setter).
// src: reasoned â€” store then return-this shape.
int* CFilter_ctor(int* self, int v) { *self = v; return self; }
}   // namespace ns_CFilter_ctor

// @f4 0x14001f3c0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeFollowerInfo {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RangeFollowerInfo(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeFollowerInfo

// @f4 0x14001f3d0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeLeaderInfo {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RangeLeaderInfo(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeLeaderInfo

// @f4 0x14001f3e0
namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void BSFixedString_ctor_2(Object* object, Source* source);

Object* SettingCollectionMap_Entry_ctor_BGSProcedureRange(Object* object, Source* source)
{
    BSFixedString_ctor_2(object, source);
    object->unknown008 = source->unknown008;
    return object;
}
}   // namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange

// @f4 0x14001f410
namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange_2 {
extern "C" void BSFixedString_ctor(void*);
struct S { char pad[8]; void* f8; };
S* SettingCollectionMap_Entry_ctor_BGSProcedureRange_2(S* self)
{
    BSFixedString_ctor(self);
    self->f8 = nullptr;
    return self;
}
}   // namespace ns_SettingCollectionMap_Entry_ctor_BGSProcedureRange_2

// @f4 0x14001f430
namespace ns_BSTBTreePolicy_EntryAccum_ctor_Setting {
extern "C" void BSFixedString_ctor(void*);
struct S { char pad[8]; void* f8; void* f10; };
S* BSTBTreePolicy_EntryAccum_ctor_Setting(S* self)
{
    BSFixedString_ctor(self);
    self->f8 = nullptr;
    self->f10 = nullptr;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_Setting

// @f4 0x14001f480
namespace ns_GameSettingCollection_ctor {
extern "C" {
uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* allocator, uint32_t size);
extern uint8_t SettingCollectionMap_Setting_vftable;
extern uint8_t GameSettingCollection_vftable;
}

uint8_t* GameSettingCollection_ctor(uint8_t* self)
{
    const uint64_t zero = 0;
    uint8_t* allocator = self + 0x120;

    *reinterpret_cast<uint64_t*>(self + 0x110) = zero;
    self[8] = static_cast<uint8_t>(zero);
    *reinterpret_cast<const void**>(self) = &SettingCollectionMap_Setting_vftable;

    *reinterpret_cast<uint32_t*>(allocator) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint32_t*>(allocator + 4) = 4;
    *reinterpret_cast<uint64_t*>(allocator + 8) = zero;
    *reinterpret_cast<uint64_t*>(allocator + 0x10) = zero;

    uint8_t* block = BSTObjectArenaHeapAlloc_Allocate(allocator, 0x80);
    *reinterpret_cast<uint32_t*>(block + 0x68) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint64_t*>(block + 0x40) = zero;
    *reinterpret_cast<uint8_t**>(allocator + 8) = block;

    *reinterpret_cast<const void**>(self) = &GameSettingCollection_vftable;
    return self;
}
}   // namespace ns_GameSettingCollection_ctor

// @f4 0x14001f680
namespace ns_RangeLeaderInfo_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A best value (starts at the lowest float) and an array.  src: reasoned name
struct Tracker {
    float best;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : best(-3.402823466e+38f)
{
}
}   // namespace ns_RangeLeaderInfo_ctor

// @f4 0x14001f760
namespace ns_bhkPickData_ctor_BGSProcedureRange {
struct bhkPickData;

struct bhkPickData
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x37];
    int m50; // +0x50
    uint8_t pad54[0xc];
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
    void* mc0; // +0xc0
    void* CustomCollideLayers; // +0xc8
    void* pnpCollector; // +0xd0
    int md8; // +0xd8
    uint8_t mdc;
    uint8_t mdc_hi; // +0xdc
    unsigned char mde; // +0xde
    bhkPickData();
};

bhkPickData::bhkPickData()
{
    this->m8 = 0xffff;
    this->mc = 0;
    this->m10 = 0;
    this->m0 = 0;
    this->m18 = 0;
    this->m50 = 0;
    (&this->m60)[0] = _mm_setzero_ps();
    this->m70 = _mm_setzero_ps();
    this->mb8 = 0;
    this->m80 = 0x7f7fffee;
    this->m88 = 0x7fffffff;
    this->m90 = 0xffffffff;
    (&this->m8c)[0] = 0xffff;
    this->m94 = 0;
    this->m98 = 0;
    this->ma0 = 0x7fffffff;
    this->ma8 = 0xffffffff;
    (&this->ma4)[0] = 0xffff;
    this->mac = 0;
    this->mb0 = 0;
    (&this->mc0)[0] = 0;
    this->CustomCollideLayers = 0;
    this->pnpCollector = 0;
    this->md8 = 3;
    this->mdc = 0x1; this->mdc_hi = 0x1;
    this->mde = 0;
}
}   // namespace ns_bhkPickData_ctor_BGSProcedureRange

// @f4 0x14001f820
namespace ns_hkBaseObject_ctor_BGSProcedureRange {
struct hkBaseObject
{
    virtual void unknown000();
};

hkBaseObject hkBaseObject_ctor_BGSProcedureRange()
{
    return hkBaseObject();
}
}   // namespace ns_hkBaseObject_ctor_BGSProcedureRange

// @f4 0x14001f830
namespace ns_hkBool_ctor {
// Hands the object pointer straight back.
void* hkBool_ctor(void* object)
{
    return object;
}
}   // namespace ns_hkBool_ctor

// @f4 0x14001f840
namespace ns_hkSimdFloat32_ctor {
// Hands the object pointer straight back.
void* hkSimdFloat32_ctor(void* object)
{
    return object;
}
}   // namespace ns_hkSimdFloat32_ctor

// @f4 0x14001f850
namespace ns_hkVector4f_ctor_BGSProcedureRange {
// Copy assignment of a 16-byte aligned four-float vector.

struct Vector4
{
	Vector4& operator=(const Vector4& a_rhs);

	__m128 quad;  // 00
};

// src: reasoned name (copy assignment of one aligned vector register)
Vector4& Vector4::operator=(const Vector4& a_rhs)
{
	quad = a_rhs.quad;
	return *this;
}
}   // namespace ns_hkVector4f_ctor_BGSProcedureRange

// @f4 0x14001f860
namespace ns_hkVector4f_ctor_BGSProcedureRange_2 {
// Hands the object pointer straight back.
void* hkVector4f_ctor(void* object)
{
    return object;
}
}   // namespace ns_hkVector4f_ctor_BGSProcedureRange_2

// @f4 0x14001f870
namespace ns_hkcdRay_ctor {
// Hands the object pointer straight back.
void* hkcdRay_ctor(void* object)
{
    return object;
}
}   // namespace ns_hkcdRay_ctor

// @f4 0x14001f880
namespace ns_hknpBodyId_ctor_hkHandle {
// A 32-bit value wrapper.
struct Value {
    uint32_t value;

    Value& hknpBodyId_ctor_hkHandle(const Value& other);
};

// Copies the value from another wrapper and returns this one.
Value& Value::hknpBodyId_ctor_hkHandle(const Value& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_hknpBodyId_ctor_hkHandle

// @f4 0x14001f890
namespace ns_hknpBodyId_ctor_BGSProcedureRange {
// Hands the object pointer straight back.
void* hknpBodyId_ctor_BGSProcedureRange(void* object)
{
    return object;
}
}   // namespace ns_hknpBodyId_ctor_BGSProcedureRange

// @f4 0x14001f8a0
namespace ns_hknpClosestHitCollector_ctor {
struct hknpClosestHitCollector;

struct hknpClosestHitCollector
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    volatile unsigned char m80; // +0x80
    hknpClosestHitCollector();
};


extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];

hknpClosestHitCollector::hknpClosestHitCollector()
{
    this->m0 = hknpCollisionQueryCollector_vftable;
    this->m8 = 0;
    this->m10 = g_vectorfConstants_34_m128_f32_0;
    this->m0 = hknpClosestHitCollector_vftable;
    this->m78 = 0;
    (&this->m40)[0] = 0x7f7fffee;
    this->m20 = _mm_setzero_ps();
    this->m30 = _mm_setzero_ps();
    this->m48 = 0x7fffffff;
    this->m50 = 0xffffffff;
    (&this->m4c)[0] = 0xffff;
    this->m54 = 0;
    this->m60 = 0x7fffffff;
    this->m58 = 0;
    this->m60 = 0x7fffffff;
    (&this->m68)[0] = 0xffffffff;
    this->m64 = 0xffff;
    this->m6c = 0;
    this->m70 = 0;
    this->m10 = g_vectorfConstants_34_m128_f32_0;
    (&this->m78)[0] = 0;
    this->m20 = _mm_setzero_ps();
    (&this->m40)[0] = 0x7f7fffee;
    (&this->m30)[0] = _mm_setzero_ps();
    this->m48 = 0x7fffffff;
    this->m50 = 0xffffffff;
    (&this->m4c)[0] = 0xffff;
    this->m54 = 0;
    this->m58 = 0;
    (&this->m60)[0] = 0x7fffffff;
    (&this->m68)[0] = 0xffffffff;
    this->m64 = 0xffff;
    this->m6c = 0;
    this->m70 = 0;
    this->m80 = 0;
}
}   // namespace ns_hknpClosestHitCollector_ctor

// @f4 0x14001f970
namespace ns_hknpCollisionQuery_ctor {
struct MidHeader {
    uint64_t f0;
    uint16_t f8;
    uint32_t fc;
    uint64_t f10;
    uint8_t f18;
};

MidHeader* hknpCollisionQuery_ctor(MidHeader* self)
{
    self->f8 = 0xffff;
    self->fc = 0;
    self->f10 = 0;
    self->f0 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace ns_hknpCollisionQuery_ctor

// @f4 0x14001f990
namespace ns_hknpCollisionQueryCollector_ctor {
extern char hknpCollisionQueryCollector_vftable;
extern __m128 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector();

    void* vtable;
    uint32_t field_08;
    uint32_t field_0c;
    __m128 field_10;
};

// src: RTTI (class and vtable ??_7hknpCollisionQueryCollector@@6B@)
hknpCollisionQueryCollector::hknpCollisionQueryCollector()
{
    field_08 = 0;
    vtable = &hknpCollisionQueryCollector_vftable;
    field_10 = g_vectorfConstants_34_m128_f32_0;
}
}   // namespace ns_hknpCollisionQueryCollector_ctor

// @f4 0x14001f9b0
namespace ns_hknpCollisionResult_ctor {
struct State
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint16_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint16_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
};

State* hknpCollisionResult_ctor(State* state)
{
    state->unk20 = 0x7f7fffee;
    uint16_t flag = 0xffff;
    (&state->unk58)[0] = 0;
    __m128 zero = _mm_setzero_ps();
    state->unk00 = zero;
    (&state->unk10)[0] = zero;
    state->unk28 = 0x7fffffff;
    (&state->unk30)[0] = 0xffffffff;
    state->unk2c = flag;
    state->unk34 = 0;
    state->unk38 = 0;
    state->unk40 = 0x7fffffff;
    (&state->unk48)[0] = 0xffffffff;
    state->unk44 = flag;
    state->unk4c = 0;
    state->unk50 = 0;
    return state;
}
}   // namespace ns_hknpCollisionResult_ctor

// @f4 0x14001fa10
namespace ns_hknpMaterialId_ctor_hkHandle {
// src: reasoned - copies a 16-bit value and returns the destination address.
unsigned short* CopyWordValue(unsigned short* destination, const unsigned short* source)
{
    *destination = *source;
    return destination;
}
}   // namespace ns_hknpMaterialId_ctor_hkHandle

// @f4 0x14001fa20
namespace ns_hknpMaterialId_ctor_BGSProcedureRange {
// Hands the object pointer straight back.
void* hknpMaterialId_ctor(void* object)
{
    return object;
}
}   // namespace ns_hknpMaterialId_ctor_BGSProcedureRange

// @f4 0x14001fa30
namespace ns_hknpQueryFilterData_ctor {
struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};


Object* hknpQueryFilterData_ctor(Object* apThis)
{
	apThis->u0 = 0xffff;
	apThis->u4 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_hknpQueryFilterData_ctor

// @f4 0x14001fa50
namespace ns_hknpRayCastQuery_ctor_BGSProcedureRange {
// src: reasoned
struct Entry
{
    Entry();

    void*    unk00;  // 0x00
    uint16_t index;  // 0x08, 0xFFFF when unset
    uint16_t unk0A;
    uint32_t unk0C;  // 0x0C
    void*    unk10;  // 0x10
    bool     unk18;  // 0x18
    uint8_t  unk19[0x37];
    uint32_t unk50;  // 0x50
};

// Constructor: an empty entry.
Entry::Entry()
{
    index = 0xFFFF;
    unk0C = 0;
    unk10 = NULL;
    unk00 = NULL;
    unk18 = false;
    unk50 = 0;
}
}   // namespace ns_hknpRayCastQuery_ctor_BGSProcedureRange

// @f4 0x14001fa70
namespace ns_hknpRayCastQueryResult_ctor {
struct BoundsState
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint16_t unk2c;
    uint16_t unk2e;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint16_t unk44;
    uint16_t unk46;
    uint32_t unk48;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
};

BoundsState* hknpRayCastQueryResult_ctor(BoundsState* state)
{
    state->unk20 = 0x7f7fffee;
    (&state->unk58)[0] = 0;
    state->unk00 = _mm_setzero_ps();
    (&state->unk10)[0] = _mm_setzero_ps();
    state->unk28 = 0x7fffffff;
    (&state->unk30)[0] = 0xffffffff;
    state->unk2c = 0xffff;
    state->unk34 = 0;
    state->unk38 = 0;
    state->unk40 = 0x7fffffff;
    (&state->unk48)[0] = 0xffffffff;
    state->unk44 = 0xffff;
    state->unk4c = 0;
    state->unk50 = 0;
    return state;
}
}   // namespace ns_hknpRayCastQueryResult_ctor

// @f4 0x14001fad0
namespace ns_HandleDetail_AsKeyStorage_dtor_RangeFollowerInfo {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RangeFollowerInfo()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RangeFollowerInfo

// @f4 0x14001fae0
namespace ns_HandleDetail_AsKeyStorage_dtor_RangeLeaderInfo {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RangeLeaderInfo()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_RangeLeaderInfo

// @f4 0x14001faf0
namespace ns_AutoRegisterCreator_dtor_BGSProcedureRange {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const IBSTCreator_IProcedure_vftable[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure(IBSTCreator_IProcedure* object)
{
    object->vtable = IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_BGSProcedureRange

// @f4 0x14001fb00
namespace ns_AutoRegisterFactory_dtor_BGSProcedureRange {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const IBSTCreator_IProcedure_vftable[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure(IBSTCreator_IProcedure* object)
{
    object->vtable = IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_BGSProcedureRange

// @f4 0x14001fb10
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_dtor {
// Object whose vtable is installed here (src: RTTI IPackageDataTypeCheck).
struct IPackageDataTypeCheck {
    const void* const* vtable;
};

// vtable of IPackageDataTypeCheck (src: RTTI .?AVIPackageDataTypeCheck@@)
extern const void* const IPackageDataTypeCheck_vftable[];

// src: RTTI (constructor of IPackageDataTypeCheck with nothing to do but install its vtable)
void ConstructIPackageDataTypeCheck(IPackageDataTypeCheck* object)
{
    object->vtable = IPackageDataTypeCheck_vftable;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_dtor

// @f4 0x14001fb20
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_dtor {
extern "C" void BGSProcedureBase_dtor(void* self);
// src: PC_PDB_2019 0x14001fb20
void BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_dtor(void* self) { BGSProcedureBase_dtor(self); }
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_dtor

// @f4 0x14001fb30
namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_dtor {
// Object whose vtable is installed here (src: RTTI IProcedureTreeExecState).
struct IProcedureTreeExecState {
    const void* const* vtable;
};

// vtable of IProcedureTreeExecState (src: RTTI .?AVIProcedureTreeExecState@@)
extern const void* const IProcedureTreeExecState_vftable[];

// src: RTTI (constructor of IProcedureTreeExecState with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIProcedureTreeExecState(IProcedureTreeExecState* object)
{
    object->vtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_dtor

// @f4 0x14001fb40
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_dtor {
void BSReadWriteLock_UnlockRead(void* apObject);

void BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_dtor(void** apThis)
{
	if (*apThis)
		BSReadWriteLock_UnlockRead(*apThis);
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_dtor

// @f4 0x14001fb50
namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_dtor {
// src: Fallout 4 1.10.163 x64 disassembly
void ReleaseSpinLockIfPresent(BSSpinLock* const* lockSlot)
{
    BSSpinLock* lock = *lockSlot;
    if (lock)
    {
        const uint32_t count = lock->lockCount;
        const uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(
                (long*)&lock->lockCount,
                static_cast<long>(remaining),
                static_cast<long>(count));
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSAutoLock_BSSpinLock_BSAutoLockDefaultPolicy_dtor

// @f4 0x14001fb80
namespace ns_BSAutoLockDefaultPolicy_BSSpinLock_dtor {
// Does nothing (an empty override or callback).
void BSAutoLockDefaultPolicy_BSSpinLock_dtor()
{
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSSpinLock_dtor

// @f4 0x14001fb90
namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_dtor {
// Does nothing (an empty override or callback).
void BSAutoLockReadLockPolicy_BSReadWriteLock_dtor()
{
}
}   // namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_dtor

// @f4 0x14001fba0
namespace ns_BSPointerHandleSmartPointer_dtor {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    Object* object;
};

void BSPointerHandleSmartPointer_dtor(RefPtr* reference)
{
    Object* object = reference->object;
    if (object != NULL)
    {
        Counted* counted = &object->counted;
        long newCount = _InterlockedDecrement(&counted->refCount);
        if ((newCount & 0x3ff) == 0)
            counted->unknown008();
    }
}
}   // namespace ns_BSPointerHandleSmartPointer_dtor

// @f4 0x14001fbd0
namespace ns_BSSimpleList_Setting_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_Setting_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_Setting_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_Setting_dtor

// @f4 0x14001fc70
namespace ns_BSTArray_dtor_BGSProcedureRangeExecState {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureRangeExecState();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureRangeExecState_WaypointRecordArray::BSTArray_dtor_BGSProcedureRangeExecState()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureRangeExecState

// @f4 0x14001fcb0
namespace ns_BSTArray_dtor_BGSProcedureRange {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureRange();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_BGSProcedureRange()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureRange

// @f4 0x14001fcf0
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_dtor {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = BSTArrayBase_IAllocatorFunctor_vftable;
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_dtor

// @f4 0x14001fd00
namespace ns_BSTArrayConstIterator_BSNavmeshWaypoint_dtor {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_BSNavmeshWaypoint_dtor()
{
}
}   // namespace ns_BSTArrayConstIterator_BSNavmeshWaypoint_dtor

// @f4 0x14001fd10
namespace ns_BSTArrayConstIterator_BGSProcedureRangeExecState_WaypointRecord_dtor {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_BGSProcedureRangeExecState_WaypointRecord_dtor()
{
}
}   // namespace ns_BSTArrayConstIterator_BGSProcedureRangeExecState_WaypointRecord_dtor

// @f4 0x14001fd20
namespace ns_BSTArrayConstIterator_dtor {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_dtor()
{
}
}   // namespace ns_BSTArrayConstIterator_dtor

// @f4 0x14001fd30
namespace ns_BSTArrayIterator_BSNavmeshWaypoint_dtor {
// Does nothing (an empty override or callback).
void BSTArrayIterator_BSNavmeshWaypoint_dtor()
{
}
}   // namespace ns_BSTArrayIterator_BSNavmeshWaypoint_dtor

// @f4 0x14001fd40
namespace ns_BSTArrayIterator_BGSProcedureRangeExecState_WaypointRecord_dtor {
// Does nothing (an empty override or callback).
void BSTArrayIterator_BGSProcedureRangeExecState_WaypointRecord_dtor()
{
}
}   // namespace ns_BSTArrayIterator_BGSProcedureRangeExecState_WaypointRecord_dtor

// @f4 0x14001fd50
namespace ns_BSTArrayIterator_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor {
// Does nothing (an empty override or callback).
void BSTArrayIterator_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor()
{
}
}   // namespace ns_BSTArrayIterator_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_dtor

// @f4 0x14001fd60
namespace ns_BSTBTree_dtor_BSFixedString {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTBTreePolicy_dtor_Setting(void*);

void BSTBTree_dtor_BSFixedString(Object* apArg1)
{
    BSTBTreePolicy_dtor_Setting(&apArg1->m8);
}
}   // namespace ns_BSTBTree_dtor_BSFixedString

// @f4 0x14001fd70
namespace ns_BSTBTreePolicy_dtor_Setting {
// src: reasoned name (recursive B-tree style arena block, deduced from the release walk).
struct BTreeBlock {
    struct Value {
        uint64_t key;
        uint64_t payload;
    };

    Value values[4];          // +0x00
    BTreeBlock* children[5];  // +0x40
    uint32_t count;           // +0x68
};

// src: reasoned name (owner of the tree and its free list).
struct BTreeOwner {
    uint32_t nodeCount;       // +0x00
    uint32_t statCounter;     // +0x04
    BTreeBlock* root;         // +0x08
    BTreeBlock* freeList;     // +0x10
};

void BSTBTreePolicy_ClearNode_Setting(BTreeOwner* owner, BTreeBlock** link, void* context, bool release);
void BSFixedString_dtor(void* value);
void BSTObjectArenaHeapAlloc_Deallocate(BTreeOwner* owner, void* block);

// Releases every node owned by the tree and empties its free list.
void BSTBTreePolicy_dtor_Setting(BTreeOwner* owner)  // src: reasoned name (tree teardown)
{
    void* context;
    BTreeBlock* block = owner->root;
    if (block) {
        uint32_t count = block->count;
        if (count) {
            BTreeBlock::Value* value = block->values;
            BTreeBlock** child = block->children;
            do {
                BSTBTreePolicy_ClearNode_Setting(owner, child, &context, true);
                BSFixedString_dtor(value);
                value = value + 1;
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode_Setting(owner, child, &context, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(owner, block);
        owner->statCounter -= 4;
    }
    BTreeBlock*& freeListRef = owner->freeList;
    owner->root = nullptr;
    BTreeBlock* freeBlock = freeListRef;
    while (freeBlock) {
        BTreeBlock* dead = freeBlock;
        freeBlock = dead->children[0];
        BSTObjectArenaHeapAlloc_Deallocate(owner, dead);
    }
    owner->nodeCount = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_Setting

// @f4 0x14001fe60
namespace ns_BSTObjectArena_dtor_BSNavmesh {
class RefCountedItem
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue;

// A block holds 32 item slots followed by the link to the next block.
void BSTObjectArenaScrapAlloc_Deallocate(ItemQueue* queue, void** block);
void BSTObjectArenaScrapAllocBase_dtor(ItemQueue* queue);

class ItemQueue
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void BSTObjectArena_dtor_BSNavmesh();
};

void ItemQueue::BSTObjectArena_dtor_BSNavmesh()
{
    while (count != 0) {
        RefCountedItem* item = static_cast<RefCountedItem*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        BSTObjectArenaScrapAlloc_Deallocate(this, freeBlocks);
        freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSNavmesh

// @f4 0x1400200d0
namespace ns_SettingCollectionList_Setting_dtor {
class Setting;
struct SettingCollectionVTable;
struct MemoryManager;

struct SettingListNode
{
    Setting* setting;
    SettingListNode* next;
};

struct SettingCollectionList
{
    const SettingCollectionVTable* vtable;
    char fileName[260];
    void* file;
    SettingListNode head;

    void SettingCollectionList_Setting_dtor();
};

extern const SettingCollectionVTable SettingCollectionList_Setting_vftable;
extern const SettingCollectionVTable SettingCollection_Setting_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_Setting_dtor(SettingListNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void DeleteNode(SettingListNode* node)
{
    if (node)
    {
        BSSimpleList_Setting_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}

__forceinline void ClearList(SettingListNode& head)
{
    while (head.next)
    {
        SettingListNode* next = head.next->next;
        head.next->next = nullptr;
        DeleteNode(head.next);
        head.next = next;
    }
    head.setting = nullptr;
}

void SettingCollectionList::SettingCollectionList_Setting_dtor()
{
    vtable = &SettingCollectionList_Setting_vftable;
    ClearList(head);
    BSSimpleList_Setting_dtor(&head);
    vtable = &SettingCollection_Setting_vftable;
}
}   // namespace ns_SettingCollectionList_Setting_dtor

// @f4 0x1400201a0
namespace ns_SettingCollectionMap_Setting_dtor {
// src: RTTI ??_7?$SettingCollectionMap@VSetting@@@@6B@
extern char SettingCollectionMap_Setting_vftable[];
// src: RTTI ??_7?$SettingCollection@VSetting@@@@6B@
extern char SettingCollection_Setting_vftable[];
extern "C" void BSTBTreePolicy_dtor_Setting(void*);
struct S { char pad[0x120]; };
void* SettingCollectionMap_Setting_dtor(S* self)
{
    *(void**)self = SettingCollectionMap_Setting_vftable;
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    void* r = SettingCollection_Setting_vftable;
    *(void**)self = r;
    return r;
}
}   // namespace ns_SettingCollectionMap_Setting_dtor

// @f4 0x1400201e0
namespace ns_SettingT_GameSettingCollection_dtor {
class GameSettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_GameSettingCollection_pCollection;
extern "C" void SettingT_GameSettingCollection_InitCollection(void*);
extern "C" void* Setting_dtor(void*);

void* SettingT_GameSettingCollection_dtor(void* self)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    SettingT_GameSettingCollection_InitCollection(self);
    Global* g = SettingT_GameSettingCollection_pCollection;
    g->vtable->fn(g, self);
    return Setting_dtor(self);
}
}   // namespace ns_SettingT_GameSettingCollection_dtor

// @f4 0x140020220
namespace ns_SettingT_INISettingCollection_dtor {
class INISettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection(void*);
extern "C" void* Setting_dtor(void*);

void* SettingT_INISettingCollection_dtor(void* self)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    SettingT_INISettingCollection_InitCollection(self);
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    return Setting_dtor(self);
}
}   // namespace ns_SettingT_INISettingCollection_dtor

// @f4 0x140020260
namespace ns_hkRefPtr_hknpBSWorld_dtor_BGSProcedureRange {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBSWorld_dtor_BGSProcedureRange

// @f4 0x1400202d0
namespace ns_BSTObjectArenaScrapAlloc_dtor {
extern void BSTObjectArenaScrapAllocBase_dtor();

void BSTObjectArenaScrapAlloc_dtor()
{
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTObjectArenaScrapAlloc_dtor

// @f4 0x1400202e0
namespace ns_BSTScatterTableBase_ConstIterator_dtor_RangeFollowerInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_RangeFollowerInfo()
{
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_dtor_RangeFollowerInfo

// @f4 0x1400202f0
namespace ns_BSTScatterTableBase_ConstIterator_dtor_RangeLeaderInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_RangeLeaderInfo()
{
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_dtor_RangeLeaderInfo

// @f4 0x140020300
namespace ns_SettingCollectionMap_Entry_dtor {
extern "C" void BSFixedString_dtor(void* self);
// src: PC_PDB_2019 0x140020300
void SettingCollectionMap_Entry_dtor(void* self) { BSFixedString_dtor(self); }
}   // namespace ns_SettingCollectionMap_Entry_dtor

// @f4 0x140020310
namespace ns_BSTBTreePolicy_EntryAccum_dtor_BSFixedString {
extern "C" void BSFixedString_dtor(void* self);
// src: PC_PDB_2019 0x140020310
void BSTBTreePolicy_EntryAccum_dtor_BSFixedString(void* self) { BSFixedString_dtor(self); }
}   // namespace ns_BSTBTreePolicy_EntryAccum_dtor_BSFixedString

// @f4 0x140020320
namespace ns_FindTriangleForLocationTraversableFilter_dtor {
// Object whose vtable is installed here (src: RTTI FindTriangleForLocationFilter).
struct FindTriangleForLocationFilter {
    const void* const* vtable;
};

// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const FindTriangleForLocationFilter_vftable[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter(FindTriangleForLocationFilter* object)
{
    object->vtable = FindTriangleForLocationFilter_vftable;
}
}   // namespace ns_FindTriangleForLocationTraversableFilter_dtor

// @f4 0x140020330
namespace ns_GameSettingCollection_dtor {
// src: RTTI vtables ??_7?$SettingCollectionMap@VSetting@@@@6B@ and ??_7?$SettingCollection@VSetting@@@@6B@
class Setting {};
template<class T> class SettingCollectionMap { char pad[0x118]; public: virtual void f() {} };
template<class T> class SettingCollection { char pad[0x118]; public: virtual void f() {} };

extern "C" void BSTBTreePolicy_dtor_Setting(void*);

void GameSettingCollection_dtor(SettingCollection<Setting>* self)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    self->SettingCollection<Setting>::SettingCollection();
}
}   // namespace ns_GameSettingCollection_dtor

// @f4 0x1400203b0
namespace ns_RangeLeaderInfo_dtor {
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

struct Inner {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
struct Outer {
    void* pad0;
    Inner inner;
};

void RangeLeaderInfo_dtor(Outer* self)
{
    Inner* a = &self->inner;
    if (a->alloc.data) {
        a->alloc.Deallocate();
        a->base.size = 0;
    }
    BSTArrayBase_dtor(&a->base.size);
    BSTArrayHeapAllocator_dtor(&a->alloc);
}
}   // namespace ns_RangeLeaderInfo_dtor

// @f4 0x1400203f0
namespace ns_bhkPickData_dtor {
struct RefObj {
    void** vtbl;
    uint32_t ref;
};
struct Self {
    char pad[0xc0];
    RefObj* ptr;
};

void bhkPickData_dtor(Self* self)
{
    RefObj* p = self->ptr;
    if (!p || !*(uint16_t*)((char*)p + 0xa)) {
        self->ptr = nullptr;
        return;
    }
    uint32_t oldv;
    uint32_t desired;
    do {
        oldv = p->ref;
        desired = oldv ^ (((oldv - 1) ^ oldv) & 0xffff);
    } while (_InterlockedCompareExchange((long*)&p->ref, desired, oldv) != oldv);
    if ((uint16_t)desired != 0) {
        self->ptr = nullptr;
        return;
    }
    void** vt = p->vtbl;
    ((void (*)(RefObj*))vt[3])(p);
    self->ptr = nullptr;
}
}   // namespace ns_bhkPickData_dtor

// @f4 0x1400204a0
namespace ns_hknpClosestHitCollector_operator_delete {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpClosestHitCollector_operator_delete(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x90);
}
}   // namespace ns_hknpClosestHitCollector_operator_delete

// @f4 0x1400204e0
namespace ns_hknpCollisionQueryCollector_operator_delete {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpCollisionQueryCollector_operator_delete(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x20);
}
}   // namespace ns_hknpCollisionQueryCollector_operator_delete

// @f4 0x140020560
namespace ns_BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange {
extern "C" void BSPathingSolution_dtor(void*);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

struct Ref { long refs; };
struct Holder { Ref* ptr; };

Holder* BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange(Holder* self, Ref* p)
{
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (!old) return self;
    if (_InterlockedDecrement(&old->refs) != 0) return self;
    BSPathingSolution_dtor(old);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, 0);
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingSolution_BGSProcedureRange

// @f4 0x1400205d0
namespace ns_BSTSmartPointer_operator_assign_IMovementParameters_BGSProcedureRange {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };
struct Src { Ref* p; };

Holder* BSTSmartPointer_operator_assign_IMovementParameters_BGSProcedureRange(Holder* self, Src* src)
{
    Ref* p = src->p;
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            void** vt = old->vtbl;
            ((void (*)(Ref*, int))vt[0])(old, 1);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IMovementParameters_BGSProcedureRange

// @f4 0x140020610
namespace ns_BSTSmartPointer_operator_assign_MovementParameters {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };

Holder* BSTSmartPointer_operator_assign_MovementParameters(Holder* self, Ref* p)
{
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            void** vt = old->vtbl;
            ((void (*)(Ref*, int))vt[0])(old, 1);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementParameters

// @f4 0x140020650
namespace ns_NiPointer_Actor_operator_assign_BGSProcedureRange {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_Actor_operator_assign_BGSProcedureRange(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_Actor_operator_assign_BGSProcedureRange(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace ns_NiPointer_Actor_operator_assign_BGSProcedureRange

// @f4 0x1400206a0
namespace ns_NiPointer_TESObjectREFR_operator_assign_BGSProcedureRange {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_TESObjectREFR_operator_assign_BGSProcedureRange(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace ns_NiPointer_TESObjectREFR_operator_assign_BGSProcedureRange

// @f4 0x1400207e0
namespace ns_SettingCollectionMap_Entry_operator_assign {
void BSFixedString_operator_assign(void*, void*);

struct Obj { char pad[8]; void* field8; };

Obj* SettingCollectionMap_Entry_operator_assign(Obj* self, Obj* src)
{
    BSFixedString_operator_assign(self, src);
    self->field8 = src->field8;
    return self;
}
}   // namespace ns_SettingCollectionMap_Entry_operator_assign

// @f4 0x140020810
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_Setting {
void BSFixedString_operator_assign(void*, void*);

struct Obj { char pad[8]; void* field8; void* field10; };

Obj* BSTBTreePolicy_EntryAccum_operator_assign_Setting(Obj* self, Obj* src)
{
    BSFixedString_operator_assign(self, src);
    self->field8 = src->field8;
    self->field10 = src->field10;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_Setting

// @f4 0x140020ef0
namespace ns_BSContainer_HashMapDeleter_operator_call_RangeFollowerInfo {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: deallocation of the third argument followed by a constant integer result.
int ReleaseHeapEntry(void*, void*, void* entry)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_RangeFollowerInfo

// @f4 0x140021080
namespace ns_NiPointer_NiAVObject_vector_deleting_dtor {
// src: PC_PDB_2019 0x140021080

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiAVObject
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiAVObject* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiAVObject*))vt[1])(o);
        }
    }
}

void* DestroyNiAVObjectPointers(NiPointer<NiAVObject>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<NiAVObject>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiAVObject_vector_deleting_dtor

// @f4 0x140021180
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureRange {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureRange(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureRange
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400211d0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureRange {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureRange(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureRange
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021220
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataInt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataInt(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataInt
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140021270
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureRangeParamTypes {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureBase_dtor(void* object);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureRangeParamTypes(void* object, unsigned int flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureRangeParamTypes

// @f4 0x1400212d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureRangeExecState {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};
#endif

IProcedureTreeExecState* BGSTypedItem_scalar_deleting_dtor_BGSProcedureRangeExecState(IProcedureTreeExecState* object, unsigned int flags)
{
    object->IProcedureTreeExecState::~IProcedureTreeExecState();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureRangeExecState
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x140021320
namespace ns_BSSimpleList_Setting_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_Setting_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_Setting_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_Setting_scalar_deleting_dtor(int flags)
{
    BSSimpleList_Setting_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_Setting_scalar_deleting_dtor

// @f4 0x140021380
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1400213d0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureRange_IProcedure_scalar_deleting_dtor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_scalar_deleting_dtor
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021420
namespace ns_BSTEventSink_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_MovementMessageUpdateRequestImmediate_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_MovementMessageUpdateRequestImmediate_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_MovementMessageUpdateRequestImmediate_scalar_deleting_dtor

// @f4 0x140021470
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry::BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeFollowerInfo

// @f4 0x1400214c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry::BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeLeaderInfo

// @f4 0x140021510
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSNavmesh {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class CountedObject
{
public:
	virtual void* DeleteThis(uint32_t a_flags);  // slot 0: deleting destructor

	long refCount;  // 08
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct RefHolder
{
	RefHolder* BSTSmartPointer_scalar_deleting_dtor_BSNavmesh(uint32_t a_flags);

	CountedObject* object;  // 00
};

RefHolder* RefHolder::BSTSmartPointer_scalar_deleting_dtor_BSNavmesh(uint32_t a_flags)
{
	CountedObject* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis(1);
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSNavmesh

// @f4 0x140021580
namespace ns_SettingCollection_Setting_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char SettingCollection_Setting_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* SettingCollection_Setting_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &SettingCollection_Setting_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_SettingCollection_Setting_scalar_deleting_dtor

// @f4 0x1400215d0
namespace ns_SettingCollectionList_Setting_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_Setting_dtor(void* object);

void* SettingCollectionList_Setting_scalar_deleting_dtor(void* object, unsigned int flags)
{
    SettingCollectionList_Setting_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_SettingCollectionList_Setting_scalar_deleting_dtor

// @f4 0x140021630
namespace ns_SettingCollectionMap_Setting_scalar_deleting_dtor {
extern "C" {
void BSTBTreePolicy_dtor_Setting(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class Setting { public: virtual void f(); };
template<class T> class SettingCollection { public: virtual void f(); };
template<class T> class SettingCollectionMap { public: virtual void f(); };

void* SettingCollectionMap_Setting_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_SettingCollectionMap_Setting_scalar_deleting_dtor

// @f4 0x1400216b0
namespace ns_SettingT_GameSettingCollection_scalar_deleting_dtor {
extern "C" {
void SettingT_GameSettingCollection_InitCollection(void* self);
void Setting_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class GameSettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_GameSettingCollection_pCollection;

void* SettingT_GameSettingCollection_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    SettingT_GameSettingCollection_InitCollection(self);
    Global* g = SettingT_GameSettingCollection_pCollection;
    g->vtable->fn(g, self);
    Setting_dtor(self);
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_SettingT_GameSettingCollection_scalar_deleting_dtor

// @f4 0x140021730
namespace ns_SettingT_INISettingCollection_scalar_deleting_dtor {
extern "C" {
void SettingT_INISettingCollection_InitCollection(void* self);
void Setting_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class INISettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;

void* SettingT_INISettingCollection_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    SettingT_INISettingCollection_InitCollection(self);
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    Setting_dtor(self);
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_scalar_deleting_dtor

// @f4 0x1400217b0
namespace ns_BGSProcedureRange_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureRange, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureRange
{
public:
	virtual ~BGSProcedureRange() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureRange_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureRange::BGSProcedureRange_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureRange::~BGSProcedureRange();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureRange_scalar_deleting_dtor

// @f4 0x140021810
namespace ns_BGSProcedureRangeExecState_scalar_deleting_dtor {
class BGSProcedureRangeExecState {
public:
    void* BGSProcedureRangeExecState_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureRangeExecState_dtor(void* object);

void* BGSProcedureRangeExecState::BGSProcedureRangeExecState_scalar_deleting_dtor(unsigned int flags)
{
    BGSProcedureRangeExecState_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSProcedureRangeExecState_scalar_deleting_dtor

// @f4 0x140021870
namespace ns_SettingCollectionMap_Entry_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFixedString_dtor(void* object);

void* SettingCollectionMap_Entry_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSFixedString_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_SettingCollectionMap_Entry_scalar_deleting_dtor

// @f4 0x1400218d0
namespace ns_GameSettingCollection_scalar_deleting_dtor {
extern "C" {
void BSTBTreePolicy_dtor_Setting(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class Setting { public: virtual void f(); };
template<class T> class SettingCollection { public: virtual void f(); };
template<class T> class SettingCollectionMap { public: virtual void f(); };

void* GameSettingCollection_scalar_deleting_dtor(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor_Setting((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_GameSettingCollection_scalar_deleting_dtor

// @f4 0x140021950
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace ns_IMovementParameters_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* IMovementParameters_scalar_deleting_dtor(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_IMovementParameters_scalar_deleting_dtor
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x1400219a0
namespace ns_INISettingCollection_scalar_deleting_dtor {
class INISettingCollection {
public:
    void* INISettingCollection_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_Setting_dtor(void* object);

void* INISettingCollection::INISettingCollection_scalar_deleting_dtor(unsigned int flags)
{
    SettingCollectionList_Setting_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_INISettingCollection_scalar_deleting_dtor

// @f4 0x140021a00
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace ns_MovementParameters_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* MovementParameters_scalar_deleting_dtor(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementParameters_scalar_deleting_dtor
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x140021a50
namespace ns_RangeLeaderInfo_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* RangeLeaderInfo_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    LocalBSTArray<void*> items;    // 0x08
};

void* Holder::RangeLeaderInfo_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_RangeLeaderInfo_scalar_deleting_dtor

// @f4 0x140021ae0
namespace ns_Setting_scalar_deleting_dtor {
class Setting {
public:
    void* Setting_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void Setting_dtor(void* object);

void* Setting::Setting_scalar_deleting_dtor(unsigned int flags)
{
    Setting_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_Setting_scalar_deleting_dtor

// @f4 0x140021b40
namespace ns_hkBaseObject_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

Object* hkBaseObject_scalar_deleting_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return apArg1;
}
}   // namespace ns_hkBaseObject_scalar_deleting_dtor

// @f4 0x140021b50
namespace ns_hknpClosestHitCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpClosestHitCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace ns_hknpClosestHitCollector_scalar_deleting_dtor

// @f4 0x140021b90
namespace ns_hknpCollisionQueryCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCollisionQueryCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace ns_hknpCollisionQueryCollector_scalar_deleting_dtor

// @f4 0x140021bd0
namespace ns_operator_delete_array {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void operator_delete_array(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_operator_delete_array

// @f4 0x140022110
namespace ns_BSSimpleList_Setting_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_Setting_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_Setting_AddHead

// @f4 0x140022270
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting {
extern "C" {
    void BSFixedString_dtor();
    __declspec(dllimport) int memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);
}

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting(char* dst, char* src, uint32_t count)
{
    BSFixedString_dtor();
    memcpy_s(dst, 0x10, src + (uint64_t)count * 16, 0x10);
    uint32_t idx = count + 1;
    *(uint64_t*)(dst + 0x10) = *(uint64_t*)(src + (uint64_t)idx * 8 + 0x40);
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Setting

// @f4 0x1400222d0
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate()
{
    BSTArrayHeapAllocator_Allocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Allocate

// @f4 0x1400222e0
namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeFollowerInfo

// @f4 0x140022330
namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeLeaderInfo

// @f4 0x1400224a0
namespace ns_BSTObjectArena_Begin_BSNavmesh {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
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
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_BSNavmesh() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_BSNavmesh() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BSNavmesh

// @f4 0x1400225e0
namespace ns_BSTArray_Clear_BGSProcedureRangeExecState {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureRangeExecState_WaypointRecordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSProcedureRangeExecState

// @f4 0x140022610
namespace ns_BSTArray_Clear_BGSProcedureRange {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSProcedureRange

// @f4 0x140022640
namespace ns_BSTObjectArena_Clear_BSNavmesh {
// Reference-counted object with a virtual destructor.
class RefObject {
public:
    virtual ~RefObject() throw();

    volatile long refCount;
};

struct DequeEntry {
    RefObject* object;

    ~DequeEntry() throw() {
        RefObject* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            delete o;
    }
};

struct DequeBlock {
    DequeEntry entries[32];
    DequeBlock* next;
};

// Paged deque of entries (blocks of 32, spare blocks kept for reuse).
struct BlockDeque {
    typedef DequeBlock Block;

    void* allocator;
    Block* firstBlock;          // 0x08
    Block** lastLink;           // 0x10
    Block* lastBlock;           // 0x18
    Block* spareBlocks;         // 0x20
    DequeEntry* back; // 0x28
    DequeEntry* front;// 0x30
    uint32_t count;             // 0x38

    void BSTObjectArenaScrapAlloc_Deallocate(Block* block) throw();
    void BSTObjectArena_Clear_BSNavmesh(bool release);
};

void BlockDeque::BSTObjectArena_Clear_BSNavmesh(bool release) {
    while (count != 0) {
        front->~DequeEntry();
        Block* first = firstBlock;
        ++front;
        if (front >= first->entries + 32) {
            Block* next = first->next;
            if (first == lastBlock) {
                back = 0;
                front = 0;
                lastLink = &firstBlock;
                lastBlock = 0;
            } else {
                front = next->entries;
            }
            if (release) {
                BSTObjectArenaScrapAlloc_Deallocate(first);
            } else {
                first->next = spareBlocks;
                spareBlocks = firstBlock;
            }
            firstBlock = next;
        }
        --count;
    }

    while (firstBlock != 0) {
        Block* next = firstBlock->next;
        if (firstBlock == lastBlock) {
            back = 0;
            front = 0;
            lastLink = &firstBlock;
            lastBlock = 0;
        } else {
            front = next->entries;
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(firstBlock);
        } else {
            firstBlock->next = spareBlocks;
            spareBlocks = firstBlock;
        }
        firstBlock = next;
    }

    lastBlock = 0;
    back = 0;
    front = 0;
    lastLink = &firstBlock;
    if (release) {
        while (spareBlocks != 0) {
            Block* next = spareBlocks->next;
            BSTObjectArenaScrapAlloc_Deallocate(spareBlocks);
            spareBlocks = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSNavmesh

// @f4 0x1400227d0
namespace ns_BSTObjectArena_ClearFront_BSNavmesh {
extern "C" {
    void BSTObjectArena_RemoveHeadPage_BSNavmesh(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void BSTObjectArena_ClearFront_BSNavmesh(S* self, uint8_t b)
{
    void* p = *(void**)self->cur;
    if (p) {
        if (_InterlockedDecrement((long*)((char*)p + 8)) == 0) {
            void** vt = *(void***)p;
            ((void(*)(void*, int))vt[0])(p, 1);
        }
    }
    uint64_t limit = self->base + 0x100;
    self->cur += 8;
    if (self->cur >= limit) BSTObjectArena_RemoveHeadPage_BSNavmesh(self, b);
    self->count--;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSNavmesh

// @f4 0x140022830
namespace ns_BSTBTreePolicy_ClearImpl_Setting {
extern "C" {
    void BSTBTreePolicy_ClearNode_Setting(void*, void*, void*, bool);
    void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);
}

struct Node {
    char pad[0x40];
    Node* next;
};

struct S {
    uint32_t f0;
    char pad[4];
    Node* list;
    Node* head;
};

void BSTBTreePolicy_ClearImpl_Setting(S* self, bool flag)
{
    char tmp;
    BSTBTreePolicy_ClearNode_Setting(self, &self->list, &tmp, flag);
    if (flag) {
        Node* p = self->head;
        while (p) {
            Node* cur = p;
            p = p->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    self->f0 = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_Setting

// @f4 0x140022890
namespace ns_SettingCollection_Setting_Close {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Close, slot 6.
extern "C" bool SettingCollection_Setting_Close(SettingCollection<Setting>*)
{
    return true;
}
}   // namespace ns_SettingCollection_Setting_Close

// @f4 0x1400228a0
namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureRangeExecState {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BGSProcedureRangeExecState()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureRangeExecState

// @f4 0x1400228b0
namespace ns_BSTArray_ConstructDefaultItems_Actor {
// src: Fallout 4 1.10.163 disassembly
void InitializeArrayItems(BSTArrayHeapAllocator* allocator, uint32_t index, uint32_t count)
{
    uint32_t* item = static_cast<uint32_t*>(allocator->data) + index;
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (item)
                *item = 0;
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_Actor

// @f4 0x1400228e0
namespace ns_BSTScatterTableKernel_ConstructEntry_RangeFollowerInfo {
void BSTScatterTableKernel_ConstructEntry_RangeFollowerInfo(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_RangeFollowerInfo

// @f4 0x140022900
namespace ns_BSTScatterTableKernel_ConstructEntry_RangeLeaderInfo {
void BSTScatterTableKernel_ConstructEntry_RangeLeaderInfo(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_RangeLeaderInfo

// @f4 0x1400229c0
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct VolU32 {
    volatile uint32_t v;
};

struct HandleEntry {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object {
    uint8_t pad00[0x20];
    BSHandleRefObject kRefObj;
};

struct BSPointerHandle {
    uint32_t uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32 BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_BSHandleRefObject_operator_assign(void** dst, BSHandleRefObject* obj);
}

__forceinline BSPointerHandle GetHandle(Object* apObject) {
    BSPointerHandle h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x1400229c0
BSPointerHandle __fastcall CreateHandle(Object* apObject) {
    BSPointerHandle outHandle;
    if (apObject) {
        outHandle = GetHandle(apObject);
        if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);

            outHandle = GetHandle(apObject);
            if (outHandle == BSUntypedPointerHandle_21_5_hNull) {
                if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v | age;
                    NiPointer_BSHandleRefObject_operator_assign(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v) {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle

// @f4 0x140022be0
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Deallocate {
void BSTArrayHeapAllocator_Deallocate(void*);

struct Object
{
    uint64_t pad0;
    void* vtable;
};

void BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Deallocate(Object* apObject)
{
    BSTArrayHeapAllocator_Deallocate(apObject->vtable);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Deallocate

// @f4 0x140022bf0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeFollowerInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_RangeFollowerInfo(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeFollowerInfo

// @f4 0x140022c30
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeLeaderInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_RangeLeaderInfo(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeLeaderInfo

// @f4 0x140022c70
namespace ns_BSTBTreePolicy_DeleteNode_Setting {
void BSTObjectArenaHeapAlloc_Deallocate(void* self);

struct Node {
    int f0;
    int count;
    char pad[8];
    Node* head;
    char pad2[0x28];
    void* f40;
    char pad3[0x20];
    int f68;
};

void BSTBTreePolicy_DeleteNode_Setting(Node* self, Node* other, bool flag)
{
    if (flag) {
        BSTObjectArenaHeapAlloc_Deallocate(self);
        self->count -= 4;
    } else {
        Node* old = self->head;
        other->f68 = 0;
        other->f40 = old;
        self->head = other;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_Setting

// @f4 0x140022cb0
namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Destroy

// @f4 0x140022cd0
namespace ns_BSTScatterTableKernel_DestructEntry_RangeFollowerInfo {
void BSTScatterTableKernel_DestructEntry_RangeFollowerInfo(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_RangeFollowerInfo

// @f4 0x140022ce0
namespace ns_BSTScatterTableKernel_DestructEntry_RangeLeaderInfo {
void BSTScatterTableKernel_DestructEntry_RangeLeaderInfo(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_RangeLeaderInfo

// @f4 0x140022cf0
namespace ns_BSTArray_DestructItems_MovementMessageUpdateRequestImmediate {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_MovementMessageUpdateRequestImmediate()
{
}
}   // namespace ns_BSTArray_DestructItems_MovementMessageUpdateRequestImmediate

// @f4 0x140022d00
namespace ns_BSTArray_DestructItems_BGSProcedureRangeExecState {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureRangeExecState()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSProcedureRangeExecState

// @f4 0x140022d10
namespace ns_BSTArray_DestructItems_BGSProcedureRange {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureRange()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSProcedureRange

// @f4 0x140022d20
namespace ns_NiPoint3_Dot {
struct Vec3
{
    float x, y, z;
    float NiPoint3_Dot(const Vec3* o) const;
    float Dot(const Vec3& o) const { return y * o.y + x * o.x + z * o.z; }
    float DotR(const Vec3& o) const { return o.y * y + o.x * x + o.z * z; }
};

float Vec3::NiPoint3_Dot(const Vec3* o) const
{
    return Dot(*o);
}
}   // namespace ns_NiPoint3_Dot

// @f4 0x140022d50
namespace ns_NiPoint3A_Dot {
struct Vec4
{
    float x;
    float y;
    float z;
    float w;
    float NiPoint3A_Dot(Vec4* b);
};

float Vec4::NiPoint3A_Dot(Vec4* b)
{
    __m128 t = _mm_mul_ps(_mm_load_ps((float*)this), _mm_load_ps((float*)b));
    __m128 u = _mm_shuffle_ps(t, t, 0x99);
    t = _mm_add_ss(t, u);
    u = _mm_shuffle_ps(u, u, 0x55);
    t = _mm_add_ss(t, u);
    return _mm_cvtss_f32(t);
}
}   // namespace ns_NiPoint3A_Dot

// @f4 0x140022d70
namespace ns_BSTHashMapBase_End_RangeFollowerInfo {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0xc];
    uint32_t index;
    uint8_t unknown010[0x18];
    Item* unknown028;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTHashMapBase_End_RangeFollowerInfo(Object* object, OutputRange* result)
{
    if (object->unknown028 != nullptr)
    {
        Item* item = &object->unknown028[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace ns_BSTHashMapBase_End_RangeFollowerInfo

// @f4 0x140022da0
namespace ns_BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange {
void** BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace ns_BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange

// @f4 0x140022dd0
namespace ns_BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange_2 {
void** BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange_2(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace ns_BSTHashMapBase_End_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange_2

// @f4 0x140022e00
namespace ns_BSTObjectArena_End_BSNavmesh {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End_BSNavmesh() const;
};

Position PagedBuffer::BSTObjectArena_End_BSNavmesh() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_End_BSNavmesh

// @f4 0x140022e40
namespace ns_BSTScatterTableBase_EndImpl_RangeFollowerInfo {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* unknown020;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTScatterTableBase_EndImpl_RangeFollowerInfo(Object* object, OutputRange* result)
{
    if (object->unknown020 != nullptr)
    {
        Item* item = &object->unknown020[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_RangeFollowerInfo

// @f4 0x140022e70
namespace ns_BSTScatterTableBase_EndImpl_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange {
// src: PDB 1.10.155
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage> >,8> >::EndImpl

struct BSTScatterTableEntry_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char data[0x18];
};

struct BSTScatterTableIterator_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pCurr; // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pEnd;  // src: PDB 1.10.155
};

struct BSTScatterTableBase_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char pad0[4];
    unsigned int uiSize;                                      // src: PDB 1.10.155
    char pad8[0x18];
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable; // src: PDB 1.10.155
};

BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* BSTScatterTableBase_EndImpl_RangeLeaderInfo(
    BSTScatterTableBase_ActorHandle_RangeLeaderInfo* aThis,
    BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* result)
{
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable = aThis->pTable;
    if (pTable != nullptr) {
        BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* end = &pTable[aThis->uiSize];
        result->pCurr = end;
        result->pEnd = end;
    } else {
        result->pCurr = nullptr;
        result->pEnd = nullptr;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange

// @f4 0x140022ea0
namespace ns_BSTScatterTableBase_EndImpl_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange_2 {
void** FUN_00000000(const uint8_t* self, void** result)
{
    typedef uint64_t Item[3];
    Item* items = *reinterpret_cast<Item* const*>(self + 0x20);
    if (items) {
        const uint32_t index = *reinterpret_cast<const uint32_t*>(self + 4);
        Item* end = items + index;
        result[0] = end;
        result[1] = end;
    } else {
        result[0] = nullptr;
        result[1] = nullptr;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSPointerHandle_Actor_BSUntypedPointerHandle_BGSProcedureRange_2

// @f4 0x140022ed0
namespace ns_BSNavmeshRaycast_FindExitEdge {
extern "C" int BSNavmesh_FindExitEdge(void* a, uint16_t b, void* c, void* d, void* e);

struct S {
    void* p0;
    uint16_t f8;
    char pad[6];
    int f10;
    char pad2[8];
};

bool BSNavmeshRaycast_FindExitEdge(void* unused, S* s, void* arg3, void* arg4)
{
    int r = BSNavmesh_FindExitEdge(s->p0, s->f8, arg3, arg4, (char*)s + 0x18);
    s->f10 = r;
    return r != -1;
}
}   // namespace ns_BSNavmeshRaycast_FindExitEdge

// @f4 0x140022f10
namespace ns_MovementParameters_GetAcceleration {
// MovementParameters_GetAcceleration: float getter at offset 0x20.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00; void* f08; void* f10; void* f18;
    float value;
};
float MovementParameters_GetAcceleration(Self* self) { return self->value; }
}   // namespace ns_MovementParameters_GetAcceleration

// @f4 0x140022f20
namespace ns_BGSProcedureRange_GetAllowPreferredSpeed {
// Always false (a trivial override).
bool BGSProcedureRange_GetAllowPreferredSpeed()
{
    return false;
}
}   // namespace ns_BGSProcedureRange_GetAllowPreferredSpeed

// @f4 0x140022f30
namespace ns_MovementParameters_GetAngleAcceleration {
class MovementParameters;

float MovementParameters_GetAngleAcceleration(const MovementParameters* parameters)
{
    const char* fields = reinterpret_cast<const char*>(parameters);
    return *reinterpret_cast<const float*>(fields + 0x28);
}
}   // namespace ns_MovementParameters_GetAngleAcceleration

// @f4 0x140022f40
namespace ns_BSTHashMapBase_GetAt_Actor_RangeFollowerInfo_BSTScatterTableHeapAllocator {
struct Node
{
    uint32_t value;
    uint8_t unknown004[4];
    uint64_t next;
};

void BSTHashMapBase_GetAt_Actor_RangeFollowerInfo_BSTScatterTableHeapAllocator(void* object, Node** node, uint32_t* valueOut, uint64_t* nextOut)
{
    if (*node != nullptr)
    {
        *valueOut = (*node)->value;
        uint64_t next = (*node)->next;
        *nextOut = next;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_RangeFollowerInfo_BSTScatterTableHeapAllocator

// @f4 0x140022f60
namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeFollowerInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(void*);

void BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeFollowerInfo(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeFollowerInfo

// @f4 0x140022f70
namespace ns_BSTHashMapBase_GetAt_Actor_RangeLeaderInfo_BSTScatterTableHeapAllocator {
struct KeyValueNode {
    uint32_t key;
    void* value;
};
// src: reasoned — copies the current optional node's key and value.
void ReadOptionalKeyValue(void* context, KeyValueNode** node, uint32_t* key, void** value)
{
    (void)context;
    if (*node) {
        *key = (*node)->key;
        *value = (*node)->value;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_RangeLeaderInfo_BSTScatterTableHeapAllocator

// @f4 0x140022f90
namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeLeaderInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RangeLeaderInfo(void*);

void BSTHashMapBase_GetAt_RangeLeaderInfo(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RangeLeaderInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSPointerHandle_Actor_RangeLeaderInfo

// @f4 0x140022fa0
namespace ns_BSTHashMapBase_GetAt_Setting {
extern "C" bool BSTBTreePolicy_Search_Setting(void* a, void* b, void* c);

struct Holder {
    char pad[0x10];
    void* ptr;
};

bool BSTHashMapBase_GetAt_Setting(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search_Setting(p, arg2, &local);
    return false;
}
}   // namespace ns_BSTHashMapBase_GetAt_Setting

// @f4 0x140022fd0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3 {
struct HashMapEntry
{
    uint32_t key;
    uint8_t unknown004[0xc];
    HashMapEntry* next;
};

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

HashMapEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(HashMap* map, HashMapEntry* buckets, uint32_t hash, uint32_t* key)
{
    HashMapEntry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &buckets[mask & hash];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3

// @f4 0x140023030
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4 {
struct Form;

struct FormEntry {
    uint32_t formId;
    Form* form;
    FormEntry* next;
};

struct FormTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormEntry* endOfChain;
};

FormEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(const FormTable* table, FormEntry* entries, uint32_t hash,
                        const uint32_t& formId)
{
    FormEntry* result = nullptr;
    if (entries) {
        const size_t bucket = static_cast<size_t>(table->capacity - 1) & hash;
        FormEntry* entry = entries + bucket;
        if (entry && entry->next) {
            const uint32_t wantedId = formId;
            do {
                if (entry->formId == wantedId) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->endOfChain);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4

// @f4 0x140023090
namespace ns_BSTBTreePolicy_GetAtImpl_BSFixedString {
extern "C" bool BSTBTreePolicy_Search_Setting(void* a, void* b, void* c);

struct Holder {
    void* pad;
    void* ptr;
};

bool BSTBTreePolicy_GetAtImpl_BSFixedString(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search_Setting(p, arg2, &local);
    return false;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSFixedString

// @f4 0x1400230e0
namespace ns_BSTScatterTableBase_GetAtImpl_RangeFollowerInfo {
// Looks a 32-bit key up in a scatter table; when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(const uint32_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_RangeFollowerInfo(const uint32_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RangeFollowerInfo

// @f4 0x140023190
namespace ns_BSTScatterTableBase_GetAtImpl_RangeLeaderInfo {
struct LookupEntry
{
    uint32_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
    const LookupEntry* end;
    void* allocator;
    const LookupEntry* entries;

    bool Find(const uint32_t& key, const LookupEntry*& result) const;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

__forceinline bool LookupTable::Find(const uint32_t& key, const LookupEntry*& result) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    result = 0;
    if (entries)
    {
        size_t index = size_t(capacity - 1) & hash;
        const LookupEntry* entry = entries + index;
        if (entry && entry->next)
        {
            uint32_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != end);
        }
    }
    return result != 0;
}

bool BSTScatterTableBase_GetAtImpl_RangeLeaderInfo(const LookupTable* table, const uint32_t& key, void*& value)
{
    const LookupEntry* entry;
    bool found = table->Find(key, entry);
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RangeLeaderInfo

// @f4 0x1400232b0
namespace ns_BSNavmesh_GetCenter_ushort {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float x;
    float y;
    float z;
};

class BSNavmeshTriangle
{
public:
    uint16_t usVertex[3];       // 0x00
    char pad06[0x18 - 0x06];
};

class BSNavmesh
{
public:
    NiPoint3 GetCenter(uint16_t ausTriangle) const;

    virtual ~BSNavmesh();
    char pad10[0x10 - 0x08];
    NiPoint3* Vertices;                 // 0x10
    char pad18[0x28 - 0x18];
    BSNavmeshTriangle* Triangles;       // 0x28
};

extern const float real_3eaaaa9f;      // 1/3

// src: PC_PDB_2019 0x1400232b0
NiPoint3 BSNavmesh::GetCenter(uint16_t ausTriangle) const
{
    const BSNavmeshTriangle& tri = Triangles[ausTriangle];
    const NiPoint3& a = Vertices[tri.usVertex[0]];
    const NiPoint3& b = Vertices[tri.usVertex[1]];
    const NiPoint3& c = Vertices[tri.usVertex[2]];
    return NiPoint3((b.x + a.x + c.x) * real_3eaaaa9f, (b.y + a.y + c.y) * real_3eaaaa9f, (b.z + a.z + c.z) * real_3eaaaa9f);
}
}   // namespace ns_BSNavmesh_GetCenter_ushort

// @f4 0x140023350
namespace ns_MovementParameters_GetClassType {
extern uint32_t MovementParameters_GetClassType_icrc;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t MovementParameters_GetClassType()
{
    if (MovementParameters_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParameters_GetClassType_icrc, "MovementParameters", 0, 0);
    }
    return MovementParameters_GetClassType_icrc;
}
}   // namespace ns_MovementParameters_GetClassType

// @f4 0x1400233e0
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetCurrentHandle {
extern "C" uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[][4];

uint32_t* FUN_Unknown(uint32_t* out, const void* object)
{
    *out = 0;
    if (object) {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(
            static_cast<const uint8_t*>(object) + 0x28);
        const uint8_t shifted = static_cast<uint8_t>(flags >> 10);
        if (shifted & 1) {
            const uint32_t index = flags >> 11;
            *out = (BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index][0] & 0x03E00000u) | index;
        }
    }
    return out;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetCurrentHandle

// @f4 0x140023420
namespace ns_MovementParameters_GetDeceleration {
// MovementParameters_GetDeceleration: float getter at offset 0x24.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00; void* f08; void* f10; void* f18;
    int   f20;
    float value;
};
float MovementParameters_GetDeceleration(Self* self) { return self->value; }
}   // namespace ns_MovementParameters_GetDeceleration

// @f4 0x140023430
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataInt {
extern uint8_t kPackageDataIntTypeName[];

// Returns the address of a static object.
void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataInt()
{
    return kPackageDataIntTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataInt

// @f4 0x140023440
namespace ns_TESForm_GetDeleted {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetDeleted(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetDeleted

// @f4 0x140023450
namespace ns_BSPathingRequest_GetDestination {
struct Object
{
    uint8_t unk00[0x58];
    uint8_t value; // 0x58
};

// Returns the address of the member at offset 0x58.
uint8_t* BSPathingRequest_GetDestination(Object* object)
{
    return &object->value;
}
}   // namespace ns_BSPathingRequest_GetDestination

// @f4 0x140023460
namespace ns_TESForm_GetDisabled {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};

unsigned char TESForm_GetDisabled(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 11);
    return static_cast<unsigned char>(bits & 1ULL);
}
}   // namespace ns_TESForm_GetDisabled

// @f4 0x140023470
namespace ns_TESForm_GetDisabledOrDeleted {
class TESFileArray;
bool TESForm_GetDisabledOrDeleted(const TESForm* form)
{
    const uint8_t disabled = static_cast<uint8_t>(form->iFormFlags >> 11);
    const uint8_t deleted = static_cast<uint8_t>(form->iFormFlags >> 5);
    return (disabled & 1) || (deleted & 1);
}
}   // namespace ns_TESForm_GetDisabledOrDeleted

// @f4 0x140023490
namespace ns_BSPathingSolution_GetFirstNode_BGSProcedureRange {
// BSPathingSolution_GetFirstNode_BGSProcedureRange: small accessor; the real name is unknown (Q9).
// The object stores an entries pointer at +0x90 and a 32-bit count/flag at +0xA0.
// The accessor yields the pointer only when that count/flag is non-zero.
struct EntryHolder {
    uint8_t preceding[0x90];   // +0x00: earlier fields, not used here
    void* entries;             // +0x90
    uint64_t gap;              // +0x98: intervening field
    uint32_t count;            // +0xA0
};

void* BSPathingSolution_GetFirstNode_BGSProcedureRange(EntryHolder* self)
{
    if (self->count == 0)
        return nullptr;
    return self->entries;
}
}   // namespace ns_BSPathingSolution_GetFirstNode_BGSProcedureRange

// @f4 0x1400234b0
namespace ns_Actor_GetFlag {
// The object holding the bit field tested here.  src: reasoned name
struct FlagHolder {
    char pad000[0x43c];
    uint32_t bits;  // +0x43c
};

// Tells whether the given bit of the holder's field is set.  src: reasoned name
bool IsBitSet(FlagHolder* self, uint32_t bit)
{
    if (self->bits & (1u << bit))
        return true;

    return false;
}
}   // namespace ns_Actor_GetFlag

// @f4 0x1400234c0
namespace ns_TESForm_GetFormID {
// Object read by this accessor: the word of interest sits at 0x14.
struct Source14
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

uint32_t TESForm_GetFormID(Source14* self)
{
    return self->unk14;
}
}   // namespace ns_TESForm_GetFormID

// @f4 0x1400234d0
namespace ns_CFilter_GetGroup {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int CFilter_GetGroup(UnkObject* self) {
    return self->unk02;
}
}   // namespace ns_CFilter_GetGroup

// @f4 0x1400234e0
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle {
extern "C" int BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* self);

struct Arg {
    char pad[0x28];
    int flags;
};

int* BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle(int* out, Arg* arg)
{
    if (arg && (arg->flags & 0x3ff) == 0) {
        *out = BSUntypedPointerHandle_21_5_hNull;
        return out;
    }
    BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(out);
    return out;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetHandle

// @f4 0x140023560
namespace ns_MovementParameters_GetMaxSpeed {
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float GetMaxSpeed();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    float unk1C;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::GetMaxSpeed() {
    return unk1C;
}
}   // namespace ns_MovementParameters_GetMaxSpeed

// @f4 0x140023570
namespace ns_IMovementState_GetMovementSpeed {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void IMovementState_GetMovementSpeed(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace ns_IMovementState_GetMovementSpeed

// @f4 0x140023580
namespace ns_BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeFollowerInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo

// @f4 0x1400235e0
namespace ns_BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeLeaderInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo

// @f4 0x1400236c0
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes {
// One 24-byte entry of a static table; its first byte is a flag.
struct TableEntry {
    uint8_t flag;
    uint8_t unk01[7];
    void* unk08;
    void* unk10;
};

extern TableEntry kProcedureRangeParamTypes_0_bRequired[];

struct TableOwner {
    uint8_t BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes(uint32_t index);
};

// Returns the flag of a table entry.
uint8_t TableOwner::BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes(uint32_t index)
{
    return kProcedureRangeParamTypes_0_bRequired[index].flag;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureRangeParamTypes

// @f4 0x1400236e0
namespace ns_IMovementState_GetPathingLocation {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void IMovementState_GetPathingLocation(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace ns_IMovementState_GetPathingLocation

// @f4 0x1400236f0
namespace ns_BSTSmartPointer_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_GetPtr {
// Object read by this accessor: the pointer it holds sits at 0.
struct Source00
{
    void* unk00;
};

void* BSTSmartPointer_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_GetPtr(Source00* self)
{
    return self->unk00;
}
}   // namespace ns_BSTSmartPointer_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_GetPtr

// @f4 0x140023700
namespace ns_BSTSmartPointer_GetPtr_BSPathingSolution {
// Object read by this accessor: the pointer it holds sits at 0.
struct RawHolder
{
    void* unk00;
};

void* BSTSmartPointer_GetPtr_BSPathingSolution(RawHolder* self)
{
    return self->unk00;
}
}   // namespace ns_BSTSmartPointer_GetPtr_BSPathingSolution

// @f4 0x140023710
namespace ns_GetPtr_IMovementParameters {
// Object read by this accessor: the pointer it holds sits at 0.
struct PointerField
{
    void* unk00;
};

void* GetPtr_IMovementParameters(PointerField* self)
{
    return self->unk00;
}
}   // namespace ns_GetPtr_IMovementParameters

// @f4 0x140023720
namespace ns_MovementParameters_GetRotationSpeedMult {
struct Value
{
    uint32_t elements[3];
};

struct Source
{
    char prefix[16];
    Value value;
};

void MovementParameters_GetRotationSpeedMult(const Source* source, Value* destination)
{
    *destination = source->value;
}
}   // namespace ns_MovementParameters_GetRotationSpeedMult

// @f4 0x140023740
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange {
// src: PC_PDB_2019 0x140023740

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Owns the slot table BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<Actor*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange

// @f4 0x140023870
namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2 {
struct TESForm {
    virtual ~TESForm();
    uint8_t baseFormBytes[0x18];
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndHandle;

    void IncRefCount() {
        _InterlockedIncrement(&refCountAndHandle);
    }

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t GetHandleEntryIndex() const {
        return static_cast<uint32_t>(refCountAndHandle) >> 11;
    }
};

struct TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct HandleEntry {
    uint32_t flags;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T>
class NiPointer {
public:
    T* ptr;

    void Reset() {
        T* old = ptr;
        if (old) {
            ptr = nullptr;
            old->DecRefCount();
        }
    }

    NiPointer& operator=(T* rhs) {
        if (ptr != rhs) {
            T* old = ptr;
            if (rhs) {
                rhs->IncRefCount();
            }
            ptr = rhs;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
};

struct ObjectRefHandle {
    uint32_t value;

    // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer  // src: reasoned
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(NiPointer<TESObjectREFR>& outRef) const;
};

bool ObjectRefHandle::BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(NiPointer<TESObjectREFR>& outRef) const {
    uint32_t raw = value;
    if (raw != 0) {
        uint32_t index = raw & 0x1FFFFFu;
        uint32_t age = raw & 0x03E00000u;
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        outRef = static_cast<TESObjectREFR*>(entry.object);

        uint32_t flags = entry.flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x03E00000u) != age ||
            outRef.ptr->GetHandleEntryIndex() != index) {
            outRef.Reset();
        }
    } else {
        outRef = nullptr;
    }
    return outRef.ptr != nullptr;
}
}   // namespace ns_BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2

// @f4 0x140023a30
namespace ns_MovementParameters_GetType {
extern int MovementParameters_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementParameters_GetType()
{
    if (MovementParameters_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementParameters_GetClassType_icrc, "MovementParameters", 0, 0);
    }
    return MovementParameters_GetClassType_icrc;
}
}   // namespace ns_MovementParameters_GetType

// @f4 0x140023a70
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName {
// Static data object of the package data type check.
extern uint8_t kPackageDataIntTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataInt>, virtual slot 1)
struct LocalBGSPackageDataTypeCheck {
    void* BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName();
};

// Returns the address of the static type data.
void* LocalBGSPackageDataTypeCheck::BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName()
{
    return kPackageDataIntTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_GetTypeName

// @f4 0x140023a80
namespace ns_BSNavmeshTriangle_GetVert {
unsigned short BSNavmeshTriangle_GetVert(const unsigned short* values, unsigned int index)
{
    return values[index];
}
}   // namespace ns_BSNavmeshTriangle_GetVert

// @f4 0x140023a90
namespace ns_BSNavmesh_GetVertex {
// Private stand-in (Q5 debt): owner of triple-int records behind a header.
struct TriplesOwner {
    char pad0000[0x10];
    int (*records)[3];           // 0x10
};

// Addresses the record at the given index.
int* BSNavmesh_GetVertex(TriplesOwner* self, unsigned short index)
{
    return &self->records[index][0];
}
}   // namespace ns_BSNavmesh_GetVertex

// @f4 0x140023aa0
namespace ns_Main_GetWorldSceneGraph {
// Global pointer this accessor returns.
extern void* Main_spWorldRoot;

// Returns the global pointer.
void* Main_GetWorldSceneGraph()
{
    return Main_spWorldRoot;
}
}   // namespace ns_Main_GetWorldSceneGraph

// @f4 0x140023ab0
namespace ns_BSTBTreePolicy_HandleUnderflow_Setting {
struct Setting;

struct SettingTreeEntry {
    const char *name;
    Setting *setting;
};

struct SettingTreeNode {
    SettingTreeEntry entries[4];
    SettingTreeNode *branches[5];
    unsigned count;

    void copy(unsigned dest, const SettingTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct SettingTree {
    SettingTreeNode *root;
    void *storage;
    SettingTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the setting collection tree.
    void RestoreUnderflow(SettingTreeNode *parent, SettingTreeNode *node, unsigned &underflow, unsigned index);
};

void SettingTree::RestoreUnderflow(SettingTreeNode *parent, SettingTreeNode *node,
                                  unsigned &underflow, unsigned index) {
    if (index < parent->count) {
        SettingTreeNode *right = parent->branches[index + 1];
        unsigned transfer = (right->count - 1) / 2;
        node->copy(1, parent, index, 1);
        node->branches[2] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(node->entries + 2, (transfer - 1) * sizeof(SettingTreeEntry),
                         right->entries, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(node->branches + 3, (transfer - 1) * sizeof(SettingTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            parent->copy(index, right, transfer - 1, 1);
            right->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(SettingTreeEntry),
                         right->entries + transfer, remain * sizeof(SettingTreeEntry));
                memmove_s(right->branches + 1, remain * sizeof(SettingTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(SettingTreeNode *));
            }
            right->count = remain;
            node->count = transfer + 1;
            underflow = 0;
        } else {
            unsigned count = parent->count - 1;
            node->copy(2, right, 0, 2);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - index) {
                memmove_s(parent->entries + index, (count - index) * sizeof(SettingTreeEntry),
                         parent->entries + index + 1, (count - index) * sizeof(SettingTreeEntry));
                memmove_s(parent->branches + 1 + index, (count - index) * sizeof(SettingTreeNode *),
                         parent->branches + 2 + index, (count - index) * sizeof(SettingTreeNode *));
            }
            parent->count = count;
            node->count = 4;
            underflow = count < 2;
        }
    } else {
        --index;
        SettingTreeNode *left = parent->branches[index];
        unsigned count = left->count;
        unsigned transfer = (count - 1) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            node->move(transfer, 0, 1);
            node->copy(transfer - 1, parent, index, 1);
            node->branches[transfer] = node->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(node->entries, (transfer - 1) * sizeof(SettingTreeEntry),
                         left->entries + firstMoved, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(node->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            parent->copy(index, left, remain, 1);
            node->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = node;
            node->count = transfer + 1;
            left->count = remain;
            underflow = 0;
        } else {
            parent->branches[index + 1] = node->branches[0];
            left->copy(2, parent, index, 1);
            left->copy(3, node, 0, 1);
            node->branches[0] = freeNodes;
            node->count = 0;
            freeNodes = node;
            left->count = 4;
            unsigned parentCount = parent->count - 1;
            parent->count = parentCount;
            underflow = parentCount < 2;
        }
    }
}
}   // namespace ns_BSTBTreePolicy_HandleUnderflow_Setting

// @f4 0x140023fe0
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_Actor {
extern "C" int BSCRC32_GenerateCRC_2(int* out, int val, void* arg);

int BSTScatterTableDefaultHashPolicy_Hash_Actor(void* a, int* p)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *p, nullptr);
    return result;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_Actor

// @f4 0x1400240b0
namespace ns_SettingT_GameSettingCollection_InitCollection {
struct MemoryManager;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, int alignment, int flags);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void* GameSettingCollection_ctor(void* memory);
extern void* SettingT_GameSettingCollection_pCollection;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void SettingT_GameSettingCollection_InitCollection() {
    if (SettingT_GameSettingCollection_pCollection == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, 0);
        if (memory != 0) {
            SettingT_GameSettingCollection_pCollection = GameSettingCollection_ctor(memory);
        } else {
            SettingT_GameSettingCollection_pCollection = 0;
        }
    }
}
}   // namespace ns_SettingT_GameSettingCollection_InitCollection

// @f4 0x140024120
namespace ns_SettingT_INISettingCollection_InitCollection {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* SettingT_INISettingCollection_pCollection;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, uint32_t, uint32_t, uint32_t);

class INISettingCollection {
public:
    virtual void anchor() {}
    uint8_t f8;
    char pad9[0x107];
    void* f110;
    void* f118;
    void* f120;
};

void SettingT_INISettingCollection_InitCollection()
{
    if (SettingT_INISettingCollection_pCollection)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    INISettingCollection* p = (INISettingCollection*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x128, 0, 0);
    if (p) {
        p->f110 = nullptr;
        p->f8 = 0;
        p->f118 = nullptr;
        p->f120 = nullptr;
        p->INISettingCollection::INISettingCollection();
        SettingT_INISettingCollection_pCollection = p;
    } else {
        SettingT_INISettingCollection_pCollection = nullptr;
    }
}
}   // namespace ns_SettingT_INISettingCollection_InitCollection

// @f4 0x1400242c0
namespace ns_BSPathingSolution_InsertPathingNode {
extern "C" uint8_t BSTArray_BSPathingNode_BSTArrayHeapAllocator_Insert(void* p);
uint32_t BSPathingSolution_InsertPathingNode(void* self)
{
    return (uint32_t)BSTArray_BSPathingNode_BSTArrayHeapAllocator_Insert((char*)self + 0x90);
}
}   // namespace ns_BSPathingSolution_InsertPathingNode

// @f4 0x1400242e0
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_InsertUninitialized {
extern "C" uint32_t BSTArrayBase_InsertUninitialized(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* items,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: BSTArrayHeapAllocator insertion wrapper
uint32_t InsertUninitialized72(BSTArrayHeapAllocator* allocator, uint32_t index)
{
    const uint32_t capacity = allocator->capacity;
    void* const items = allocator->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    return BSTArrayBase_InsertUninitialized(
        reinterpret_cast<BSTArrayBase*>(allocator + 1),
        functor, items, capacity, index, 0x48);
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140024370
namespace ns_Actor_IsOnMount {
struct ExtraData;
struct ExtraDataRecords
{
    ExtraData* first;
    ExtraData** tailLink;
    const uint8_t* typeBits;
};

struct ExtraDataReadLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataList
{
    void* dispatch;
    ExtraDataRecords records;
    ExtraDataReadLock lock;
};

void BSReadWriteLock_LockForRead(ExtraDataReadLock* lock);
void BSReadWriteLock_UnlockRead(ExtraDataReadLock* lock);
bool BaseExtraList_HasExtra(const ExtraDataRecords* records, uint8_t type);

struct ExtraDataReadScope
{
    ExtraDataReadLock* lock;

    void Enter(ExtraDataReadLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Actor
{
    std::aligned_storage<0x100, 8>::type referenceState;
    ExtraDataList* extraData;
    std::aligned_storage<0x334, 4>::type actorState;
    uint32_t flags;

    bool SkipExtraDataCheck() const { return (flags >> 1) & 1; }
};

bool Actor_IsOnMount(const Actor* actor)
{
    if (!actor->SkipExtraDataCheck())
    {
        ExtraDataList* extraData = actor->extraData;
        ExtraDataReadScope scope;
        scope.Enter(reinterpret_cast<ExtraDataReadLock*>(
            reinterpret_cast<uintptr_t>(extraData) + offsetof(ExtraDataList, lock)));
        const bool present = BaseExtraList_HasExtra(&extraData->records, 0xa9);
        scope.Leave();
        if (present)
            return true;
    }
    return false;
}
}   // namespace ns_Actor_IsOnMount

// @f4 0x1400243e0
namespace ns_Actor_IsSneaking {
struct ActorState
{
    const void* vtable;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

struct Actor
{
    uint8_t actorHeader[0x128];
    ActorState state;
};

bool ActorState_DoGetMoveModeBits(const ActorState* state, uint16_t mask);
bool PowerArmor_QActorInPowerArmor(Actor* actor);
bool Actor_IsOnMount(Actor* actor);

bool Actor_IsSneaking(Actor* actor)
{
    if ((actor->state.actionFlags & 0x3800) == 0x800 &&
        (!ActorState_DoGetMoveModeBits(&actor->state, 0x400) || PowerArmor_QActorInPowerArmor(actor)) &&
        !Actor_IsOnMount(actor))
    {
        return true;
    }
    return false;
}
}   // namespace ns_Actor_IsSneaking

// @f4 0x1400244d0
namespace ns_BSSpinLock_Lock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
// BSSpinLock::Lock
void BSSpinLock_Lock(BSSpinLock* lock, const char* formal)
{
    unsigned long currentThreadId;

    currentThreadId = GetCurrentThreadId();
    if (lock->owningThread == currentThreadId) {
        _InterlockedIncrement((long*)&lock->lockCount);
    } else {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0) {
            unsigned long sleepMs;
            if (spinCount < 0x2710) {
                ++spinCount;
                sleepMs = 0;
            } else {
                sleepMs = 1;
            }
            Sleep(sleepMs);
        }
        lock->owningThread = (unsigned int)currentThreadId;
        _mm_mfence();
    }
}
}   // namespace ns_BSSpinLock_Lock

// @f4 0x140024550
namespace ns_BSTArray_MoveItems_MovementMessageUpdateRequestImmediate {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace ns_BSTArray_MoveItems_MovementMessageUpdateRequestImmediate

// @f4 0x140024580
namespace ns_BSTArray_MoveItems_Actor {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleActorBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_MoveItems_Actor

// @f4 0x1400246f0
namespace ns_BSTBTreePolicy_MoveToNode_Setting {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

void BSTBTreePolicy_MoveToNode_Setting(void* base, uint32_t dest, void* src, uint32_t srcIdx, uint32_t count)
{
    if (count == 0)
        return;
    uint64_t n1 = (uint64_t)count * 16;
    memcpy_s((char*)base + (uint64_t)dest * 16, n1,
             (char*)src + (uint64_t)srcIdx * 16, n1);
    uint64_t n2 = (uint64_t)count * 8;
    memcpy_s((char*)base + (uint64_t)dest * 8 + 0x48, n2,
             (char*)src + (uint64_t)srcIdx * 8 + 0x48, n2);
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_Setting

// @f4 0x1400247e0
namespace ns_BSTBTreePolicy_NewNode_Setting {
struct PoolEntry
{
    PoolEntry*& NextFree()
    {
        return *reinterpret_cast<PoolEntry**>(reinterpret_cast<uint8_t*>(this) + 0x40);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

struct EntryPool
{
    uint32_t allocationFlags;
    uint32_t allocatedUnits;
    void* blocks;
    PoolEntry* freeList;
};

PoolEntry* BSTObjectArenaHeapAlloc_Allocate(EntryPool* pool, size_t size);

PoolEntry* BSTBTreePolicy_NewNode_Setting(EntryPool* pool)
{
    PoolEntry* entry = pool->freeList;
    if (entry)
    {
        pool->freeList = entry->NextFree();
    }
    else
    {
        entry = BSTObjectArenaHeapAlloc_Allocate(pool, 0x80);
        pool->allocatedUnits += 4;
    }

    entry->NextFree() = 0;
    entry->UsedCount() = 0;
    return entry;
}
}   // namespace ns_BSTBTreePolicy_NewNode_Setting

// @f4 0x140024890
namespace ns_SettingCollection_Setting_Open_BGSProcedureRange {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Open, slot 5.
extern "C" bool SettingCollection_Setting_Open_BGSProcedureRange(SettingCollection<Setting>*, bool /* write */)
{
    return false;
}
}   // namespace ns_SettingCollection_Setting_Open_BGSProcedureRange

// @f4 0x1400248a0
namespace ns_BSTObjectArena_PageEnd_BSNavmesh {
struct Owner {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEnd_BSNavmesh();
};

// Returns the address of the member block at offset 0x100.
void* Owner::BSTObjectArena_PageEnd_BSNavmesh()
{
    return unk100;
}
}   // namespace ns_BSTObjectArena_PageEnd_BSNavmesh

// @f4 0x1400248b0
namespace ns_BSTObjectArena_PageEndT_BSNavmesh {
struct Owner {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEndT_BSNavmesh();
};

// Returns the address of the member block at offset 0x100.
void* Owner::BSTObjectArena_PageEndT_BSNavmesh()
{
    return unk100;
}
}   // namespace ns_BSTObjectArena_PageEndT_BSNavmesh

// @f4 0x1400248c0
namespace ns_BSTArray_QAllocSize_BGSProcedureRangeExecState {
// A read-only word at offset 8.
struct DwordAt08
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t BSTArray_QAllocSize_BGSProcedureRangeExecState(DwordAt08* self)
{
    return self->unk08;
}
}   // namespace ns_BSTArray_QAllocSize_BGSProcedureRangeExecState

// @f4 0x1400248d0
namespace ns_BSTArrayHeapAllocator_QAllocSize {
// A read-only word at offset 8 (distinct from the DwordAt08 type already in this unit).
struct DwordAt08B
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t BSTArrayHeapAllocator_QAllocSize(DwordAt08B* self)
{
    return self->unk08;
}
}   // namespace ns_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1400248e0
namespace ns_TESRace_QAngleTolerance {
struct Obj {
    char m_pad_0x0[0x1d4];
    float m_value;
};

float TESRace_QAngleTolerance(Obj* self) { return self->m_value; }
}   // namespace ns_TESRace_QAngleTolerance

// @f4 0x1400248f0
namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureRange {
// The object this reads from; only the pointer it returns is known.
struct SlotObject
{
    void* unk00;
};

void* BSTArrayHeapAllocator_QBuffer_BGSProcedureRange(SlotObject* self)
{
    return self->unk00;
}
}   // namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureRange

// @f4 0x140024900
namespace ns_SettingT_GameSettingCollection_QCollection {
extern void* SettingT_GameSettingCollection_pCollection;
void SettingT_GameSettingCollection_InitCollection();

void* SettingT_GameSettingCollection_QCollection()
{
    SettingT_GameSettingCollection_InitCollection();
    return SettingT_GameSettingCollection_pCollection;
}
}   // namespace ns_SettingT_GameSettingCollection_QCollection

// @f4 0x140024920
namespace ns_SettingT_INISettingCollection_QCollection {
extern void* SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();

void* SettingT_INISettingCollection_QCollection()
{
    SettingT_INISettingCollection_InitCollection();
    return SettingT_INISettingCollection_pCollection;
}
}   // namespace ns_SettingT_INISettingCollection_QCollection

// @f4 0x1400249a0
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureRangeParamTypes {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo kProcedureRangeParamTypes_2[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName_kProcedureRangeParamTypes(const void* object, uint32_t index)
{
    return kProcedureRangeParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureRangeParamTypes

// @f4 0x1400249c0
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureRangeParamTypes {
extern void* kProcedureRangeParamTypes_0_pTypeCheck[1];

void* BGSProcedureTyped_QExpectedParamType_kProcedureRangeParamTypes(void* self, uint32_t idx)
{
    return kProcedureRangeParamTypes_0_pTypeCheck[(uint64_t)idx * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureRangeParamTypes

// @f4 0x1400249e0
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes {
struct ProcedureParameterType
{
    virtual ~ProcedureParameterType();
    virtual const void* GetTypeInfo() const;
};

struct ProcedureParameterInfo
{
    const ProcedureParameterType* type;
    const char* name;
    const void* defaultValue;
};

extern const ProcedureParameterInfo kProcedureRangeParamTypes_0_pTypeCheck[];

struct RangeProcedure
{
    const void* BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes(uint32_t parameterIndex) const;
};

const void* RangeProcedure::BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes(uint32_t parameterIndex) const
{
    return kProcedureRangeParamTypes_0_pTypeCheck[parameterIndex].type->GetTypeInfo();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureRangeParamTypes

// @f4 0x140024a00
namespace ns_TESObjectREFR_QExtra_BGSProcedureRange {
struct Owner {
    uint8_t unk000[0x100];
    void* unk100;

    void* TESObjectREFR_QExtra_BGSProcedureRange();
};

// Returns the pointer stored at offset 0x100.
void* Owner::TESObjectREFR_QExtra_BGSProcedureRange()
{
    return unk100;
}
}   // namespace ns_TESObjectREFR_QExtra_BGSProcedureRange

// @f4 0x140024a10
namespace ns_BSPathingRequest_QGoal {
struct Object
{
    uint8_t unk00[0x48];
    uint8_t value; // 0x48
};

// Returns the address of the member at offset 0x48.
uint8_t* BSPathingRequest_QGoal(Object* object)
{
    return &object->value;
}
}   // namespace ns_BSPathingRequest_QGoal

// @f4 0x140024a20
namespace ns_BSTSingletonExplicit_BSPathing_QInstance {
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// Returns the pointer stored in the global BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS.
void* BSTSingletonExplicit_BSPathing_QInstance()
{
    return BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
}
}   // namespace ns_BSTSingletonExplicit_BSPathing_QInstance

// @f4 0x140024a30
namespace ns_BSTSingletonSDM_QInstance_BGSRangeFormationsSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton.
void* BSTSingletonSDM_QInstance_BGSRangeFormationsSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BGSRangeFormationsSingleton

// @f4 0x140024a40
namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_MenuTopicManager.
void* BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
}
}   // namespace ns_BSTSingletonSDM_MenuTopicManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140024a50
namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_PlayerCamera.
void* BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}
}   // namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140024a60
namespace ns_BSTSingletonSDMBase_QInstance_BGSRangeFormationsSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton.
void* BSTSingletonSDMBase_QInstance_BGSRangeFormationsSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSRangeFormationsSingleton

// @f4 0x140024a70
namespace ns_BSTSingletonSDMBase_QInstance_MenuTopicManager {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_MenuTopicManager.
void* BSTSingletonSDMBase_QInstance_MenuTopicManager()
{
    return BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_MenuTopicManager

// @f4 0x140024a80
namespace ns_BSTSingletonSDMBase_QInstance_PlayerCamera {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Returns the pointer stored in the global BSTSingletonSDMBase_pinstanceS_PlayerCamera.
void* BSTSingletonSDMBase_QInstance_PlayerCamera()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_PlayerCamera

// @f4 0x140024a90
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSRangeFormationsSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton.
void** BSTSingletonSDMBase_QInstancePtr_BGSRangeFormationsSingleton()
{
    return &BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSRangeFormationsSingleton

// @f4 0x140024aa0
namespace ns_BSTSingletonSDMBase_QInstancePtr_MenuTopicManager {
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_MenuTopicManager.
void** BSTSingletonSDMBase_QInstancePtr_MenuTopicManager()
{
    return &BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_MenuTopicManager

// @f4 0x140024ab0
namespace ns_BSTSingletonSDMBase_QInstancePtr_PlayerCamera {
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Returns the address of the global slot BSTSingletonSDMBase_pinstanceS_PlayerCamera.
void** BSTSingletonSDMBase_QInstancePtr_PlayerCamera()
{
    return &BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_PlayerCamera

// @f4 0x140024ac0
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_QInstanceS {
class BGSPackageDataInt {};
template <class A, class B>
class BGSPackageDataTypeCheck {
public:
    virtual void anchor() {}
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
extern char atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
void atexit_atonexit(void*);

void* BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_QInstanceS()
{
    uint32_t f = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
    if ((f & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt = f | 1;
        BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> tmp;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt = *(void**)&tmp;
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_QInstanceS

// @f4 0x140024ce0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QType

// @f4 0x140024cf0
namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType {
extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureRangeExecState
{
public:
    const void* BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType() const;
};

const void* BGSProcedureRangeExecState::BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType() const
{
    return &BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QType

// @f4 0x140024d00
namespace ns_BGSPackageDataBasicTemplate_QTypeS_int {
extern void* kPackageDataIntTypeName;

// Returns the address of the global slot kPackageDataIntTypeName.
void** BGSPackageDataBasicTemplate_QTypeS_int()
{
    return &kPackageDataIntTypeName;
}
}   // namespace ns_BGSPackageDataBasicTemplate_QTypeS_int

// @f4 0x140024d10
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QTypeS {
extern void* BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;

// Returns the address of the global slot BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes.
void** BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureRangeParamTypes_QTypeS

// @f4 0x140024d20
namespace ns_HandleDetail_AsKeyStorage_QValue_RangeFollowerInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue_RangeFollowerInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_RangeFollowerInfo

// @f4 0x140024d30
namespace ns_HandleDetail_AsKeyStorage_QValue_RangeLeaderInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue_RangeLeaderInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_RangeLeaderInfo

// @f4 0x140024d40
namespace ns_BSTScatterTableEntry_QValue_RangeFollowerInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_RangeFollowerInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_RangeFollowerInfo

// @f4 0x140024d50
namespace ns_BSTScatterTableEntry_QValue_RangeLeaderInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_RangeLeaderInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_RangeLeaderInfo

// @f4 0x140024d60
namespace ns_SettingCollectionMap_Entry_QValue {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t SettingCollectionMap_Entry_QValue(const Object* object)
{
    return object->value;
}
}   // namespace ns_SettingCollectionMap_Entry_QValue

// @f4 0x140024d70
namespace ns_BSNavmesh_QWaypoints {
// Returns the address of the member that starts 0x1F0 bytes into the object.
void* BSNavmesh_QWaypoints(uint8_t* object)
{
    return object + 0x1F0;
}
}   // namespace ns_BSNavmesh_QWaypoints

// @f4 0x140024d80
namespace ns_BSTSingletonExplicit_BSPathing_QinstancePtr {
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// Returns the address of the global slot BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS.
void** BSTSingletonExplicit_BSPathing_QinstancePtr()
{
    return &BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
}
}   // namespace ns_BSTSingletonExplicit_BSPathing_QinstancePtr

// @f4 0x140024d90
namespace ns_RandomFloatTwoPi {
namespace BSRandom
{
    float FloatTwoPi();
}

// src: PC_PDB_2019 0x140024d90
float RandomFloatTwoPi()
{
    return BSRandom::FloatTwoPi();
}
}   // namespace ns_RandomFloatTwoPi

// @f4 0x140024da0
namespace ns_BSPathingStream_Trait_float_Read {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void BSPathingStream_Trait_float_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace ns_BSPathingStream_Trait_float_Read

// @f4 0x140024db0
namespace ns_BSPathingStream_Trait_Read_BSPathingRequest {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSPathingStream_Trait_Read_BSPathingRequest(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingRequest

// @f4 0x140024dc0
namespace ns_BSPathingStream_Trait_BSPathingLocation_Read {
void BSPathingLocation_Read(void*, void*);

bool BSPathingStream_Trait_BSPathingLocation_Read(void* a, void* b)
{
    BSPathingLocation_Read(b, a);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLocation_Read

// @f4 0x140024ee0
namespace ns_SettingCollection_Setting_ReadSettings {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool SettingCollection_Setting_ReadSettings(Obj* self) { return self->m_value != 0; }
}   // namespace ns_SettingCollection_Setting_ReadSettings

// @f4 0x140024fa0
namespace ns_SettingCollectionMap_Setting_ReadSettings {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class Collection;

struct Closure
{
    bool* result;
    Collection* owner;
};

struct Node;
void BSTBTreePolicy_IterateNode_lambda_8070c6ed(Node* node, Closure* closure) throw();

class Collection
{
public:
    bool SettingCollectionMap_Setting_ReadSettings();

    char pad00[0x110];
    void* items;                // 0x110
    char pad118[0x128 - 0x118];
    Node* root;       // 0x128
};

bool Collection::SettingCollectionMap_Setting_ReadSettings()
{
    ScopedMemoryContext scope(0x63);
    bool result = items != 0;
    if (result)
    {
        Closure closure = { &result, this };
        if (root)
            BSTBTreePolicy_IterateNode_lambda_8070c6ed(root, &closure);
    }
    return result;
}
}   // namespace ns_SettingCollectionMap_Setting_ReadSettings

// @f4 0x140025020
namespace ns_SettingCollection_Setting_ReadSettingsFromProfile {
// Always false (a trivial override).
bool SettingCollection_Setting_ReadSettingsFromProfile()
{
    return false;
}
}   // namespace ns_SettingCollection_Setting_ReadSettingsFromProfile

// @f4 0x140025030
namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate()
{
    BSTArrayHeapAllocator_Reallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_Reallocate

// @f4 0x1400251f0
namespace ns_BSTScatterTableBase_Rehash_RangeFollowerInfo {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RangeFollowerInfo();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RangeFollowerInfo() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RangeFollowerInfo

// @f4 0x140025300
namespace ns_BSTScatterTableBase_Rehash_RangeLeaderInfo {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RangeLeaderInfo();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RangeLeaderInfo() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RangeLeaderInfo

// @f4 0x1400254e0
namespace ns_BSSimpleList_Setting_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_Setting_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Setting_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_Setting_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_Setting_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_Setting_Remove

// @f4 0x140025610
namespace ns_BSTArray_Remove_Actor {
void BSTArrayBase_MoveItems(void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t moveCount, uint32_t elemSize);

struct ArrayAlloc {  // src: reasoned
    uint32_t* data;
    uint32_t capacity;
};

struct BSTArrayBase {  // src: RTTI
    uint32_t size;

    void ResizeZeroIfAllocated(const uint32_t* buf) {
        if (buf) {
            size = 0;
        }
    }
};

struct Uint32Array {  // src: reasoned
    ArrayAlloc alloc;
    BSTArrayBase base;

    void Clear() {
        base.ResizeZeroIfAllocated(alloc.data);
    }

    void BSTArray_Remove_Actor(uint32_t index, uint32_t count);  // src: reasoned
};

void Uint32Array::BSTArray_Remove_Actor(uint32_t index, uint32_t count) {
    if (count == base.size) {
        Clear();
    } else {
        BSTArrayBase_MoveItems(&base, alloc.data, index, index + count, base.size - index - count, sizeof(uint32_t));
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_Actor

// @f4 0x140025670
namespace ns_BSTHashMapBase_Remove_RangeFollowerInfo {
// Removes a 32-bit key from the owner's scatter table; returns whether it was there.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(Entry* table, uint32_t hash, const uint32_t& key, bool& flag);

    bool Remove(const uint32_t& key)
    {
        uint32_t hash = HashKey(key);
        bool flag;
        return BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(entries, hash, key, flag);
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

class TableOwner
{
public:
    bool BSTHashMapBase_Remove_RangeFollowerInfo(const uint32_t& key);

    unsigned char unknown000[8];
    ScatterTable table;
};

bool TableOwner::BSTHashMapBase_Remove_RangeFollowerInfo(const uint32_t& key)
{
    return table.Remove(key);
}
}   // namespace ns_BSTHashMapBase_Remove_RangeFollowerInfo

// @f4 0x1400256d0
namespace ns_BSTScatterTableKernel_Remove_RangeFollowerInfo {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_RangeFollowerInfo(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_RangeFollowerInfo(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(table, hash, key, removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_RangeFollowerInfo

// @f4 0x1400256f0
namespace ns_SettingCollectionList_Setting_Remove {
extern "C" void BSSimpleList_Setting_Remove(void*, void*, void*, void*);
void SettingCollectionList_Setting_Remove(void* self, void* arg)
{
    BSSimpleList_Setting_Remove((char*)self + 0x118, &arg, 0, 0);
}
}   // namespace ns_SettingCollectionList_Setting_Remove

// @f4 0x140025720
namespace ns_SettingCollectionMap_Setting_Remove {
struct BSFixedString {
    const void* entry;
};

struct Setting {
    const void* dispatch;
    union {
        bool boolean;
        int32_t integer;
        float real;
        const char* string;
    } value;
    const char* key;
};

struct SettingTreeNode;
struct SettingTreeState {
    uint32_t size;
    uint32_t allocated;
    SettingTreeNode* root;
    SettingTreeNode* available;
};

struct SettingKeyCompare {};
struct SettingTree {
    SettingKeyCompare compare;
    SettingTreeState state;
};

struct SettingCollectionMap {
    const void* dispatch;
    char settingFile[260];
    void* handle;
    SettingTree settings;
    void Remove(const Setting* setting);
};

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
bool BSTBTreePolicy_RemoveImpl_Setting(SettingTreeState* state, const BSFixedString* key);
void BSFixedString_dtor(BSFixedString* string);

// RTTI: SettingCollectionMap<Setting>, slot 2 (Remove).
void SettingCollectionMap::Remove(const Setting* setting)
{
    if (setting && setting->key) {
        BSFixedString key;
        BSTBTreePolicy_RemoveImpl_Setting(&settings.state, BSFixedString_ctor_char(&key, setting->key));
        BSFixedString_dtor(&key);
    }
}
}   // namespace ns_SettingCollectionMap_Setting_Remove

// @f4 0x140025760
namespace ns_BSSimpleList_Setting_RemoveAll {
// BSSimpleList_Setting_RemoveAll: empties a singly linked list (BSSimpleList, name after CommonLibF4): each node after the head is
// unlinked and handed to the callback, or, without one, deleted (a node's destructor empties its own tail). The list
// is a private stand-in until include/ has it.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct SimpleList
{
    typedef void (*NodeCallback)(SimpleList* node, void* argument);

    ~SimpleList() { BSSimpleList_Setting_RemoveAll(0, 0); }
    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    void BSSimpleList_Setting_RemoveAll(NodeCallback callback, void* argument);

    void* item;
    SimpleList* next;
};

void SimpleList::BSSimpleList_Setting_RemoveAll(NodeCallback callback, void* argument)
{
    while (next)
    {
        SimpleList* rest = next->next;
        next->next = 0;
        if (callback)
            callback(next, argument);
        else
            delete next;
        next = rest;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_Setting_RemoveAll

// @f4 0x140025830
namespace ns_BSTArray_RemoveAt_Actor {
class Actor;

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

// A handle to an object.  src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140025830
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >);
}   // namespace ns_BSTArray_RemoveAt_Actor

// @f4 0x1400258d0
namespace ns_BSTHashMapBase_RemoveAt_RangeLeaderInfo {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo(uint8_t* field, void* value);

void* BSTHashMapBase_RemoveAt_RangeLeaderInfo(Object* object, void* value)
{
    BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo(&object->unknown008, value);
    return value;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_RangeLeaderInfo

// @f4 0x1400258f0
namespace ns_BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashIterator
{
    HashEntry* entry;
    HashEntry* limit;

    void Set(HashEntry* current, HashEntry* end)
    {
        entry = current;
        limit = end;
    }
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo(HashTable* table, HashIterator* result, const HashIterator& position)
{
    HashEntry* entry = position.entry;
    if (entry)
    {
        HashEntry* removed = entry->next;
        if (removed)
        {
            if (removed == table->chainEnd)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                const size_t index = size_t(table->capacity - 1) & size_t(hash);
                HashEntry* head = table->entries + index;
                if (head != entry)
                {
                    HashEntry* predecessor = head;
                    while (predecessor->next != entry)
                        predecessor = predecessor->next;
                    predecessor->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            }
            else
            {
                entry->key = removed->key;
                entry->value = removed->value;
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = nullptr;
            ++table->freeCount;
        }

        HashEntry* limit = position.limit;
        bool occupied = false;
        while (!occupied && entry < limit)
        {
            if (entry->next)
                occupied = true;
            else
                ++entry;
        }
    }
    result->Set(entry, position.limit);
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RangeLeaderInfo

// @f4 0x1400259f0
namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting {
// One entry of a setting tree node: 16 bytes (layout not used here).
struct SettingTreeEntry
{
	void* m_key;
	void* m_value;
};

// A node of the settings B-tree: up to four entries, five children, the entry count at +0x68.
struct SettingTreeNode
{
	SettingTreeEntry m_entries[4];
	SettingTreeNode* m_children[5];
	unsigned int m_count;
};

class SettingTree
{
public:
	void RestoreUnderflow(SettingTreeNode* a_node, SettingTreeNode* a_child, unsigned int& a_underflow, unsigned int a_index);

	void BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(SettingTreeNode* a_target, SettingTreeNode* a_node, unsigned int& a_underflow, unsigned int a_index);
};

// Replaces entry a_index of a_target by the last entry of the rightmost leaf under a_node (the in-order predecessor),
// with the child pointer that follows it, and reports whether that leaf fell below two entries; on the way back up
// each level repairs an underflow through RestoreUnderflow.
void SettingTree::BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(SettingTreeNode* a_target, SettingTreeNode* a_node, unsigned int& a_underflow, unsigned int a_index)
{
	unsigned int last = a_node->m_count - 1;
	SettingTreeNode* child = a_node->m_children[last + 1];
	if (child)
	{
		BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting(a_target, child, a_underflow, a_index);
		if (a_underflow)
			RestoreUnderflow(a_node, child, a_underflow, a_node->m_count);
		return;
	}

	a_node->m_children[last + 1] = a_target->m_children[a_index + 1];
	memcpy_s(&a_target->m_entries[a_index], sizeof(SettingTreeEntry), &a_node->m_entries[last], sizeof(SettingTreeEntry));
	memcpy_s(a_target->m_children + 1 + a_index, sizeof(SettingTreeNode*), a_node->m_children + 1 + last, sizeof(SettingTreeNode*));
	a_node->m_count = last;
	a_underflow = last < 2;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_Setting

// @f4 0x140025af0
namespace ns_BSTArray_RemoveFast_MovementMessageUpdateRequestImmediate {
void BSTArray_RemoveFast_MovementMessageUpdateRequestImmediate(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_MovementMessageUpdateRequestImmediate

// @f4 0x140025b50
namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTArrayIterator {
class Actor;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> ActorHandleArray;
typedef BSTArrayIterator<ActorHandle> ActorHandleIterator;

template<>
// src: PC_PDB_2019 0x140025b50
ActorHandleIterator ActorHandleArray::RemoveFast(ActorHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ActorHandle));
    --size;
    return ActorHandleIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTArrayIterator

// @f4 0x140025be0
namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_uint {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_Actor(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_RemoveFast_Actor(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_uint

// @f4 0x140025c40
namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmesh {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSNavmesh(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmesh

// @f4 0x140025cc0
namespace ns_BSTBTreePolicy_RemoveImpl_Setting {
// BSTBTreePolicy<BSFixedString,Setting*,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>
// (the kit's Setting.h does not model SettingCollectionMap<T>::Entry yet, so placeholder names are used)
class BSFixedString;

struct SettingEntry
{
    void* key;
    void* value;
};

class BTreePolicy
{
public:
    struct Node
    {
        SettingEntry entries[4];  // 0x00
        Node* children[5];                  // 0x40
        uint32_t count;                     // 0x68
    };
    struct NoOpFunctor {};

    bool BSTBTreePolicy_RemoveImpl_Setting(const BSFixedString& arKey);

    uint32_t uiSize;    // 0x00
    Node* pRoot;        // 0x08
    Node* pFreeList;    // 0x10
};

bool BSTBTreePolicy_RemoveEntry_Setting(BTreePolicy* tree, BTreePolicy::Node* node, uint32_t& underflow,
                   const BSFixedString& key, BTreePolicy::NoOpFunctor& functor);

// src: PC_PDB_2019 0x140025cc0 (RemoveImpl)
bool BTreePolicy::BSTBTreePolicy_RemoveImpl_Setting(const BSFixedString& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        uint32_t underflow = 0;
        bool removed = BSTBTreePolicy_RemoveEntry_Setting(this, root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeList;
            root->count = 0;
            pFreeList = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_RemoveImpl_Setting

// @f4 0x140025d50
namespace ns_BSTScatterTableBase_RemoveImpl_RangeFollowerInfo {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC_2(uint32_t* crcOut, uint32_t key, uint32_t init);

// AlwaysMatchFunctor  // src: PDB 1.10.155
struct AlwaysMatchFunctor {
    char unused;
};

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTScatterTableBase<...>::RemoveImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_RemoveImpl_RangeFollowerInfo(ScatterTable* self, const uint32_t* aKey)
{
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_RangeFollowerInfo(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_RangeFollowerInfo

// @f4 0x140025db0
namespace ns_BGSSaveGameBuffer_SaveData_int {
struct Arr { char pad[8]; char* data; uint32_t cap; uint32_t pos; };

extern "C" void BGSSaveGameBuffer_ExpandBuffer(Arr* self, uint32_t n);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(Arr* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void BGSSaveGameBuffer_SaveData_int(Arr* self, void* arg2, uint32_t type, uint32_t arg5)
{
    if (type == 4) {
        uint32_t value = *(uint32_t*)arg2;
        uint32_t n = self->pos + type;
        if (n > self->cap)
            BGSSaveGameBuffer_ExpandBuffer(self, n);
        *(uint32_t*)(self->data + self->pos) = value;
        self->pos = n;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, arg2, type, 4, arg5);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_int

// @f4 0x140025e20
namespace ns_SettingCollectionMap_Entry_Set {
extern "C" void BSFixedString_operator_assign(void* a, void* b);

void SettingCollectionMap_Entry_Set(void* self, void* a, void* b)
{
    BSFixedString_operator_assign(self, a);
    *(void**)((char*)self + 8) = b;
}
}   // namespace ns_SettingCollectionMap_Entry_Set

// @f4 0x140025ec0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3 {
class BSTScatterTable {
public:
    struct Entry {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_RangeFollowerInfo(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3

// @f4 0x140026010
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RangeLeaderInfo(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4

// @f4 0x140026160
namespace ns_BSTBTreePolicy_SetAtImpl_BGSProcedureRange {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl_BGSProcedureRange(S* self, void* a, void* b)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    void* tmp;
    BSTBTreePolicy_InsertEntry_BSFixedString_Setting_SettingCollectionMap_Entry_BSTObjectArenaHeapAlloc_128_0_NoOpFunctor(self, &self->cur, a, b, &tmp, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSProcedureRange

// @f4 0x1400261f0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3 {
// Inserts a key and its value into a scatter table keyed by 32-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(Entry* table, uint32_t hash, const uint32_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_RangeFollowerInfo();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(const uint32_t& key, const TableValue& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3(const uint32_t& key, const TableValue& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_RangeFollowerInfo();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_3

// @f4 0x140026280
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_RangeLeaderInfo(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_RangeLeaderInfo(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_4

// @f4 0x140026520
namespace ns_BSTArray_SetSize_BGSProcedureRangeExecState {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSProcedureRangeExecState_WaypointRecordArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BGSProcedureRangeExecState

// @f4 0x1400265b0
namespace ns_BSTArray_SetSize_Actor {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint32_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_Actor

// @f4 0x1400266c0
namespace ns_bhkPickData_SetStartEnd_NiPoint3 {
// 0x1400266c0
// bhkPickData::SetStartEnd(NiPoint3 const& arStart, NiPoint3 const& arEnd)
//
// Both points are scaled by the shared BGS->Havok float scale into hkVector4f
// temporaries built lane by lane (W = 0). The cast direction is their difference
// with its W lane taken from the zero vector, its negative zeros cleared, and the
// inverse direction is built with the SET_MAX reciprocal (rcpps plus one Newton
// step, a huge signed value on zero lanes); the integer octant mask for the query
// rides in the W lane of the inverse direction.

extern "C" { extern const float fBS2HkScaleSC_BGSProcedureRange; }
extern "C" { extern const __declspec(align(16)) hkInt32 g_vectorfConstants_3_m128_f32_0[4]; }

class hknpRayCastQuery
{
public:
    char m_pad0[0x20];
    hkVector4f m_from;            // +0x20
    hkVector4f m_direction;       // +0x30
    hkVector4f m_invDirection;    // +0x40
};

class bhkPickData
{
public:
    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd);

    hknpRayCastQuery npCastQuery;  // +0x00
};

// src: PC_PDB_2019 0x1400266c0
void bhkPickData::SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd)
{
    hkVector4f to;
    to.m_quad.m128_f32[0] = fBS2HkScaleSC_BGSProcedureRange * arEnd.x;
    to.m_quad.m128_f32[1] = fBS2HkScaleSC_BGSProcedureRange * arEnd.y;
    to.m_quad.m128_f32[2] = fBS2HkScaleSC_BGSProcedureRange * arEnd.z;
    to.m_quad.m128_f32[3] = 0.0f;

    hkVector4f from;
    from.m_quad.m128_f32[0] = fBS2HkScaleSC_BGSProcedureRange * arStart.x;
    from.m_quad.m128_f32[1] = fBS2HkScaleSC_BGSProcedureRange * arStart.y;
    from.m_quad.m128_f32[2] = fBS2HkScaleSC_BGSProcedureRange * arStart.z;
    from.m_quad.m128_f32[3] = 0.0f;

    hkVector4f zero;
    zero.setZero();

    hkVector4f dir;
    dir.setSub(to, from);
    dir.m_quad = _mm_shuffle_ps(dir.m_quad, _mm_unpackhi_ps(dir.m_quad, *(const __m128*)g_vectorfConstants_3_m128_f32_0), 0xc4);
    dir.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(zero.m_quad, dir.m_quad), dir.m_quad);

    hkVector4f zeroM;
    zeroM.setZero();

    hkVector4f inv;
    hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>::apply(inv.m_quad, dir);
    inv.setInt24W(zeroM.lessEqual(dir).getMask() & 7);

    npCastQuery.m_from = from;
    npCastQuery.m_direction = dir;
    npCastQuery.m_invDirection = inv;
}
}   // namespace ns_bhkPickData_SetStartEnd_NiPoint3

// @f4 0x140026870
namespace ns_BSTBTreePolicy_ShiftLeft_Setting {
struct WideSlot {
    uint64_t first;
    uint64_t second;
};

struct SlotTable {
    void BSTBTreePolicy_ShiftLeft_Setting(uint32_t index, uint32_t last);

    WideSlot wide[4];
    uint64_t unk40;
    uint64_t narrow[8];
};

// Removes the entries from index up to last by shifting both arrays down.
void SlotTable::BSTBTreePolicy_ShiftLeft_Setting(uint32_t index, uint32_t last) {
    uint32_t count = last - index;
    if (count) {
        memmove_s(wide + index, count * sizeof(WideSlot), wide + index + 1, count * sizeof(WideSlot));
        memmove_s(narrow + index, count * sizeof(uint64_t), narrow + index + 1, count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftLeft_Setting

// @f4 0x1400268e0
namespace ns_BSTBTreePolicy_ShiftRight_Setting {
// src: Fallout 4 executable; shifts two overlapping ranges one element forward.
void ShiftInsertRanges(uint8_t* base, uint32_t index, uint32_t endIndex)
{
    const uint32_t count = endIndex - index;
    if (count != 0) {
        const size_t firstBytes = static_cast<size_t>(count) * 16;
        const size_t start = index;
        uint8_t* const first = base + start * 16;
        memmove_s(first + 16, firstBytes, first, firstBytes);

        const size_t secondBytes = static_cast<size_t>(count) * 8;
        const uint8_t* const second = (base + 0x48) + start * 8;
        memmove_s(base + (start + 10) * 8, secondBytes, second, secondBytes);
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_Setting

// @f4 0x140026a20
namespace ns_NiPoint3A_Unitize {
extern __m128 DirectX_g_XMInfinity;

void NiPoint3A_Unitize(void* p)
{
    float* pf = (float*)p;
    __m128 v = _mm_load_ps(pf);
    __m128 s = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(s, s, 0x99);
    s = _mm_add_ss(s, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    s = _mm_add_ss(s, t);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(s, s, 0));
    __m128 zero = _mm_setzero_ps();
    __m128 cd = _mm_load_ps((float*)&DirectX_g_XMInfinity);
    __m128 m1 = _mm_cmpneq_ps(len, zero);
    __m128 m2 = _mm_cmpneq_ps(cd, len);
    __m128 r = _mm_and_ps(_mm_div_ps(v, len), m1);
    r = _mm_and_ps(r, m2);
    _mm_store_ps(pf, r);
}
}   // namespace ns_NiPoint3A_Unitize

// @f4 0x140026a70
namespace ns_BSAutoLockDefaultPolicy_BSSpinLock_Unlock {
void BSAutoLockDefaultPolicy_BSSpinLock_Unlock(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSSpinLock_Unlock

// @f4 0x140026a90
namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_Unlock {
extern "C" void BSReadWriteLock_UnlockRead(void* self);
// src: PC_PDB_2019 0x140026a90
void BSAutoLockReadLockPolicy_BSReadWriteLock_Unlock(void* self) { BSReadWriteLock_UnlockRead(self); }
}   // namespace ns_BSAutoLockReadLockPolicy_BSReadWriteLock_Unlock

// @f4 0x140026aa0
namespace ns_BSSpinLock_Unlock {
void BSSpinLock_Unlock(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace ns_BSSpinLock_Unlock

// @f4 0x140026c80
namespace ns_BSPathingStream_Trait_BSPathingLocation_Write {
bool BSPathingLocation_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingLocation_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLocation_Write

// @f4 0x140026ca0
namespace ns_MovementParameters_Write {
struct S {
    char pad[0x10];
    float f10, f14, f18, f1c, f20, f24, f28;
};

class Sink {
public:
    virtual void a() {}
    virtual void set(float v) {}
};

void MovementParameters_Write(S* self, Sink* sink)
{
    sink->set(self->f1c);
    sink->set(self->f20);
    sink->set(self->f24);
    sink->set(self->f10);
    sink->set(self->f14);
    sink->set(self->f18);
    sink->set(self->f28);
}
}   // namespace ns_MovementParameters_Write

// @f4 0x140026d20
namespace ns_SettingCollection_Setting_WriteSettings {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool SettingCollection_Setting_WriteSettings(Obj* self) { return self->m_value != 0; }
}   // namespace ns_SettingCollection_Setting_WriteSettings

// @f4 0x140026d30
namespace ns_SettingCollectionList_Setting_WriteSettings {
struct Node {
    void* payload;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual void c() {}
    virtual bool check(void* p) { return false; }
};

struct S : Iface {
    char pad[0x108];
    uint64_t flag;
    Node first;
};

bool SettingCollectionList_Setting_WriteSettings(S* self)
{
    bool b = self->flag != 0;
    if (b) {
        Node* n = &self->first;
        while (n) {
            b = (uint8_t)(b & self->check(n->payload));
            n = n->next;
        }
    }
    return b;
}
}   // namespace ns_SettingCollectionList_Setting_WriteSettings

// @f4 0x140026da0
namespace ns_SettingCollectionMap_Setting_WriteSettings {
struct CheckContext {
    bool* result;
    void* owner;
};

extern "C" void BSTBTreePolicy_IterateNode_lambda_b4f61d57(void* context, CheckContext* check);

bool SettingCollectionMap_Setting_WriteSettings(void* owner)
{
    unsigned char* fields = static_cast<unsigned char*>(owner);
    bool result = *reinterpret_cast<void**>(fields + 0x110) != 0;
    if (result) {
        CheckContext check;
        check.owner = owner;
        void* context = *reinterpret_cast<void**>(fields + 0x128);
        check.result = &result;
        if (context)
            BSTBTreePolicy_IterateNode_lambda_b4f61d57(context, &check);
    }
    return result;
}
}   // namespace ns_SettingCollectionMap_Setting_WriteSettings

// @f4 0x140026ed0
namespace ns_hkBaseObject_first_virtual_table_function {
class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
};

// src: PC_PDB_2019 0x140026ed0
void hkBaseObject::__first_virtual_table_function__()
{
}
}   // namespace ns_hkBaseObject_first_virtual_table_function

// @f4 0x140026ee0
namespace ns_hkAtomic_CasImpl_32_apply {
bool hkAtomic_CasImpl_32_apply(long* target, long* expected, long* desired)
{
    long expectedValue = *expected;
    long desiredValue = *desired;
    return _InterlockedCompareExchange(target, desiredValue, expectedValue) == expectedValue;
}
}   // namespace ns_hkAtomic_CasImpl_32_apply

// @f4 0x140026f40
namespace ns_hkVector4_AdvancedInterface_unrollf_setReciprocal_1_0_apply {
void hkVector4_AdvancedInterface_unrollf_setReciprocal_1_0_apply(__m128* result, const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    *result = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkVector4_AdvancedInterface_unrollf_setReciprocal_1_0_apply

// @f4 0x140026f60
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_begin {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_begin(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_begin

// @f4 0x140026f80
namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange

// @f4 0x140026fa0
namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange_2(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_begin_BGSProcedureRangeExecState_WaypointRecord_BGSProcedureRange_2

// @f4 0x140026fc0
namespace ns_BSTArray_begin_Actor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_Actor(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace ns_BSTArray_begin_Actor

// @f4 0x140026fe0
namespace ns_BSTObjectArena_begin_BSNavmesh {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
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
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_BSNavmesh() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_BSNavmesh() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_BSNavmesh
