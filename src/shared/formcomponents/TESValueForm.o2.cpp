// Functions of shared/formcomponents/TESValueForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"

// @f4 0x14016a050
namespace ns_TESValueForm_scalar_deleting_dtor {
struct BaseFormComponent
{
    const void* vtable;
};

struct MemoryManager;

extern const void* BaseFormComponent_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BaseFormComponent* TESValueForm_scalar_deleting_dtor(BaseFormComponent* component, uint8_t deletionFlags)
{
    component->vtable = BaseFormComponent_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, component, false);
    }
    return component;
}
}   // namespace ns_TESValueForm_scalar_deleting_dtor

// @f4 0x1429aced0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESValueForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESValueForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESValueForm

// @f4 0x1429acee0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2

// @f4 0x142b584d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm

// @f4 0x142b584e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESValueForm_2
