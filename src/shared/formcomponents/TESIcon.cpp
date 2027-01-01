// Functions of shared/formcomponents/TESIcon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "shared/VtableObject.h"
#include "MemoryManager.h"

// @f4 0x14015aed0  shared/formcomponents/TESIcon.cpp:20
extern char TESIcon_vftable;

void TESTexture_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESIcon_ctor(VtableObject* object)
{
    TESTexture_ctor(object);
    object->vtable = &TESIcon_vftable;
    return object;
}

// @f4 0x14015af00  shared/formcomponents/TESIcon.cpp:27
// src: PDB 1.10.155 name TESIcon::GetDefaultPath.
class TESIcon;

// src: TESIcon vtable slot 9 and its default texture directory literal.
const char* TESIcon_GetDefaultPath(const TESIcon*)
{
    return "Textures";
}

// @f4 0x14015af10

void TESTexture_dtor(void* object);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESIcon_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESTexture_dtor(object);
    if (flags & 1)
    {
        MemoryManager::Instance().Deallocate(object, false);
    }
    return object;
}
