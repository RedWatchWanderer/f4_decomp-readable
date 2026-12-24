// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140014a00
namespace ns_lambda_3763db3e_ctor_BGSProcedureRange {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_BGSProcedureRange(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_BGSProcedureRange

// @f4 0x140014a20
namespace ns_lambda_3763db3e_operator_call_BGSProcedureRange {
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

bool lambda_3763db3e_operator_call_BGSProcedureRange(Holder* self, Entry* other)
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
}   // namespace ns_lambda_3763db3e_operator_call_BGSProcedureRange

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
namespace ns_lambda_3917b636_ctor_BGSProcedureRange {
// A 32-bit value wrapper.
struct Value {
    uint32_t value;

    Value& lambda_3917b636_ctor_BGSProcedureRange(const Value& other);
};

// Copies the value from another wrapper and returns this one.
Value& Value::lambda_3917b636_ctor_BGSProcedureRange(const Value& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_lambda_3917b636_ctor_BGSProcedureRange

// @f4 0x140014a90
namespace ns_lambda_3917b636_operator_call_BGSProcedureRange {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSProcedureRange(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSProcedureRange

// @f4 0x140014ae0
namespace ns_lambda_4b841932_operator_call_BGSProcedureRange {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSProcedureRange(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSProcedureRange

// @f4 0x140014b50
namespace ns_lambda_b4f61d57_operator_call_BGSProcedureRange {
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
    uint32_t lambda_b4f61d57_operator_call_BGSProcedureRange(uint32_t index, Item* item);

    bool* allPassed;
    Checker* checker;
};

uint32_t AllCheck::lambda_b4f61d57_operator_call_BGSProcedureRange(uint32_t index, Item* item)
{
    if (item)
        *allPassed &= checker->Check(item);
    return 1;
}
}   // namespace ns_lambda_b4f61d57_operator_call_BGSProcedureRange

// @f4 0x140014bb0
namespace ns_lambda_8070c6ed_operator_call_BGSProcedureRange {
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

int lambda_8070c6ed_operator_call_BGSProcedureRange(ValidationContext* context, void* category, void* argument)
{
    if (argument == NULL)
        return 1;
    Validator* validator = context->validator;
    bool* accepted = context->accepted;
    bool valid = validator->unknown020(argument);
    *accepted &= valid;
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_BGSProcedureRange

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
IPackageData* BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(void* parameters, unsigned int index, void* packageData); // BGSProcedureBase::ParameterArray::GetParam  // src: PDB 1.10.155
PathingRequest* PathingRequest_ctor_void(PathingRequest* request); // PathingRequest::PathingRequest  // src: PDB 1.10.155
void* Actor_GetLocationOnActor(Actor* actor); // Actor::GetLocationOnActor  // src: PDB 1.10.155
float Actor_GetNormalizedAcceleration(Actor* actor); // Actor::GetNormalizedAcceleration  // src: PDB 1.10.155
float Actor_GetNormalizedDeceleration(Actor* actor); // Actor::GetNormalizedDeceleration  // src: PDB 1.10.155
float Actor_GetNormalizedAngleAcceleration(Actor* actor); // Actor::GetNormalizedAngleAcceleration  // src: PDB 1.10.155
void Actor_SetPathfindingGoal_Actor(Actor* actor, void* goal); // Actor::SetPathfindingGoal  // src: PDB 1.10.155
void Actor_BuildRequest_Actor_2(Actor* actor, void* request, void* location, void* parentCell, TESWorldSpace* worldSpace, float targetRadius, void* goal, bool a8); // Actor::BuildRequest  // src: PDB 1.10.155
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
				newRequest = PathingRequest_ctor_void(newRequest);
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
			IPackageData* param = BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2((char*)this + 8, 1, packageData);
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
			Actor_BuildRequest_Actor_2(processingActor, requestSlot, location, parentCell, worldSpace, targetRadius, 0, false);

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
			Actor_SetPathfindingGoal_Actor(processingActor, requestSlot);
		}
	}
}
}   // namespace ns_BGSProcedureRange_ProcessLow

// @f4 0x14001f070
namespace ns_SettingT_INISettingCollection_ctor_char_float {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char SettingT_INISettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS_2;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_INISettingCollection_ctor_char_float(S* self, void* arg, float val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(float*)((char*)self + 8) = val;
    void* vt = SettingT_INISettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS_2 = saved;
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_char_float

// @f4 0x14001f0f0
namespace ns_SettingT_INISettingCollection_ctor_char_bool {
// src: RTTI ??_7?$SettingT@VINISettingCollection@@@@6B@
extern char SettingT_INISettingCollection_vftable[];
extern __declspec(thread) uint32_t etMemContextS_2;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_INISettingCollection_pCollection;
extern "C" void SettingT_INISettingCollection_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_INISettingCollection_ctor_char_bool(S* self, void* arg, uint8_t val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(uint32_t*)((char*)self + 8) = 0;
    *(uint8_t*)((char*)self + 8) = val;
    void* vt = SettingT_INISettingCollection_vftable;
    *(void**)self = vt;
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    Global* g = SettingT_INISettingCollection_pCollection;
    g->vtable->fn(g, self);
    etMemContextS_2 = saved;
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_char_bool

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
namespace ns_BSTScatterTableBase_ConstIterator_ctor_BGSProcedureRange {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_BGSProcedureRange(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_BGSProcedureRange

// @f4 0x14001f3d0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_BGSProcedureRange_2 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_BGSProcedureRange_2(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_BGSProcedureRange_2

// @f4 0x14001f3e0
namespace ns_SettingCollectionMap_Entry_ctor_SettingCollectionMap_Setting_Entry {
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

void BSFixedString_ctor_BSFixedString(Object* object, Source* source);

Object* SettingCollectionMap_Entry_ctor_SettingCollectionMap_Setting_Entry(Object* object, Source* source)
{
    BSFixedString_ctor_BSFixedString(object, source);
    object->unknown008 = source->unknown008;
    return object;
}
}   // namespace ns_SettingCollectionMap_Entry_ctor_SettingCollectionMap_Setting_Entry

// @f4 0x14001f410
namespace ns_SettingCollectionMap_Entry_ctor_void {
extern "C" void BSFixedString_ctor_void(void*);
struct S { char pad[8]; void* f8; };
S* SettingCollectionMap_Entry_ctor_void(S* self)
{
    BSFixedString_ctor_void(self);
    self->f8 = nullptr;
    return self;
}
}   // namespace ns_SettingCollectionMap_Entry_ctor_void

// @f4 0x14001f430
namespace ns_BSTBTreePolicy_EntryAccum_ctor_BGSProcedureRange {
extern "C" void BSFixedString_ctor_void(void*);
struct S { char pad[8]; void* f8; void* f10; };
S* BSTBTreePolicy_EntryAccum_ctor_BGSProcedureRange(S* self)
{
    BSFixedString_ctor_void(self);
    self->f8 = nullptr;
    self->f10 = nullptr;
    return self;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_BGSProcedureRange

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
namespace ns_bhkPickData_ctor_void {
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
}   // namespace ns_bhkPickData_ctor_void

// @f4 0x14001f820
namespace ns_hkBaseObject_ctor_void {
struct hkBaseObject
{
    virtual void unknown000();
};

hkBaseObject hkBaseObject_ctor_void()
{
    return hkBaseObject();
}
}   // namespace ns_hkBaseObject_ctor_void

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
namespace ns_hkVector4f_ctor_hkVector4f {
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
}   // namespace ns_hkVector4f_ctor_hkVector4f

// @f4 0x14001f860
namespace ns_hkVector4f_ctor_void {
// Hands the object pointer straight back.
void* hkVector4f_ctor(void* object)
{
    return object;
}
}   // namespace ns_hkVector4f_ctor_void

// @f4 0x14001f870
namespace ns_hkcdRay_ctor {
// Hands the object pointer straight back.
void* hkcdRay_ctor(void* object)
{
    return object;
}
}   // namespace ns_hkcdRay_ctor

// @f4 0x14001f880
namespace ns_hknpBodyId_ctor_hkHandle_u_int_2147483647_hknpBodyIdBaseDiscriminant {
// A 32-bit value wrapper.
struct Value {
    uint32_t value;

    Value& hknpBodyId_ctor_hkHandle_u_int_2_hknpBodyIdBaseDiscriminant(const Value& other);
};

// Copies the value from another wrapper and returns this one.
Value& Value::hknpBodyId_ctor_hkHandle_u_int_2_hknpBodyIdBaseDiscriminant(const Value& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_hknpBodyId_ctor_hkHandle_u_int_2147483647_hknpBodyIdBaseDiscriminant

// @f4 0x14001f890
namespace ns_hknpBodyId_ctor_void {
// Hands the object pointer straight back.
void* hknpBodyId_ctor_void(void* object)
{
    return object;
}
}   // namespace ns_hknpBodyId_ctor_void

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
namespace ns_hknpMaterialId_ctor_hkHandle_u_short_65535_hknpMaterialIdBaseDiscriminant {
// src: reasoned - copies a 16-bit value and returns the destination address.
unsigned short* CopyWordValue(unsigned short* destination, const unsigned short* source)
{
    *destination = *source;
    return destination;
}
}   // namespace ns_hknpMaterialId_ctor_hkHandle_u_short_65535_hknpMaterialIdBaseDiscriminant

// @f4 0x14001fa20
namespace ns_hknpMaterialId_ctor_void {
// Hands the object pointer straight back.
void* hknpMaterialId_ctor(void* object)
{
    return object;
}
}   // namespace ns_hknpMaterialId_ctor_void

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
namespace ns_hknpRayCastQuery_ctor_void {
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
}   // namespace ns_hknpRayCastQuery_ctor_void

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
namespace ns_HandleDetail_AsKeyStorage_dtor_BGSProcedureRange {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_BGSProcedureRange()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_BGSProcedureRange

// @f4 0x14001fae0
namespace ns_HandleDetail_AsKeyStorage_dtor_BGSProcedureRange_2 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_BGSProcedureRange_2()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_BGSProcedureRange_2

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
namespace ns_BSTArray_dtor_BGSProcedureRange {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureRange();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureRangeExecState_WaypointRecordArray::BSTArray_dtor_BGSProcedureRange()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureRange

// @f4 0x14001fcb0
namespace ns_BSTArray_dtor_BGSProcedureRange_2 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureRange_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_BGSProcedureRange_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureRange_2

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
namespace ns_BSTBTree_dtor_BGSProcedureRange {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTBTreePolicy_dtor_BGSProcedureRange(void*);

void BSTBTree_dtor_BGSProcedureRange(Object* apArg1)
{
    BSTBTreePolicy_dtor_BGSProcedureRange(&apArg1->m8);
}
}   // namespace ns_BSTBTree_dtor_BGSProcedureRange

// @f4 0x14001fd70
namespace ns_BSTBTreePolicy_dtor_BGSProcedureRange {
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

void BSTBTreePolicy_ClearNode_BGSProcedureRange(BTreeOwner* owner, BTreeBlock** link, void* context, bool release);
void BSFixedString_dtor(void* value);
void BSTObjectArenaHeapAlloc_Deallocate(BTreeOwner* owner, void* block);

// Releases every node owned by the tree and empties its free list.
void BSTBTreePolicy_dtor_BGSProcedureRange(BTreeOwner* owner)  // src: reasoned name (tree teardown)
{
    void* context;
    BTreeBlock* block = owner->root;
    if (block) {
        uint32_t count = block->count;
        if (count) {
            BTreeBlock::Value* value = block->values;
            BTreeBlock** child = block->children;
            do {
                BSTBTreePolicy_ClearNode_BGSProcedureRange(owner, child, &context, true);
                BSFixedString_dtor(value);
                value = value + 1;
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode_BGSProcedureRange(owner, child, &context, true);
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
}   // namespace ns_BSTBTreePolicy_dtor_BGSProcedureRange

// @f4 0x14001fe60
namespace ns_BSTObjectArena_dtor_BGSProcedureRange {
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

    void BSTObjectArena_dtor_BGSProcedureRange();
};

void ItemQueue::BSTObjectArena_dtor_BGSProcedureRange()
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
}   // namespace ns_BSTObjectArena_dtor_BGSProcedureRange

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

// @f4 0x1400221b0
namespace ns_BSTArray_AddUninitialized_BGSProcedureRange {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSProcedureRange

// @f4 0x1400221f0
namespace ns_BSTArray_AddUninitialized_BGSProcedureRange_2 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSProcedureRangeExecState_WaypointRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSProcedureRange_2

// @f4 0x140022230
namespace ns_BSTArray_AddUninitialized_BGSProcedureRange_3 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSProcedureRange_3

// @f4 0x140022270
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSProcedureRange {
extern "C" {
    void BSFixedString_dtor();
    __declspec(dllimport) int memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);
}

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSProcedureRange(char* dst, char* src, uint32_t count)
{
    BSFixedString_dtor();
    memcpy_s(dst, 0x10, src + (uint64_t)count * 16, 0x10);
    uint32_t idx = count + 1;
    *(uint64_t*)(dst + 0x10) = *(uint64_t*)(src + (uint64_t)idx * 8 + 0x40);
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSProcedureRange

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
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange {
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
    void* BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange

// @f4 0x140022330
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange_2 {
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
    void* BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSProcedureRange_2

// @f4 0x1400224a0
namespace ns_BSTObjectArena_Begin_BGSProcedureRange {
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

    Position BSTObjectArena_Begin_BGSProcedureRange() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_BGSProcedureRange() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BGSProcedureRange

// @f4 0x1400225e0
namespace ns_BSTArray_Clear_BGSProcedureRange {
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
}   // namespace ns_BSTArray_Clear_BGSProcedureRange

// @f4 0x140022610
namespace ns_BSTArray_Clear_BGSProcedureRange_2 {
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
}   // namespace ns_BSTArray_Clear_BGSProcedureRange_2

// @f4 0x140022640
namespace ns_BSTObjectArena_Clear_BGSProcedureRange {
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
    void BSTObjectArena_Clear_BGSProcedureRange(bool release);
};

void BlockDeque::BSTObjectArena_Clear_BGSProcedureRange(bool release) {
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
}   // namespace ns_BSTObjectArena_Clear_BGSProcedureRange

// @f4 0x1400227d0
namespace ns_BSTObjectArena_ClearFront_BGSProcedureRange {
extern "C" {
    void BSTObjectArena_RemoveHeadPage_BGSProcedureRange(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void BSTObjectArena_ClearFront_BGSProcedureRange(S* self, uint8_t b)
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
    if (self->cur >= limit) BSTObjectArena_RemoveHeadPage_BGSProcedureRange(self, b);
    self->count--;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSProcedureRange

// @f4 0x140022830
namespace ns_BSTBTreePolicy_ClearImpl_BGSProcedureRange {
extern "C" {
    void BSTBTreePolicy_ClearNode_BGSProcedureRange(void*, void*, void*, bool);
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

void BSTBTreePolicy_ClearImpl_BGSProcedureRange(S* self, bool flag)
{
    char tmp;
    BSTBTreePolicy_ClearNode_BGSProcedureRange(self, &self->list, &tmp, flag);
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
}   // namespace ns_BSTBTreePolicy_ClearImpl_BGSProcedureRange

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
namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureRange {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_BGSProcedureRange()
{
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureRange

// @f4 0x1400228b0
namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureRange_2 {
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
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureRange_2

// @f4 0x1400228e0
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSProcedureRange {
void BSTScatterTableKernel_ConstructEntry_BGSProcedureRange(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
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
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSProcedureRange

// @f4 0x140022900
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSProcedureRange_2 {
void BSTScatterTableKernel_ConstructEntry_BGSProcedureRange_2(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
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
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSProcedureRange_2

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
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSProcedureRange {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BGSProcedureRange(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSProcedureRange

// @f4 0x140022c30
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSProcedureRange_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BGSProcedureRange_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSProcedureRange_2

// @f4 0x140022c70
namespace ns_BSTBTreePolicy_DeleteNode_BGSProcedureRange {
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

void BSTBTreePolicy_DeleteNode_BGSProcedureRange(Node* self, Node* other, bool flag)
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
}   // namespace ns_BSTBTreePolicy_DeleteNode_BGSProcedureRange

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
namespace ns_BSTScatterTableKernel_DestructEntry_BGSProcedureRange {
void BSTScatterTableKernel_DestructEntry_BGSProcedureRange(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSProcedureRange

// @f4 0x140022ce0
namespace ns_BSTScatterTableKernel_DestructEntry_BGSProcedureRange_2 {
void BSTScatterTableKernel_DestructEntry_BGSProcedureRange_2(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BGSProcedureRange_2

// @f4 0x140022cf0
namespace ns_BSTArray_DestructItems_BGSProcedureRange {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureRange()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSProcedureRange

// @f4 0x140022d00
namespace ns_BSTArray_DestructItems_BGSProcedureRange_2 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureRange_2()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSProcedureRange_2

// @f4 0x140022d10
namespace ns_BSTArray_DestructItems_BGSProcedureRange_3 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureRange_3()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSProcedureRange_3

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
    float NiPoint3A_Dot_NiPoint3A(Vec4* b);
};

float Vec4::NiPoint3A_Dot_NiPoint3A(Vec4* b)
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
namespace ns_BSTHashMapBase_End_BGSProcedureRange {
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

OutputRange* BSTHashMapBase_End_BGSProcedureRange(Object* object, OutputRange* result)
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
}   // namespace ns_BSTHashMapBase_End_BGSProcedureRange

// @f4 0x140022da0
namespace ns_BSTHashMapBase_End_BGSProcedureRange_2 {
void** BSTHashMapBase_End_BGSProcedureRange_2(char* apThis, void** apOut)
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
}   // namespace ns_BSTHashMapBase_End_BGSProcedureRange_2

// @f4 0x140022dd0
namespace ns_BSTHashMapBase_End_BGSProcedureRange_3 {
void** BSTHashMapBase_End_BGSProcedureRange_3(char* apThis, void** apOut)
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
}   // namespace ns_BSTHashMapBase_End_BGSProcedureRange_3

// @f4 0x140022e00
namespace ns_BSTObjectArena_End_BGSProcedureRange {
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

    Position BSTObjectArena_End_BGSProcedureRange() const;
};

Position PagedBuffer::BSTObjectArena_End_BGSProcedureRange() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_End_BGSProcedureRange

// @f4 0x140022e40
namespace ns_BSTScatterTableBase_EndImpl_BGSProcedureRange {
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

OutputRange* BSTScatterTableBase_EndImpl_BGSProcedureRange(Object* object, OutputRange* result)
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BGSProcedureRange

// @f4 0x140022e70
namespace ns_BSTScatterTableBase_EndImpl_BGSProcedureRange_2 {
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

BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* BSTScatterTableBase_EndImpl_BGSProcedureRange_2(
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BGSProcedureRange_2

// @f4 0x140022ea0
namespace ns_BSTScatterTableBase_EndImpl_BGSProcedureRange_3 {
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
}   // namespace ns_BSTScatterTableBase_EndImpl_BGSProcedureRange_3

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
namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange {
struct Node
{
    uint32_t value;
    uint8_t unknown004[4];
    uint64_t next;
};

void BSTHashMapBase_GetAt_BGSProcedureRange(void* object, Node** node, uint32_t* valueOut, uint64_t* nextOut)
{
    if (*node != nullptr)
    {
        *valueOut = (*node)->value;
        uint64_t next = (*node)->next;
        *nextOut = next;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange

// @f4 0x140022f60
namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BGSProcedureRange(void*);

void BSTHashMapBase_GetAt_BGSProcedureRange_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BGSProcedureRange(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange_2

// @f4 0x140022f70
namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange_3 {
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
}   // namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange_3

// @f4 0x140022f90
namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BGSProcedureRange_2(void*);

void BSTHashMapBase_GetAt_BGSProcedureRange_3(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BGSProcedureRange_2(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSProcedureRange_4

// @f4 0x140022fa0
namespace ns_BSTHashMapBase_GetAt_BSFixedString_Setting {
extern "C" bool BSTBTreePolicy_Search_BGSProcedureRange(void* a, void* b, void* c);

struct Holder {
    char pad[0x10];
    void* ptr;
};

bool BSTHashMapBase_GetAt_BSFixedString_Setting(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search_BGSProcedureRange(p, arg2, &local);
    return false;
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_Setting

// @f4 0x140022fd0
namespace ns_BSTScatterTableKernel_GetAt_BGSProcedureRange_3 {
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

HashMapEntry* BSTScatterTableKernel_GetAt_BGSProcedureRange_3(HashMap* map, HashMapEntry* buckets, uint32_t hash, uint32_t* key)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSProcedureRange_3
