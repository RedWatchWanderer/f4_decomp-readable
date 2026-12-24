// Functions of shared/formcomponents/TESEnchantableForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140150420
namespace ns_TESEnchantableForm_ctor {
extern void* TESEnchantableForm_vftable[]; // ??_7TESEnchantableForm@@6B@

class TESEnchantableForm {
public:
    TESEnchantableForm* TESEnchantableForm_ctor();

    void**   vtable;      // 0x00
    void*    enchantment; // 0x08
    uint32_t castingType; // 0x10
};

TESEnchantableForm* TESEnchantableForm::TESEnchantableForm_ctor()
{
    castingType = 3;
    vtable = TESEnchantableForm_vftable;
    memset(&enchantment, 0, 8);
    return this;
}
}   // namespace ns_TESEnchantableForm_ctor

// @f4 0x140150450
namespace ns_TESEnchantableForm_InitializeDataComponent {
// Sets an enchantable-form component's data to its defaults: no enchantment, casting type 3, no amount.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class EnchantmentItem;

// src: RTTI (TESEnchantableForm)
class TESEnchantableForm
{
public:
    virtual ~TESEnchantableForm();

    void TESEnchantableForm_InitializeDataComponent();

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::TESEnchantableForm_InitializeDataComponent()
{
    castingType = 3;
    amountOfEnchantment = 0;
    formEnchanting = 0;
}
}   // namespace ns_TESEnchantableForm_InitializeDataComponent

// @f4 0x140150470
namespace ns_TESEnchantableForm_ClearDataComponent {
// Does nothing (an empty override or callback).
void TESEnchantableForm_ClearDataComponent()
{
}
}   // namespace ns_TESEnchantableForm_ClearDataComponent

// @f4 0x140150480
namespace ns_TESEnchantableForm_InitComponent {
class EnchantmentItem : public TESForm
{
};
struct FormOperations
{
    void* baseOperations[57];
    void (*ResolveMissingEnchantment)(TESForm* form);
};
struct PluginFile;
struct EnchantmentSlot
{
    void* vtable;
    union
    {
        uintptr_t serializedFormId;
        EnchantmentItem* enchantment;
    };
};

PluginFile* TESForm_GetFile(TESForm* form, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool EnchantmentItem_IsValidEnchantForObject(EnchantmentItem* enchantment, TESForm* form);

void TESEnchantableForm_InitComponent(EnchantmentSlot* slot, TESForm* form)
{
    if (slot->serializedFormId)
    {
        uint32_t formId = static_cast<uint32_t>(slot->serializedFormId);
        if (form)
        {
            PluginFile* file = TESForm_GetFile(form, -1);
            TESForm_AddCompileIndex(&formId, file);
        }
        slot->enchantment = dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(formId));
        if (!slot->enchantment && form)
        {
            const FormOperations* operations = *reinterpret_cast<const FormOperations* const*>(form);
            operations->ResolveMissingEnchantment(form);
        }
        if (slot->enchantment && form && !EnchantmentItem_IsValidEnchantForObject(slot->enchantment, form))
            slot->enchantment = 0;
    }
}
}   // namespace ns_TESEnchantableForm_InitComponent

// @f4 0x140150540
namespace ns_TESEnchantableForm_CopyComponent {
// Copies the enchantment, its amount and the casting type of another enchantable-form component, when the other
// component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class EnchantmentItem;

// src: RTTI (TESEnchantableForm); its slot and fields after CommonLibF4 FormComponents.h.
class TESEnchantableForm : public BaseFormComponent
{
public:
    virtual int GetCastingType() const;   // slot 07

    void TESEnchantableForm_CopyComponent(BaseFormComponent* copy);

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::TESEnchantableForm_CopyComponent(BaseFormComponent* copy)
{
    TESEnchantableForm* form = dynamic_cast<TESEnchantableForm*>(copy);
    if (form)
    {
        formEnchanting = form->formEnchanting;
        amountOfEnchantment = form->amountOfEnchantment;
        castingType = static_cast<uint16_t>(form->GetCastingType());
    }
}
}   // namespace ns_TESEnchantableForm_CopyComponent

// @f4 0x1401505a0
namespace ns_TESEnchantableForm_GetFormEnchanting {
extern "C" void* TESEnchantableForm_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* ExtraDataList_GetEnchantment(void* self);

extern "C" void* TESEnchantableForm_GetFormEnchanting(void* self, void* arg)
{
    void* rbx = nullptr;
    void* rax = RTDynamicCast(self, nullptr, &TESForm_RTTI_Type_Descriptor, &TESEnchantableForm_RTTI_Type_Descriptor, 0);
    if (rax != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (arg != nullptr) {
        return ExtraDataList_GetEnchantment(arg);
    }
    return rbx;
}
}   // namespace ns_TESEnchantableForm_GetFormEnchanting

// @f4 0x140150610
namespace ns_TESEnchantableForm_GetFormBaseCharge {
// addr: 0x140150610
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];

struct EnchantableFormData_140150610 {
    uint8_t unk00[0x12];
    uint16_t enchantmentId;
};

uint16_t ExtraDataList_GetBaseCharge(void* form);

uint16_t TESEnchantableForm_GetFormBaseCharge(void* form, void* fallback)
{
    uint16_t enchantmentId = 0;
    EnchantableFormData_140150610* enchantable =
        (EnchantableFormData_140150610*)__RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, TESEnchantableForm_RTTI_Type_Descriptor, 0);
    if (enchantable != 0) {
        enchantmentId = enchantable->enchantmentId;
    }
    if (enchantmentId == 0 && fallback != 0) {
        return ExtraDataList_GetBaseCharge(fallback);
    }
    return enchantmentId;
}
}   // namespace ns_TESEnchantableForm_GetFormBaseCharge

// @f4 0x140150690
namespace ns_TESEnchantableForm_lambda_4ec82376_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEnchantableForm_lambda_4ec82376_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESEnchantableForm_lambda_4ec82376_operator_call

// @f4 0x140150710
namespace ns_TESEnchantableForm_lambda_2421dda6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEnchantableForm_lambda_2421dda6_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESEnchantableForm_lambda_2421dda6_operator_call

// @f4 0x1401507a0
namespace ns_TESEnchantableForm_lambda_c20a0e6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESEnchantableForm_lambda_c20a0e6e_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESEnchantableForm_lambda_c20a0e6e_operator_call

// @f4 0x1401507c0
namespace ns_TESEnchantableForm_lambda_c20a0e6e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESEnchantableForm_lambda_c20a0e6e_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESEnchantableForm_lambda_c20a0e6e_helper_func_cdecl

// @f4 0x1401507f0
namespace ns_TESEnchantableForm_lambda_6e8c59af_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEnchantableForm_lambda_6e8c59af_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESEnchantableForm_lambda_6e8c59af_operator_call

// @f4 0x140150840
namespace ns_TESEnchantableForm_lambda_6e8c59af_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEnchantableForm_lambda_6e8c59af_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESEnchantableForm_lambda_6e8c59af_helper_func_cdecl

// @f4 0x1401508b0
namespace ns_TESEnchantableForm_scalar_deleting_dtor {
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
void* TESEnchantableForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_TESEnchantableForm_scalar_deleting_dtor

// @f4 0x140150900
namespace ns_TESEnchantableForm_GetCastingType {
class TESEnchantableForm {
public:
    uint32_t TESEnchantableForm_GetCastingType() const;
};

uint32_t TESEnchantableForm::TESEnchantableForm_GetCastingType() const
{
    return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const unsigned char*>(this) + 0x10);
}
}   // namespace ns_TESEnchantableForm_GetCastingType

// @f4 0x140150910
namespace ns_TESEnchantableForm_QBaseCharge {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int TESEnchantableForm_QBaseCharge(UnkObject* self) {
    return self->unk12;
}
}   // namespace ns_TESEnchantableForm_QBaseCharge

// @f4 0x140150920
namespace ns_TESEnchantableForm_QBaseEnchanting {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* TESEnchantableForm_QBaseEnchanting(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_TESEnchantableForm_QBaseEnchanting

// @f4 0x140150930
namespace ns_TESEnchantableForm_SetBaseCharge {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

void TESEnchantableForm_SetBaseCharge(UnkObject* self, uint16_t value) {
    self->unk12 = value;
}
}   // namespace ns_TESEnchantableForm_SetBaseCharge

// @f4 0x140150940
namespace ns_TESEnchantableForm_SetBaseEnchanting {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void TESEnchantableForm_SetBaseEnchanting(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace ns_TESEnchantableForm_SetBaseEnchanting

// @f4 0x140150950
namespace ns_TESEnchantableForm_SetCastingType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

void TESEnchantableForm_SetCastingType(UnkObject* self, uint16_t value) {
    self->unk10 = value;
}
}   // namespace ns_TESEnchantableForm_SetCastingType

// @f4 0x1429abdb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm

// @f4 0x1429abdc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm

// @f4 0x142b57b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm

// @f4 0x142b57ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm
