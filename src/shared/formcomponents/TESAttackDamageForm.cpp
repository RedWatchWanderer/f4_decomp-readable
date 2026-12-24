// Functions of shared/formcomponents/TESAttackDamageForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x14014d290
namespace ns_TESAttackDamageForm_InitializeDataComponent {
struct Self14014d290 {
    void* f000;
    unsigned short value;
};

// src: reasoned - clears the word at 0x8
void TESAttackDamageForm_InitializeDataComponent(Self14014d290* self)
{
    self->value = 0;
}
}   // namespace ns_TESAttackDamageForm_InitializeDataComponent

// @f4 0x14014d2a0
namespace ns_TESAttackDamageForm_ClearDataComponent {
// Does nothing (an empty override or callback).
void TESAttackDamageForm_ClearDataComponent()
{
}
}   // namespace ns_TESAttackDamageForm_ClearDataComponent

// @f4 0x14014d2b0
namespace ns_TESAttackDamageForm_CopyComponent {
// Copies the attack damage value of another attack damage component.
// Written from the game's code with CommonLibF4's names.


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

// src: RTTI (TESAttackDamageForm); its field is named by its offset
class TESAttackDamageForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    uint16_t unknown008;   // 08
};

void TESAttackDamageForm::CopyComponent(BaseFormComponent* copy)
{
    TESAttackDamageForm* other = dynamic_cast<TESAttackDamageForm*>(copy);
    if (other)
        unknown008 = other->unknown008;
}
}   // namespace ns_TESAttackDamageForm_CopyComponent

// @f4 0x14014d2f0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_TESAttackDamageForm_scalar_deleting_dtor {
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

BaseFormComponent* TESAttackDamageForm_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace ns_TESAttackDamageForm_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
