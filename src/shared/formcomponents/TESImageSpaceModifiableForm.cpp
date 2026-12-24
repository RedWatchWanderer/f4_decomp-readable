// Functions of shared/formcomponents/TESImageSpaceModifiableForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14015af70
namespace ns_TESImageSpaceModifiableForm_ctor {
extern void* TESImageSpaceModifiableForm_vftable[];

void** TESImageSpaceModifiableForm_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = TESImageSpaceModifiableForm_vftable;
	return apThis;
}
}   // namespace ns_TESImageSpaceModifiableForm_ctor

// @f4 0x14015af90
namespace ns_TESImageSpaceModifiableForm_InitializeDataComponent {
void TESImageSpaceModifiableForm_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace ns_TESImageSpaceModifiableForm_InitializeDataComponent

// @f4 0x14015afa0
namespace ns_TESImageSpaceModifiableForm_ClearDataComponent {
// Does nothing (an empty override or callback).
void TESImageSpaceModifiableForm_ClearDataComponent()
{
}
}   // namespace ns_TESImageSpaceModifiableForm_ClearDataComponent

// @f4 0x14015afb0
namespace ns_TESImageSpaceModifiableForm_InitComponent {
struct File;

struct Form {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1A0() = 0;
    virtual void unk1A8() = 0;
    virtual void unk1B0() = 0;
    virtual void unk1B8() = 0;
    virtual void unk1C0() = 0;
    virtual void unk1C8() = 0;
};

struct Object {
    uint64_t unk00;
    uint64_t formRef;
};

extern "C" uint8_t TESForm_RTTI_Type_Descriptor;
extern "C" uint8_t TESImageSpaceModifier_RTTI_Type_Descriptor;

File* TESForm_GetFile(Form* form, int index);
void TESForm_AddCompileIndex(uint32_t& formId, File* file);
void* TESForm_GetFormByNumericID(uint32_t formId);

void TESImageSpaceModifiableForm_InitComponent(Object* obj, Form* form)
{
    if (obj->formRef != 0)
    {
        uint32_t formId = (uint32_t)obj->formRef;
        if (form != 0)
        {
            TESForm_AddCompileIndex(formId, TESForm_GetFile(form, -1));
        }
        void* cast = __RTDynamicCast(TESForm_GetFormByNumericID(formId), 0, &TESForm_RTTI_Type_Descriptor, &TESImageSpaceModifier_RTTI_Type_Descriptor, 0);
        obj->formRef = (uint64_t)cast;
        if (cast == 0 && form != 0)
            form->unk1C8();
    }
}
}   // namespace ns_TESImageSpaceModifiableForm_InitComponent

// @f4 0x14015b040
namespace ns_TESImageSpaceModifiableForm_CopyComponent {
// src: FO4 RTTI identifies BaseFormComponent and TESImageSpaceModifiableForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class TESImageSpaceModifiableForm:public BaseFormComponent{public:void* imageSpace;void CopyComponent(BaseFormComponent*);};void TESImageSpaceModifiableForm::CopyComponent(BaseFormComponent* value){TESImageSpaceModifiableForm* other=dynamic_cast<TESImageSpaceModifiableForm*>(value);if(other)imageSpace=other->imageSpace;}
}   // namespace ns_TESImageSpaceModifiableForm_CopyComponent

// @f4 0x14015b090
namespace ns_TESImageSpaceModifiableForm_scalar_deleting_dtor {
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
void* TESImageSpaceModifiableForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_TESImageSpaceModifiableForm_scalar_deleting_dtor
