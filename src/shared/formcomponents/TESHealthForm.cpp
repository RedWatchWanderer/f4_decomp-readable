// Functions of shared/formcomponents/TESHealthForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14015ac40
namespace ns_TESHealthForm_InitializeDataComponent {
struct Object
{
    void TESHealthForm_InitializeDataComponent();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0x64.
void Object::TESHealthForm_InitializeDataComponent()
{
    value = 0x64;
}
}   // namespace ns_TESHealthForm_InitializeDataComponent

// @f4 0x14015ac50
namespace ns_TESHealthForm_ClearDataComponent {
// Does nothing (an empty override or callback).
void TESHealthForm_ClearDataComponent()
{
}
}   // namespace ns_TESHealthForm_ClearDataComponent

// @f4 0x14015ac60
namespace ns_TESHealthForm_CopyComponent {
// Copies the health of another health component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESHealthForm), health after CommonLibF4 FormComponents.h
class TESHealthForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    uint32_t health;   // 08
};

void TESHealthForm::CopyComponent(BaseFormComponent* copy)
{
    TESHealthForm* other = dynamic_cast<TESHealthForm*>(copy);
    if (other)
        health = other->health;
}
}   // namespace ns_TESHealthForm_CopyComponent

// @f4 0x14015acb0
namespace ns_TESHealthForm_GetFormHealth {
// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;  // +0x1a

    uint32_t GetFormType() const { return formType; }
};

// src: RTTI
class TESHealthForm {
public:
    virtual ~TESHealthForm();

    uint32_t health;  // +0x08
};

// src: RTTI
class TESObjectARMO : public TESForm {
public:
    uint8_t unk020[0x29c - 0x20];
    uint32_t health;  // +0x29c
};

// src: RTTI
class TESAmmo : public TESForm {
public:
    uint8_t unk020[0x168 - 0x20];
    uint32_t health;  // +0x168
};

// src: RTTI
class TBO_InstanceData {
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
    virtual uint32_t GetHealth();
};

uint32_t TESHealthForm_GetFormHealth(TESForm* form, TBO_InstanceData* instance) {
    uint32_t health = instance ? instance->GetHealth() : 0;
    if (!health && form) {
        switch (form->GetFormType()) {
        case 0x1d:  // ARMO
            health = static_cast<TESObjectARMO*>(form)->health;
            break;
        case 0x2c:  // AMMO
            health = static_cast<TESAmmo*>(form)->health;
            break;
        default: {
            TESHealthForm* healthForm = dynamic_cast<TESHealthForm*>(form);
            if (healthForm)
                health = healthForm->health;
        }
        }
    }
    return health;
}
}   // namespace ns_TESHealthForm_GetFormHealth

// @f4 0x14015ad70
namespace ns_TESHealthForm_lambda_fdc99547_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESHealthForm_lambda_fdc99547_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESHealthForm_lambda_fdc99547_operator_call

// @f4 0x14015ae00
namespace ns_TESHealthForm_lambda_3eceb5c6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESHealthForm_lambda_3eceb5c6_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESHealthForm_lambda_3eceb5c6_operator_call

// @f4 0x14015ae20
namespace ns_TESHealthForm_lambda_3eceb5c6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESHealthForm_lambda_3eceb5c6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESHealthForm_lambda_3eceb5c6_helper_func_cdecl

// @f4 0x14015ae50
namespace ns_TESHealthForm_scalar_deleting_dtor {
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
void* TESHealthForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_TESHealthForm_scalar_deleting_dtor

// @f4 0x1429ac160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm

// @f4 0x142b57d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm
