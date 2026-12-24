// Functions of shared/formcomponents/BGSNativeTerminalForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1400544c0
namespace ns_BGSNativeTerminalForm_ctor {
class BGSNativeTerminalForm;
extern void (*BGSNativeTerminalForm_ctor_data)(BGSNativeTerminalForm*);
class BGSNativeTerminalForm {
public:
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();

};

// src: RTTI for BGSNativeTerminalForm; initializes the component state.
BGSNativeTerminalForm::BGSNativeTerminalForm()
{
    BGSNativeTerminalForm_ctor_data(this);
}
}   // namespace ns_BGSNativeTerminalForm_ctor

// @f4 0x1400544f0
namespace ns_BGSNativeTerminalForm_InitializeDataComponent {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BGSNativeTerminalForm_InitializeDataComponent(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace ns_BGSNativeTerminalForm_InitializeDataComponent

// @f4 0x140054500
namespace ns_BGSNativeTerminalForm_ClearDataComponent {
void BGSNativeTerminalForm_ClearDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace ns_BGSNativeTerminalForm_ClearDataComponent

// @f4 0x140054510
namespace ns_BGSNativeTerminalForm_InitComponent {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSTerminal_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSNativeTerminalForm_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSTerminal_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            if (!(callResult881 != 0)) {
                *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult881;
            }
        }
    }
}
}   // namespace ns_BGSNativeTerminalForm_InitComponent

// @f4 0x140054590
namespace ns_BGSNativeTerminalForm_CopyComponent_BaseFormComponent {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSNativeTerminalForm_RTTI_Type_Descriptor[];
extern unsigned char BaseFormComponent_RTTI_Type_Descriptor[];

void BGSNativeTerminalForm_CopyComponent_BaseFormComponent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(BaseFormComponent_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSNativeTerminalForm_RTTI_Type_Descriptor), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    return;
}
}   // namespace ns_BGSNativeTerminalForm_CopyComponent_BaseFormComponent

// @f4 0x1400545e0
namespace ns_BGSNativeTerminalForm_CopyComponent_BaseFormComponent_TESForm {
struct FormComponent {
    virtual void Initialize();
    virtual uint32_t GetComponentType() const;
};

struct NativeTerminalForm : FormComponent {
    void* terminal;
    void BGSNativeTerminalForm_CopyComponent_BaseFormComponent_TESForm(const FormComponent* source);
};

void NativeTerminalForm::BGSNativeTerminalForm_CopyComponent_BaseFormComponent_TESForm(const FormComponent* source)
{
    if (source) {
        const uint32_t sourceType = source->GetComponentType();
        if (sourceType == GetComponentType())
            terminal = static_cast<const NativeTerminalForm*>(source)->terminal;
    }
}
}   // namespace ns_BGSNativeTerminalForm_CopyComponent_BaseFormComponent_TESForm

// @f4 0x140054650
namespace ns_lambda_af47a19a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_af47a19a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_af47a19a_operator_call

// @f4 0x1400546d0
namespace ns_lambda_d640e40f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d640e40f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_d640e40f_operator_call

// @f4 0x140054780
namespace ns_lambda_9cc23f7b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9cc23f7b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_9cc23f7b_operator_call

// @f4 0x1400547d0
namespace ns_lambda_9cc23f7b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9cc23f7b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_9cc23f7b_helper_func_cdecl

// @f4 0x140054850
namespace ns_lambda_351b1729_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_351b1729_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_351b1729_operator_call

// @f4 0x140054870
namespace ns_lambda_351b1729_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_351b1729_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_351b1729_helper_func_cdecl

// @f4 0x1400548c0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSTerminal_DEFINED")
namespace ns_TESForm_InitItemTT_BGSTerminal_TESForm_DefaultFormIDResolver_BGSTerminal {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSTerminal_DEFINED
#define F4_FORM_REFERENCE_BGSTerminal_DEFINED
class BGSTerminal : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSTerminal_TESForm_DefaultFormIDResolver_BGSTerminal(FormReference<BGSTerminal>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSTerminal*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSTerminal_TESForm_DefaultFormIDResolver_BGSTerminal
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSTerminal_DEFINED")

// @f4 0x140054950
namespace ns_TESForm_DefaultFormIDResolver_BGSTerminal_operator_call {
class BGSTerminal : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks up the form by ID and returns it when it is a terminal.
BGSTerminal* TESForm_DefaultFormIDResolver_BGSTerminal_operator_call(void* self, const uint32_t* formID)
{
    return dynamic_cast<BGSTerminal*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSTerminal_operator_call

// @f4 0x140054980
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSNativeTerminalForm_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSNativeTerminalForm_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSNativeTerminalForm_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1400549d0
namespace ns_BGSNativeTerminalForm_GetFormComponentType {
class BGSNativeTerminalForm;

unsigned int BGSNativeTerminalForm_GetFormComponentType(const BGSNativeTerminalForm*)
{
    return 0x52544e43u;
}
}   // namespace ns_BGSNativeTerminalForm_GetFormComponentType
