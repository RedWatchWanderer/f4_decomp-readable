// Functions of shared/ai/ActionPoints in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x1406990c0
namespace ns_lambda_3917b636_operator_call_ActionPoints {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_ActionPoints(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ActionPoints

// @f4 0x140699110
namespace ns_lambda_4b841932_operator_call_ActionPoints {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_ActionPoints(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_ActionPoints

// @f4 0x140699180
namespace ns_lambda_b4f61d57_operator_call_ActionPoints {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_ActionPoints(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_ActionPoints

// @f4 0x1406991e0
namespace ns_lambda_8070c6ed_operator_call_ActionPoints {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_operator_call_ActionPoints(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_ActionPoints

// @f4 0x140699220
namespace ns_ActionPoints_GetAttackAction {
// Maps 0 to 0, 5-6 to 2, 7 and 9 to 4, the other values up to 11 to 1, and anything above 11 to 12.
// src: reasoned name
// What the values stand for is not known yet.
int MapCategoryToGroup(int value)
{
    if ((unsigned int)value <= 11) {
        switch (value) {
        case 0:
            return 0;
        case 5:
        case 6:
            return 2;
        case 7:
        case 9:
            return 4;
        default:
            return 1;
        }
    }
    return 12;
}
}   // namespace ns_ActionPoints_GetAttackAction

// @f4 0x140699260
namespace ns_ActionPoints_GetBaseActionPoints {
struct ActionPoints_GetBaseActionPoints_Entry
{
    uint64_t unk00;
    float    value; // 0x08
};

extern ActionPoints_GetBaseActionPoints_Entry* pActionPointsMap[12];

// Reasoned: the value of one of the 12 table entries, 0 when out of range.
float ActionPoints_GetBaseActionPoints(int32_t index)
{
    if ((uint32_t)index <= 11)
        return pActionPointsMap[index]->value;
    return 0.0f;
}
}   // namespace ns_ActionPoints_GetBaseActionPoints

// @f4 0x140699290
namespace ns_ActionPoints_GetActionPoints {
struct Entry {
    uint8_t pad0[0x8];
    float scale;
};

extern Entry* pActionPointsMap[];

void ActionPoints_AdjustActionPoints(int32_t index, float scale, uint32_t a, uint32_t b);

void ActionPoints_GetActionPoints(int32_t index, uint8_t a, uint8_t b)
{
    float scale = 0.0f;
    if ((uint32_t)index <= 0xb)
    {
        scale = pActionPointsMap[index]->scale;
    }
    ActionPoints_AdjustActionPoints(index, scale, a, b);
}
}   // namespace ns_ActionPoints_GetActionPoints

// @f4 0x1406992c0
namespace ns_ActionPoints_GetWeaponAttackActionPoints {
// The reference-counted instance data at +0x08.  src: PDB 1.10.155
struct InstanceData
{
    virtual void dtr_TBO_InstanceData(__int64 flags) = 0; // +0x00
    uint32_t     refCount; // +0x08
    uint8_t      pad00c[0xe8];
    float        actionPoints; // +0xf4
};

// The object at +0x00.  src: reasoned name
struct WeaponInstance
{
    uint8_t pad000[0x28c];
    float   actionPoints; // +0x28c
    uint8_t pad290[0x3f];
    int8_t  action; // +0x2cf
};

// The weapon with its two nodes.  src: reasoned name
struct Weapon
{
    WeaponInstance* object;       // +0x00
    InstanceData*   instanceData; // +0x08
};

extern "C" float fActionPointsAttackUnarmed_uValue_str;

extern "C" float ActionPoints_AdjustActionPoints(int mode, float value, int vats, int special);

// Returns the action points for the selected weapon action and releases the instance data.  src: PDB 1.10.155
float GetWeaponAttackActionPoints(Weapon* self, uint8_t vats, uint8_t special)
{
    WeaponInstance* object = self->object;

    float value;
    if (object != nullptr)
    {
        InstanceData* data = self->instanceData;
        if (data != nullptr)
            value = data->actionPoints;
        else
            value = object->actionPoints;
    }
    else
        value = fActionPointsAttackUnarmed_uValue_str;

    int32_t kind = self->object != nullptr ? self->object->action : 0;
    int32_t mode = 12;

    if ((uint32_t)kind <= 11)
    {
        if (kind != 0)
        {
            if (kind <= 4 || (kind > 6 && ((kind - 7) & ~2) != 0))
                mode = 1;
            else if (kind <= 6)
                mode = 2;
            else
                mode = 4;
        }
        else
            mode = 0;
    }

    float result = ActionPoints_AdjustActionPoints(mode, value, vats, special);

    InstanceData* data = self->instanceData;
    if (data != nullptr)
    {
        if (_InterlockedDecrement((long*)&data->refCount) == 0)
            data->dtr_TBO_InstanceData(1);
    }

    return result;
}
}   // namespace ns_ActionPoints_GetWeaponAttackActionPoints

// @f4 0x140699520
namespace ns_ActionPoints_IsAttackAction {
bool ActionPoints_IsAttackAction(unsigned int value)
{
    return value <= 0x4u;
}
}   // namespace ns_ActionPoints_IsAttackAction

// @f4 0x140699530
namespace ns_ActionPoints_IsMeleeAttackAction {
bool ActionPoints_IsMeleeAttackAction(unsigned int value)
{
    return value <= 0x2u;
}
}   // namespace ns_ActionPoints_IsMeleeAttackAction

// @f4 0x140699540
namespace ns_lambda_2d731dcd_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_2d731dcd_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_2d731dcd_ctor

// @f4 0x140699550
namespace ns_lambda_2d731dcd_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2d731dcd_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_2d731dcd_operator_call

// @f4 0x1406995d0
namespace ns_lambda_6826f20d_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6826f20d_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_6826f20d_operator_call

// @f4 0x140699660
namespace ns_lambda_beb25cb6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_beb25cb6_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_beb25cb6_operator_call

// @f4 0x140699680
namespace ns_lambda_beb25cb6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_beb25cb6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_beb25cb6_helper_func_cdecl

// @f4 0x1406996d0
namespace ns_lambda_f4dc0614_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_f4dc0614_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_f4dc0614_operator_call

// @f4 0x140699720
namespace ns_lambda_f4dc0614_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f4dc0614_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f4dc0614_helper_func_cdecl
