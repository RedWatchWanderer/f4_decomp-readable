// Functions of game/ai/movement/MovementHandlerAgentSprintActionTrigger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f39500
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3763db3e_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* MovementHandlerAgentSprintActionTrigger_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3763db3e_ctor

// @f4 0x140f39520
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MovementHandlerAgentSprintActionTrigger_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MovementHandlerAgentSprintActionTrigger_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3763db3e_operator_call

// @f4 0x140f39560
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3917b636_ctor {
struct Pair { int value; };

Pair* MovementHandlerAgentSprintActionTrigger_lambda_3917b636_ctor(Pair* self, Pair* other)
{
    self->value = other->value;
    return self;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3917b636_ctor

// @f4 0x140f39570
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentSprintActionTrigger_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_3917b636_operator_call

// @f4 0x140f395c0
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MovementHandlerAgentSprintActionTrigger_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_4b841932_operator_call

// @f4 0x140f39610
namespace ns_MovementHandlerAgentSprintActionTrigger_ctor {
extern "C" void MovementHandlerAgent_ctor(void* self);
extern "C" void* MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent;
extern "C" void* MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent;
extern "C" void* MovementHandlerAgentSprintActionTrigger_vftable;

struct MovementHandlerAgentSprintActionTrigger {
    void* vtable0;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    void* vtable20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3c;
    uint16_t unk3e;
};

extern "C" MovementHandlerAgentSprintActionTrigger* MovementHandlerAgentSprintActionTrigger_ctor(MovementHandlerAgentSprintActionTrigger* self)
{
    MovementHandlerAgent_ctor(self);
    self->vtable0 = &MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent;
    self->vtable18 = &MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent;
    self->vtable20 = &MovementHandlerAgentSprintActionTrigger_vftable;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk3c = 0;
    return self;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_ctor

// @f4 0x140f39660
namespace ns_MovementHandlerAgentSprintActionTrigger_dtor {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	void** pVtable20;
};
extern void* MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent[];
extern void* MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent[];
extern void* IMovementSetSprinting_vftable[];
void IMovementInterface_dtor(void* apThis);
void MovementHandlerAgent_dtor(Object* apThis);

void MovementHandlerAgentSprintActionTrigger_dtor(Object* apThis)
{
	apThis->pVtable = MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent;
	apThis->pVtable18 = MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent;
	apThis->pVtable20 = IMovementSetSprinting_vftable;
	IMovementInterface_dtor(&apThis->pVtable20);
	MovementHandlerAgent_dtor(apThis);
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_dtor

// @f4 0x140f396b0
namespace ns_MovementHandlerAgentSprintActionTrigger_GetAgentType {
extern int S2_MovementHandlerAgentSprintActionTrigger;
extern unsigned char typeString_MovementHandlerAgentSprintActionTrigger[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString();

void* MovementHandlerAgentSprintActionTrigger_GetAgentType()
{
    if ((S2_MovementHandlerAgentSprintActionTrigger & 1) == 0)
    {
        S2_MovementHandlerAgentSprintActionTrigger = S2_MovementHandlerAgentSprintActionTrigger | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentSprintActionTrigger, "Sprint Action Trigger");
        atexit_atonexit(atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_GetAgentType

// @f4 0x140f39710
namespace ns_MovementHandlerAgentSprintActionTrigger_QClassAgentType {
extern int S2_MovementHandlerAgentSprintActionTrigger;
extern unsigned char typeString_MovementHandlerAgentSprintActionTrigger[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString();

void* MovementHandlerAgentSprintActionTrigger_QClassAgentType()
{
    if ((S2_MovementHandlerAgentSprintActionTrigger & 1) == 0)
    {
        S2_MovementHandlerAgentSprintActionTrigger = S2_MovementHandlerAgentSprintActionTrigger | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentSprintActionTrigger, "Sprint Action Trigger");
        atexit_atonexit(atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_QClassAgentType

// @f4 0x140f39770
namespace ns_MovementHandlerAgentSprintActionTrigger_GetAgentSaveType {
uint8_t MovementHandlerAgentSprintActionTrigger_GetAgentSaveType()
{
    return 0x86;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_GetAgentSaveType

// @f4 0x140f39780
namespace ns_MovementHandlerAgentSprintActionTrigger_QClassAgentSaveType {
uint8_t MovementHandlerAgentSprintActionTrigger_QClassAgentSaveType()
{
    return 0x86;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_QClassAgentSaveType

// @f4 0x140f39790
namespace ns_MovementHandlerAgentSprintActionTrigger_RegisterWithController {
class IMovementControllerRegisterInterface;
class BSFixedString;

class IMovementControllerRegisterInterface
{
public:
    virtual void Unknown00();
    virtual void Register(BSFixedString* apName, void* apData);
};

struct MovementSetSprinting
{
    uint8_t unk00[0x20];
    void* pData;       // +0x20
    uint8_t unk28[0x8];
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x30
};

extern char IMovementSetSprinting_QClassType_typeString[];
extern uint32_t IMovementSetSprinting_QClassType_local_static_guard;
extern char str_IMovementSetSprinting[];
extern void atexit_IMovementSetSprinting_QClassType_typeString_address();

void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
void atexit_atonexit(void (*apFunction)());

// src: PC_PDB_2019 0x140f39790
void MovementHandlerAgentSprintActionTrigger_RegisterWithController(MovementSetSprinting* self, IMovementControllerRegisterInterface* pRegisterInterface)
{
    self->pRegisterInterface = pRegisterInterface;
    void* outParam = &self->pData;
    uint32_t flags = IMovementSetSprinting_QClassType_local_static_guard;
    if ((flags & 1) == 0)
    {
        IMovementSetSprinting_QClassType_local_static_guard = flags | 1;
        BSFixedString_ctor_char((BSFixedString*)IMovementSetSprinting_QClassType_typeString, str_IMovementSetSprinting);
        atexit_atonexit(atexit_IMovementSetSprinting_QClassType_typeString_address);
    }
    self->pRegisterInterface->Register((BSFixedString*)IMovementSetSprinting_QClassType_typeString, outParam);
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_RegisterWithController

// @f4 0x140f39800
namespace ns_MovementHandlerAgentSprintActionTrigger_UnregisterWithController {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int IMovementSetSprinting_QClassType_local_static_guard;
extern unsigned char IMovementSetSprinting_QClassType_typeString[];
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_IMovementSetSprinting_QClassType_typeString();

void MovementHandlerAgentSprintActionTrigger_UnregisterWithController(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        if ((IMovementSetSprinting_QClassType_local_static_guard & 1) == 0)
        {
            IMovementSetSprinting_QClassType_local_static_guard = IMovementSetSprinting_QClassType_local_static_guard | 1;
            BSFixedString_ctor_char(IMovementSetSprinting_QClassType_typeString, "IMovementSetSprinting");
            atexit_atonexit(atexit_IMovementSetSprinting_QClassType_typeString);
        }
        apArg1->m30->vf4(IMovementSetSprinting_QClassType_typeString);
        apArg1->m30 = 0;
    }
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_UnregisterWithController

// @f4 0x140f39870
namespace ns_MovementHandlerAgentSprintActionTrigger_Init {
struct Source {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t& result);
};

struct Destination {
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

void MovementHandlerAgentSprintActionTrigger_Init(Destination* object, Source* source)
{
    uint32_t result;
    source->unknown020(result);
    object->unknown038 = result;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_Init

// @f4 0x140f398a0
namespace ns_MovementHandlerAgentSprintActionTrigger_Activate {
struct Object;
class Type1_10;
struct Result1;
struct Local8;
struct Result2;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x10];
	unsigned int u28;
	unsigned int u2c;
};

class Type1_10
{

public:
	virtual void V0();
	virtual unsigned int V1();
};

struct Result1
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local8
{
	char pad00[0x8];
};

struct Result2
{
	unsigned int u0;
};

Result1* TESForm_GetFormByNumericID(unsigned int);
Result2* Actor_GetActorHandle(Result1*, void*);

void MovementHandlerAgentSprintActionTrigger_Activate(Object* apThis)
{
	Local8 kLocal8;
	unsigned int r0 = apThis->p10->V1();
	unsigned int v0 = (unsigned int)r0;
	apThis->u28 = (unsigned int)r0;
	Result1* r1 = TESForm_GetFormByNumericID(v0);
	if (r1)
	{
	if (r1->u1a == 0x41)
	{
	Result2* r2 = Actor_GetActorHandle(r1, &kLocal8);
	apThis->u2c = r2->u0;
	}
	}
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_Activate

// @f4 0x140f39da0
namespace ns_MovementHandlerAgentSprintActionTrigger_UpdateLargeDelta {
class MovementHandlerAgentSprintActionTrigger;

// src: RTTI (slot 3 of MovementHandlerAgentSprintActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentSprintActionTrigger_UpdateLargeDelta(MovementHandlerAgentSprintActionTrigger* object)
{
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_UpdateLargeDelta

// @f4 0x140f39db0
namespace ns_MovementHandlerAgentSprintActionTrigger_SetSprinting {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
};
void MovementHandlerAgentSprintActionTrigger_SetSprinting(UnknownRecord* record, unsigned char value)
{
    record->unk1c = value;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_SetSprinting

// @f4 0x140f39dc0
namespace ns_MovementHandlerAgentSprintActionTrigger_SetCrippled {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
    unsigned char unk1d;
};
void MovementHandlerAgentSprintActionTrigger_SetCrippled(UnknownRecord* record, unsigned char value)
{
    record->unk1d = value;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_SetCrippled

// @f4 0x140f39dd0
namespace ns_MovementHandlerAgentSprintActionTrigger_GetIsSprinting {
// MovementHandlerAgentSprintActionTrigger_GetIsSprinting: calls virtual function 31 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner {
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
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();  // F8
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void MovementHandlerAgentSprintActionTrigger_GetIsSprinting();
};

void Object::MovementHandlerAgentSprintActionTrigger_GetIsSprinting()
{
    inner->Unk1F();
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_GetIsSprinting

// @f4 0x140f39df0
namespace ns_MovementHandlerAgentSprintActionTrigger_CanSprint {
struct Self {
    void* f00;
    void* f08;
    void* f10;
    char f18;
    char f19;
    char f1a;
    char f1b;
    char f1c;
    char value;
};

// src: reasoned — tests a byte field for zero
bool MovementHandlerAgentSprintActionTrigger_CanSprint(Self* self)
{
    return !self->value;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_CanSprint

// @f4 0x140f39e00
namespace ns_MovementHandlerAgentSprintActionTrigger_SaveGame {
struct VTable {
    uint64_t unk_field_1[4];
    void (*func20)(void* self, uint32_t value);
    uint64_t unk_field_2[5];
    void (*func50)(void* self, uint8_t value);
};

struct Obj {
    uint64_t unk_field_3[7];
    uint32_t field38;
    uint8_t field3c;
    uint8_t field3d;
};

extern "C" void MovementHandlerAgentSprintActionTrigger_SaveGame(Obj* self, void* target)
{
    VTable* vtbl = *reinterpret_cast<VTable**>(target);
    vtbl->func20(target, self->field38);
    VTable* vtbl2 = *reinterpret_cast<VTable**>(target);
    vtbl2->func50(target, self->field3c);
    VTable* vtbl3 = *reinterpret_cast<VTable**>(target);
    vtbl3->func50(target, self->field3d);
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_SaveGame

// @f4 0x140f39e50
namespace ns_MovementHandlerAgentSprintActionTrigger_LoadGame {
// src: reasoned layout from this function: the load stream's virtual readers
class SprintLoadStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void ReadBool(bool* value);
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual uint32_t GetVersion();
};

// src: RTTI (.?AVMovementHandlerAgentSprintActionTrigger@@); fields from this function
struct SprintActionTriggerLoadView {
    uint8_t unk00[0x38];
    uint32_t unk38;   // 38
    bool unk3C;       // 3C
    bool unk3D;       // 3D
};

// src: RTTI (slot 12 of MovementHandlerAgentSprintActionTrigger's vtable); the function's name is not known. Reads
// the value at +0x38 and the flags at +0x3C and +0x3D; saves older than version 0x24 hold one more flag, skipped.
void MovementHandlerAgentSprintActionTrigger_LoadGame(SprintActionTriggerLoadView* agent, SprintLoadStream* stream)
{
    {
        uint32_t value;
        stream->ReadUInt32(&value);
        agent->unk38 = value;
        stream->ReadBool(&agent->unk3C);
        if (stream->GetVersion() < 0x24) {
            stream->ReadBool(reinterpret_cast<bool*>(&value));   // the old flag, read into the spent value and dropped
        }
    }
    stream->ReadBool(&agent->unk3D);
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_LoadGame

// @f4 0x140f39ec0
namespace ns_MovementHandlerAgentSprintActionTrigger_DoSprintAction {
class MovementHandlerAgentSprintActionTrigger
{
public:
    void DoSprintAction(bool abSprint);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t hActor;
};

struct Provider
{
    uint64_t unk00[0x3b];
    void* entries[2];
};

struct ResultShared
{
    virtual void unk00() {}
    virtual void release() {}
    long refCount;
};

struct ResultObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ResultShared shared;
};

struct FixedString
{
    void* data;
};

struct ActionData
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    FixedString name1;
    FixedString name2;
    uint32_t unk38;
    uint32_t unk3c;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern void* TESActionData_vftable;
extern void* BGSActionData_vftable;

Provider* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* inner, void** result);
bool Actor_GetMobilityCrippled(ResultObject* object);
void BSFixedString_ctor(FixedString* str);
void BSFixedString_dtor(FixedString* str);
struct ActionInputData { float value; };
void ActionInput_ctor(ActionData* action, int kind, ResultObject* object, void* selected, void* unused, ActionInputData input);
void TESActionData_DoIt(ActionData* action);
void ActionInput_dtor(ActionData* action);

// src: PC_PDB_2019 0x140f39ec0
void MovementHandlerAgentSprintActionTrigger::DoSprintAction(bool abSprint)
{
    Provider* provider = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    uint8_t flag = (uint8_t)abSprint;
    void* selected = provider->entries[flag ? -1 : 0];

    void* rawResult = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hActor, &rawResult);
    ResultObject* result = (ResultObject*)rawResult;

    if (result != 0)
    {
        if (!abSprint || !Actor_GetMobilityCrippled(result))
        {
            ActionInputData input = {0.0f};
            ActionData action;

            ActionInput_ctor(&action, 2, result, selected, 0, input);
            BSFixedString_ctor(&action.name1);
            BSFixedString_ctor(&action.name2);

            action.unk38 = 0;
            action.unk40 = _mm_setzero_si128();
            action.unk50 = 0;
            action.unk58 = 0;
            action.vtable = &TESActionData_vftable;

            TESActionData_DoIt(&action);

            action.vtable = &BGSActionData_vftable;
            BSFixedString_dtor(&action.name2);
            BSFixedString_dtor(&action.name1);
            ActionInput_dtor(&action);
        }

        ResultShared* shared = &result->shared;
        if ((_InterlockedExchangeAdd(&shared->refCount, -1) - 1 & 0x3ff) == 0)
            shared->release();
    }
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_DoSprintAction

// @f4 0x140f3a020
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_8b0a9800_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentSprintActionTrigger_lambda_8b0a9800_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_8b0a9800_operator_call

// @f4 0x140f3a0a0
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_e34e1667_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentSprintActionTrigger_lambda_e34e1667_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_e34e1667_operator_call

// @f4 0x140f3a130
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_2b8995e1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementHandlerAgentSprintActionTrigger_lambda_2b8995e1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_2b8995e1_operator_call

// @f4 0x140f3a150
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_2b8995e1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MovementHandlerAgentSprintActionTrigger_lambda_2b8995e1_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_2b8995e1_helper_func_cdecl

// @f4 0x140f3a1a0
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_dd64c516_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentSprintActionTrigger_lambda_dd64c516_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_dd64c516_operator_call

// @f4 0x140f3a1f0
namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_dd64c516_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentSprintActionTrigger_lambda_dd64c516_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_lambda_dd64c516_helper_func_cdecl

// @f4 0x140f3a260
namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentSprintActionTrigger {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementHandlerAgentSprintActionTrigger(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a280
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentSprintActionTrigger {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentSprintActionTrigger[];
extern const void* const AutoRegisterCreator_vftable_MovementHandlerAgentSprintActionTrigger[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementHandlerAgentSprintActionTrigger(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementHandlerAgentSprintActionTrigger(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_MovementHandlerAgentSprintActionTrigger;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_MovementHandlerAgentSprintActionTrigger;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a2d0
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentSprintActionTrigger {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentSprintActionTrigger;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a320
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentSprintActionTrigger {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentSprintActionTrigger;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentSprintActionTrigger;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentSprintActionTrigger(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentSprintActionTrigger;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentSprintActionTrigger;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a420
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger {
struct MovementAgentCreator
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const IBSTCreator_MovementAgent_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

MovementAgentCreator* AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->vtable = IBSTCreator_MovementAgent_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a470
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a4c0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentSprintActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentSprintActionTrigger@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger> : public AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a510
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a560
namespace ns_IMovementSetSprinting_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetSprinting, vtable slot 0 is its scalar deleting destructor)
class IMovementSetSprinting
{
public:
	virtual ~IMovementSetSprinting() { IMovementInterface_dtor(this); }

	void* IMovementSetSprinting_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetSprinting::IMovementSetSprinting_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetSprinting::~IMovementSetSprinting();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetSprinting_scalar_deleting_dtor

// @f4 0x140f3a5c0
namespace ns_MovementHandlerAgentSprintActionTrigger_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgentSprintActionTrigger (src: RTTI)
struct MovementHandlerAgentSprintActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    const void* const* vtable20;
};

// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6B@
extern const void* const MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent[];
// src: RTTI vtable ??_7IMovementSetSprinting@@6B@
extern const void* const IMovementSetSprinting_vftable[];
void IMovementInterface_dtor(void* object);
void MovementHandlerAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentSprintActionTrigger vtable)
MovementHandlerAgentSprintActionTrigger* MovementHandlerAgentSprintActionTrigger_ScalarDeletingDestructor(MovementHandlerAgentSprintActionTrigger* object, uint32_t flags)
{
    object->vtable = MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent;
    object->vtableIMovementHandlerAgent = MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent;
    object->vtable20 = IMovementSetSprinting_vftable;
    IMovementInterface_dtor(&object->vtable20);
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_scalar_deleting_dtor

// @f4 0x140f3a650
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentSprintActionTrigger {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6B@
extern const void* const MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementSetSprinting@@@
extern const void* const MovementHandlerAgentSprintActionTrigger_vftable[];

// MovementHandlerAgentSprintActionTrigger (src: RTTI), 0x40 bytes
struct MovementHandlerAgentSprintActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    const void* const* vtableIMovementSetSprinting;
    uint64_t field28;
    uint64_t field30;
    uint32_t field38;
    uint16_t field3c;
    char unknown3e[0x02];
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentSprintActionTrigger* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentSprintActionTrigger)
MovementHandlerAgentSprintActionTrigger* CreateMovementHandlerAgentSprintActionTrigger()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentSprintActionTrigger* object = static_cast<MovementHandlerAgentSprintActionTrigger*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentSprintActionTrigger), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentSprintActionTrigger_vftable_MovementAgent;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentSprintActionTrigger_vftable_IMovementHandlerAgent;
        object->vtableIMovementSetSprinting = MovementHandlerAgentSprintActionTrigger_vftable;
        object->field28 = 0;
        object->field30 = 0;
        object->field38 = 0;
        object->field3c = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a6e0
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentSprintActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a700
namespace ns_IMovementQueryPathFollowing_FindClosestPointOnPath_MovementHandlerAgentSprintActionTrigger {
// Target at 0x140f3a700: thin wrapper around a virtual call at vtable slot 0x80.
struct TargetVtbl {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot0a() {}
    virtual void slot0b() {}
    virtual void slot0c() {}
    virtual void slot0d() {}
    virtual void slot0e() {}
    virtual void slot0f() {}
    virtual void invoke(void* a, float* b, void* c, void* d) {}
};

void IMovementQueryPathFollowing_FindClosestPointOnPath_MovementHandlerAgentSprintActionTrigger(TargetVtbl* self, void* a, void* b, void* c)
{
    float zero = 0.0f;
    self->invoke(a, &zero, b, c);
}
}   // namespace ns_IMovementQueryPathFollowing_FindClosestPointOnPath_MovementHandlerAgentSprintActionTrigger

// @f4 0x140f3a740
namespace ns_MovementHandlerAgentSprintActionTrigger_GetWantSprinting {
struct TargetStruct
{
    uint8_t unk00[0x1c];
    uint8_t unk1c;
    uint8_t unk1d;
};

extern "C" bool MovementHandlerAgentSprintActionTrigger_GetWantSprinting(TargetStruct* self)
{
    if (self->unk1c != 0)
    {
        if (self->unk1d == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_GetWantSprinting

// @f4 0x140f3a760
namespace ns_MovementHandlerAgentSprintActionTrigger_GetWantSprintingInternal {
struct TargetStruct
{
    uint8_t unk00[0x3c];
    uint8_t unk3c;
    uint8_t unk3d;
};

extern "C" bool MovementHandlerAgentSprintActionTrigger_GetWantSprintingInternal(TargetStruct* self)
{
    if (self->unk3c != 0)
    {
        if (self->unk3d == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_MovementHandlerAgentSprintActionTrigger_GetWantSprintingInternal

// @f4 0x142aaef20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentSprintActionTrigger {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentSprintActionTrigger();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentSprintActionTrigger() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentSprintActionTrigger);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaef50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementHandlerAgentSprintActionTrigger {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementHandlerAgentSprintActionTrigger()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaef60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaef70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaef80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaef90
namespace ns_init_DEG_15_MovementHandlerAgentSprintActionTrigger {
extern float DEG_1_MovementHandlerAgentSprintActionTrigger;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentSprintActionTrigger;

void init_DEG_15_MovementHandlerAgentSprintActionTrigger()
{
	DEG_15_MovementHandlerAgentSprintActionTrigger = real_41700000 * DEG_1_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaefb0
namespace ns_init_DEG_1_MovementHandlerAgentSprintActionTrigger {
extern float DEG_TO_RAD_MovementHandlerAgentSprintActionTrigger;
extern float DEG_1_MovementHandlerAgentSprintActionTrigger;

void init_DEG_1_MovementHandlerAgentSprintActionTrigger()
{
    DEG_1_MovementHandlerAgentSprintActionTrigger = DEG_TO_RAD_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaefd0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentSprintActionTrigger {
extern unsigned char EmptyIdentifierSC_MovementHandlerAgentSprintActionTrigger[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentSprintActionTrigger()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementHandlerAgentSprintActionTrigger, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaf100
namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger {
extern float fHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
extern float fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger;

float init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger()
{
    fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger = 1.0f / fHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
    return 1.0f / fHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaf120
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentSprintActionTrigger {
extern float DEG_15_MovementHandlerAgentSprintActionTrigger;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentSprintActionTrigger;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentSprintActionTrigger()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentSprintActionTrigger = DEG_15_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaf140
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentSprintActionTrigger {
extern float DEG_1_MovementHandlerAgentSprintActionTrigger;
extern float fSmallAngleS_MovementHandlerAgentSprintActionTrigger;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentSprintActionTrigger()
{
    fSmallAngleS_MovementHandlerAgentSprintActionTrigger = DEG_1_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaf160
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentSprintActionTrigger {
extern float DEG_1_MovementHandlerAgentSprintActionTrigger;
extern float fSmallAngleSpeedS_MovementHandlerAgentSprintActionTrigger;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentSprintActionTrigger()
{
    fSmallAngleSpeedS_MovementHandlerAgentSprintActionTrigger = DEG_1_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaf2d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger {
extern float fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger;
extern float vBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger;
extern float vBS2HkScaleSC_m128_f32_1_MovementHandlerAgentSprintActionTrigger;
extern float vBS2HkScaleSC_m128_f32_2_MovementHandlerAgentSprintActionTrigger;

void init_bhkConvert_vBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger()
{
	vBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger = fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger;
	vBS2HkScaleSC_m128_f32_1_MovementHandlerAgentSprintActionTrigger = fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger;
	vBS2HkScaleSC_m128_f32_2_MovementHandlerAgentSprintActionTrigger = fBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementHandlerAgentSprintActionTrigger

// @f4 0x142aaf300
namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger {
extern float fHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
extern float vHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
extern float vHk2BSScaleSC_m128_f32_1_MovementHandlerAgentSprintActionTrigger;
extern float vHk2BSScaleSC_m128_f32_2_MovementHandlerAgentSprintActionTrigger;

void init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger()
{
	vHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger = fHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
	vHk2BSScaleSC_m128_f32_1_MovementHandlerAgentSprintActionTrigger = fHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
	vHk2BSScaleSC_m128_f32_2_MovementHandlerAgentSprintActionTrigger = fHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentSprintActionTrigger

// @f4 0x142be5250
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentSprintActionTrigger {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentSprintActionTrigger

// @f4 0x142be52b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentSprintActionTrigger

// @f4 0x142be52c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentSprintActionTrigger

// @f4 0x142be52d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentSprintActionTrigger

// @f4 0x142be52e0
namespace ns_atexit_autoRegisterMovementHandlerAgentSprintActionTrigger {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentSprintActionTrigger;

void atexit_autoRegisterMovementHandlerAgentSprintActionTrigger()
{
    autoRegisterMovementHandlerAgentSprintActionTrigger = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentSprintActionTrigger

// @f4 0x142be53b0
namespace ns_atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentSprintActionTrigger;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentSprintActionTrigger); }
}   // namespace ns_atexit_MovementHandlerAgentSprintActionTrigger_QClassAgentType_typeString
