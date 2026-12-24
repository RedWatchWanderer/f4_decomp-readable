// Functions of shared/formcomponents/TESIcon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x14015aed0
namespace ns_TESIcon_ctor {
extern char TESIcon_vftable;

struct VtableObject {
    void* vtable;
};

void TESTexture_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESIcon_ctor(VtableObject* object)
{
    TESTexture_ctor(object);
    object->vtable = &TESIcon_vftable;
    return object;
}
}   // namespace ns_TESIcon_ctor

// @f4 0x14015af00
namespace ns_TESIcon_GetDefaultPath {
class TESIcon;

// src: TESIcon vtable slot 9 and its default texture directory literal.
const char* GetIconDefaultPath(const TESIcon*)
{
    return "Textures";
}
}   // namespace ns_TESIcon_GetDefaultPath

// @f4 0x14015af10
namespace ns_TESIcon_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESIcon_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESTexture_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESIcon_scalar_deleting_dtor
