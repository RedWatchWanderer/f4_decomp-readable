// Functions of shared/formcomponents/TESRaceForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140164c40
namespace ns_TESRaceForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRaceForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESRaceForm_lambda_3917b636_operator_call

// @f4 0x140164c90
namespace ns_TESRaceForm_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRaceForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESRaceForm_lambda_4b841932_operator_call

// @f4 0x140164ce0
namespace ns_TESRaceForm_ctor {
extern void* TESRaceForm_vftable[];

void** TESRaceForm_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESRaceForm_vftable;
	return apThis;
}
}   // namespace ns_TESRaceForm_ctor

// @f4 0x140164d00
namespace ns_TESRaceForm_InitializeDataComponent {
void TESRaceForm_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace ns_TESRaceForm_InitializeDataComponent

// @f4 0x140164d10
namespace ns_TESRaceForm_ClearDataComponent {
// Does nothing (an empty override or callback).
void TESRaceForm_ClearDataComponent()
{
}
}   // namespace ns_TESRaceForm_ClearDataComponent

// @f4 0x140164d20
namespace ns_TESRaceForm_CopyComponent {
// src: FO4 RTTI identifies BaseFormComponent and TESRaceForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class TESRaceForm:public BaseFormComponent{public:void* race;void CopyComponent(BaseFormComponent*);};void TESRaceForm::CopyComponent(BaseFormComponent* value){TESRaceForm* other=dynamic_cast<TESRaceForm*>(value);if(other)race=other->race;}
}   // namespace ns_TESRaceForm_CopyComponent

// @f4 0x140164d70
namespace ns_TESRaceForm_InitComponent {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_73)(uint64_t);

extern unsigned char TESRace_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void TESRaceForm_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        outputValue1 = value231;
        const uint64_t callResult361 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
        TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
        const uint32_t value541 = outputValue1;
        const uint64_t callResult581 = TESForm_GetFormByNumericID(value541);
        const uint64_t callResult901 = RTDynamicCast(callResult581, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESRace_RTTI_Type_Descriptor), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult901;
        if (!(callResult901 != 0)) {
            if (!(arg2 == 0)) {
                const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback_73*>(value1091 + 0x1c8))(arg2);
            }
        }
    }
}
}   // namespace ns_TESRaceForm_InitComponent

// @f4 0x140164e30
namespace ns_TESRaceForm_GetFormRace {
extern "C" void* TESRaceForm_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* dstType, int flag);

extern "C" void* TESRaceForm_GetFormRace(void* obj)
{
    void* result = RTDynamicCast(obj, nullptr, &TESForm_RTTI_Type_Descriptor, &TESRaceForm_RTTI_Type_Descriptor, 0);
    if (result != nullptr) {
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
    }
    return nullptr;
}
}   // namespace ns_TESRaceForm_GetFormRace

// @f4 0x140164e70
namespace ns_TESRaceForm_GetFormRaceEditorID {
extern "C" void* TESRaceForm_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;
extern "C" void* str_empty;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);

extern "C" void* TESRaceForm_GetFormRaceEditorID(void* obj)
{
    void* p = RTDynamicCast(obj, nullptr, &TESForm_RTTI_Type_Descriptor, &TESRaceForm_RTTI_Type_Descriptor, 0);
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (q != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(q);
            return reinterpret_cast<void*(*)(void*)>(vtbl[0x3a])(q);
        }
    }
    return &str_empty;
}
}   // namespace ns_TESRaceForm_GetFormRaceEditorID

// @f4 0x140164ec0
namespace ns_TESRaceForm_SwitchRace {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
};
bool TESRaceForm_SwitchRace(Record* record, unsigned __int64 value)
{
    record->unk08 = value;
    return true;
}
}   // namespace ns_TESRaceForm_SwitchRace

// @f4 0x140164ed0
namespace ns_TESRaceForm_lambda_5f87a540_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESRaceForm_lambda_5f87a540_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESRaceForm_lambda_5f87a540_ctor

// @f4 0x140164ee0
namespace ns_TESRaceForm_lambda_5f87a540_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRaceForm_lambda_5f87a540_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESRaceForm_lambda_5f87a540_operator_call

// @f4 0x140164f60
namespace ns_TESRaceForm_lambda_fa3fd6e2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRaceForm_lambda_fa3fd6e2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESRaceForm_lambda_fa3fd6e2_operator_call

// @f4 0x140164ff0
namespace ns_TESRaceForm_lambda_c3fb9ffe_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRaceForm_lambda_c3fb9ffe_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESRaceForm_lambda_c3fb9ffe_operator_call

// @f4 0x140165010
namespace ns_TESRaceForm_lambda_c3fb9ffe_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRaceForm_lambda_c3fb9ffe_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESRaceForm_lambda_c3fb9ffe_helper_func_cdecl

// @f4 0x140165060
namespace ns_TESRaceForm_lambda_e98fecad_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRaceForm_lambda_e98fecad_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESRaceForm_lambda_e98fecad_operator_call

// @f4 0x1401650b0
namespace ns_TESRaceForm_lambda_e98fecad_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRaceForm_lambda_e98fecad_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESRaceForm_lambda_e98fecad_helper_func_cdecl

// @f4 0x140165120
namespace ns_TESRaceForm_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRaceForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BaseFormComponent_vftable;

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
}   // namespace ns_TESRaceForm_scalar_deleting_dtor

// @f4 0x1429acc20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm

// @f4 0x1429acc30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm

// @f4 0x1429acc40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm

// @f4 0x1429acc50
namespace ns_init_DEG_15_TESRaceForm {
extern float DEG_1_TESRaceForm;
extern float DEG_15_TESRaceForm;

// Derives one global setting from another at startup.
void init_DEG_15_TESRaceForm()
{
    DEG_15_TESRaceForm = DEG_1_TESRaceForm * 15.0f;
}
}   // namespace ns_init_DEG_15_TESRaceForm

// @f4 0x1429acc70
namespace ns_init_DEG_1_TESRaceForm {
extern float DEG_TO_RAD_TESRaceForm;
extern float DEG_1_TESRaceForm;

void init_DEG_1_TESRaceForm()
{
    DEG_1_TESRaceForm = DEG_TO_RAD_TESRaceForm;
}
}   // namespace ns_init_DEG_1_TESRaceForm

// @f4 0x1429acc90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESRaceForm {
extern unsigned char EmptyIdentifierSC_TESRaceForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESRaceForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESRaceForm, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESRaceForm

// @f4 0x1429acca0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESRaceForm {
extern float DEG_15_TESRaceForm;
extern float fMaxAngleToConsiderForwardC_TESRaceForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESRaceForm()
{
    fMaxAngleToConsiderForwardC_TESRaceForm = DEG_15_TESRaceForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESRaceForm

// @f4 0x1429accc0
namespace ns_init_Movement_Constants_fSmallAngleS_TESRaceForm {
extern float DEG_1_TESRaceForm;
extern float fSmallAngleS_TESRaceForm;

void init_Movement_Constants_fSmallAngleS_TESRaceForm()
{
    fSmallAngleS_TESRaceForm = DEG_1_TESRaceForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESRaceForm

// @f4 0x1429acce0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESRaceForm {
extern float DEG_1_TESRaceForm;
extern float fSmallAngleSpeedS_TESRaceForm;

void init_Movement_Constants_fSmallAngleSpeedS_TESRaceForm()
{
    fSmallAngleSpeedS_TESRaceForm = DEG_1_TESRaceForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESRaceForm

// @f4 0x142b583f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRaceForm

// @f4 0x142b58400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRaceForm

// @f4 0x142b58410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRaceForm
