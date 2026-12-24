// Functions of shared/formcomponents/TESDescription in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140150290
namespace ns_DescriptionReplaceTagsFunc_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void DescriptionReplaceTagsFunc_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_DescriptionReplaceTagsFunc_dtor

// @f4 0x140150300
namespace ns_DescriptionReplaceTagsFunc_operator_call {
// A string built from three pieces; its storage lives in the object itself.
class BSString {
public:
    const char* value;      // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    const char* prefix;     // 0x10
    const char* suffix;     // 0x18
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* dst, const char* text, uint32_t arg);
int FormatBSString(BSString* target, const char* format, ...);
extern "C" const char string_2[];

// Rebuild the name from its stored prefix/suffix around the supplied text,
// then hand back the resulting string or the empty fallback.
const char* DescriptionReplaceTagsFunc_operator_call(BSString* self, const char* text)
{
    const char* fallback = string_2;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, fallback, 0);
    FormatBSString(self, "%s%s%s", self->prefix, text, self->suffix);
    return self->value ? self->value : fallback;
}
}   // namespace ns_DescriptionReplaceTagsFunc_operator_call

// @f4 0x140150370
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_TESDescription_scalar_deleting_dtor {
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

BaseFormComponent* TESDescription_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace ns_TESDescription_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1429abda0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESDescription {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESDescription(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESDescription

// @f4 0x142b57b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription
