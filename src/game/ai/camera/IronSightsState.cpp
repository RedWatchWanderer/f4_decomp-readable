// Functions of game/ai/camera/IronSightsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141248420
namespace ns_IronSightsState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool IronSightsState_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_IronSightsState_lambda_3917b636_operator_call

// @f4 0x141248470
namespace ns_IronSightsState_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IronSightsState_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_IronSightsState_lambda_4b841932_operator_call

// @f4 0x1412484c0
namespace ns_IronSightsState_dtor {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void IronSightsState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::IronSightsState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace ns_IronSightsState_dtor

// @f4 0x1412484e0
namespace ns_IronSightsState_Begin {
extern void* pPlayer_2;
void PlayerCharacter_Show1stPerson(void*, unsigned char);

void IronSightsState_Begin()
{
    PlayerCharacter_Show1stPerson(pPlayer_2, 1);
}
}   // namespace ns_IronSightsState_Begin

// @f4 0x141248650
namespace ns_IronSightsState_GetRotation {
struct NiMatrix33
{
    float m[3][3];
};

struct Transform
{
    NiMatrix33 rotate;
    NiPoint3 translate;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Transform* transform;
};

extern uint32_t NiQuaternion_IDENTITY;
extern uint32_t NiQuaternion_IDENTITY_m_fX;
extern uint32_t NiQuaternion_IDENTITY_m_fY;
extern uint32_t NiQuaternion_IDENTITY_m_fZ;

void NiQuaternion_FromRotation(NiMatrix33* out, const Transform* transform);

void IronSightsState_GetRotation(Node* node, NiMatrix33* out)
{
    Transform* transform = node->transform;
    if (transform != 0)
    {
        NiQuaternion_FromRotation(out, (const Transform*)((uint8_t*)transform + 0x70));
        return;
    }

    uint32_t* dst = (uint32_t*)out;
    dst[0] = NiQuaternion_IDENTITY;
    dst[1] = NiQuaternion_IDENTITY_m_fX;
    dst[2] = NiQuaternion_IDENTITY_m_fY;
    dst[3] = NiQuaternion_IDENTITY_m_fZ;
}
}   // namespace ns_IronSightsState_GetRotation

// @f4 0x1412486a0
namespace ns_IronSightsState_GetTranslation {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IronSightsState_GetTranslation(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0xA0));
        *reinterpret_cast<uint32_t*>(arg1) = value5;
        uint32_t value6 = *reinterpret_cast<uint32_t*>((value1 + 0xA4));
        *reinterpret_cast<uint32_t*>((arg1 + 0x4)) = value6;
        uint32_t value7 = *reinterpret_cast<uint32_t*>((value1 + 0xA8));
        *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = value7;
        return;
    }
    float value2 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg1) = value2;
    float value3 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>((arg1 + 0x4)) = value3;
    float value4 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>((arg1 + 0x8)) = value4;
}
}   // namespace ns_IronSightsState_GetTranslation

// @f4 0x141248700
namespace ns_IronSightsState_lambda_ed84fbdb_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* IronSightsState_lambda_ed84fbdb_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_IronSightsState_lambda_ed84fbdb_ctor

// @f4 0x141248710
namespace ns_IronSightsState_lambda_ed84fbdb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool IronSightsState_lambda_ed84fbdb_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_IronSightsState_lambda_ed84fbdb_operator_call

// @f4 0x141248790
namespace ns_IronSightsState_lambda_c8101800_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool IronSightsState_lambda_c8101800_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_IronSightsState_lambda_c8101800_operator_call

// @f4 0x141248820
namespace ns_IronSightsState_lambda_e336b7f8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool IronSightsState_lambda_e336b7f8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_IronSightsState_lambda_e336b7f8_operator_call

// @f4 0x141248840
namespace ns_IronSightsState_lambda_e336b7f8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool IronSightsState_lambda_e336b7f8_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_IronSightsState_lambda_e336b7f8_helper_func_cdecl

// @f4 0x141248890
namespace ns_IronSightsState_lambda_c961256b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IronSightsState_lambda_c961256b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_IronSightsState_lambda_c961256b_operator_call

// @f4 0x1412488e0
namespace ns_IronSightsState_lambda_c961256b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool IronSightsState_lambda_c961256b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_IronSightsState_lambda_c961256b_helper_func_cdecl

// @f4 0x142ac4360
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState

// @f4 0x142ac4390
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_IronSightsState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_IronSightsState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_IronSightsState

// @f4 0x142ac43a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState

// @f4 0x142ac43b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState

// @f4 0x142ac43c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState

// @f4 0x142ac43d0
namespace ns_init_DEG_15_IronSightsState {
extern float DEG_1_IronSightsState;
extern float real_41700000;
extern float DEG_15_IronSightsState;

void init_DEG_15_IronSightsState()
{
	DEG_15_IronSightsState = real_41700000 * DEG_1_IronSightsState;
}
}   // namespace ns_init_DEG_15_IronSightsState

// @f4 0x142ac43f0
namespace ns_init_DEG_1_IronSightsState {
extern float DEG_TO_RAD_IronSightsState;
extern float DEG_1_IronSightsState;

void init_DEG_1_IronSightsState()
{
    DEG_1_IronSightsState = DEG_TO_RAD_IronSightsState;
}
}   // namespace ns_init_DEG_1_IronSightsState

// @f4 0x142ac4410
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_IronSightsState {
extern unsigned char EmptyIdentifierSC_IronSightsState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_IronSightsState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_IronSightsState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_IronSightsState

// @f4 0x142ac4420
namespace ns_init_bhkConvert_fBS2HkScaleSC_IronSightsState {
extern float fHk2BSScaleSC_IronSightsState;
extern float fBS2HkScaleSC_IronSightsState;

float init_bhkConvert_fBS2HkScaleSC_IronSightsState()
{
    fBS2HkScaleSC_IronSightsState = 1.0f / fHk2BSScaleSC_IronSightsState;
    return 1.0f / fHk2BSScaleSC_IronSightsState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_IronSightsState

// @f4 0x142ac4440
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IronSightsState {
extern float DEG_15_IronSightsState;
extern float fMaxAngleToConsiderForwardC_IronSightsState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_IronSightsState()
{
    fMaxAngleToConsiderForwardC_IronSightsState = DEG_15_IronSightsState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IronSightsState

// @f4 0x142ac4460
namespace ns_init_Movement_Constants_fSmallAngleS_IronSightsState {
extern float DEG_1_IronSightsState;
extern float fSmallAngleS_IronSightsState;

void init_Movement_Constants_fSmallAngleS_IronSightsState()
{
    fSmallAngleS_IronSightsState = DEG_1_IronSightsState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_IronSightsState

// @f4 0x142ac4480
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IronSightsState {
extern float DEG_1_IronSightsState;
extern float fSmallAngleSpeedS_IronSightsState;

void init_Movement_Constants_fSmallAngleSpeedS_IronSightsState()
{
    fSmallAngleSpeedS_IronSightsState = DEG_1_IronSightsState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IronSightsState

// @f4 0x142ac44a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_IronSightsState {
extern float fBS2HkScaleSC_IronSightsState;
extern float vBS2HkScaleSC_IronSightsState;
extern float vBS2HkScaleSC_m128_f32_1_IronSightsState;
extern float vBS2HkScaleSC_m128_f32_2_IronSightsState;

void init_bhkConvert_vBS2HkScaleSC_IronSightsState()
{
	vBS2HkScaleSC_IronSightsState = fBS2HkScaleSC_IronSightsState;
	vBS2HkScaleSC_m128_f32_1_IronSightsState = fBS2HkScaleSC_IronSightsState;
	vBS2HkScaleSC_m128_f32_2_IronSightsState = fBS2HkScaleSC_IronSightsState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_IronSightsState

// @f4 0x142ac44d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_IronSightsState {
extern float fHk2BSScaleSC_IronSightsState;
extern float vHk2BSScaleSC_IronSightsState;
extern float vHk2BSScaleSC_m128_f32_1_IronSightsState;
extern float vHk2BSScaleSC_m128_f32_2_IronSightsState;

void init_bhkConvert_vHk2BSScaleSC_IronSightsState()
{
	vHk2BSScaleSC_IronSightsState = fHk2BSScaleSC_IronSightsState;
	vHk2BSScaleSC_m128_f32_1_IronSightsState = fHk2BSScaleSC_IronSightsState;
	vHk2BSScaleSC_m128_f32_2_IronSightsState = fHk2BSScaleSC_IronSightsState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_IronSightsState

// @f4 0x142bef240
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_IronSightsState

// @f4 0x142bef2a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_IronSightsState

// @f4 0x142bef2b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_IronSightsState

// @f4 0x142bef2c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_IronSightsState
