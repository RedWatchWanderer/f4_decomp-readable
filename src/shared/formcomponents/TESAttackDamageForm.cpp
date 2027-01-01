// Functions of shared/formcomponents/TESAttackDamageForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "types/TESAttackDamageForm.h"
#include "MemoryManager.h"

// @f4 0x14014d290  shared/formcomponents/TESAttackDamageForm.cpp:35
struct Self14014d290 {
    void* f000;
    unsigned short usAttackDamage;
};

// src: reasoned - clears the word at 0x8
void TESAttackDamageForm_InitializeDataComponent(Self14014d290* self)
{
    self->usAttackDamage = 0;
}

// @f4 0x14014d2a0  shared/formcomponents/TESAttackDamageForm.cpp:43
// Does nothing (an empty override or callback).
void TESAttackDamageForm_ClearDataComponent()
{
}

// @f4 0x14014d2b0  shared/formcomponents/TESAttackDamageForm.cpp:50
// Copies the attack damage value of another attack damage component.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.




void TESAttackDamageForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESAttackDamageForm* pCopy = dynamic_cast<TESAttackDamageForm*>(apCopyFC);
    if (pCopy)
        usAttackDamage = pCopy->usAttackDamage;
}

// @f4 0x14014d2f0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_TESAttackDamageForm_scalar_deleting_dtor {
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
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TESAttackDamageForm_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
