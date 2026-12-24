// Functions of bssystem/BSSearchPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b67250
namespace ns_BSSearchPath_GetNextSearchPath {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* destination, unsigned long long size, const char* source);

struct Lookup {
    void* unk00;          // 00
    int found;            // 08
    char name[0x104];     // 0c
};

// src: CRT import (strcpy_s); hands out the found name once; false when it was already taken. Name unknown.
bool BSSearchPath_GetNextSearchPath(Lookup* lookup, char* destination)
{
    if (lookup->found != 0) {
        return false;
    }
    strcpy_s(destination, 0x104, lookup->name);
    ++lookup->found;
    return true;
}
}   // namespace ns_BSSearchPath_GetNextSearchPath

// @f4 0x141b67290
namespace ns_BSSearchPath_Access {
class BSSearchPath;

bool BSSearchPath_Access(const BSSearchPath*)
{
    return true;
}
}   // namespace ns_BSSearchPath_Access

// @f4 0x141b672a0
namespace ns_BSSearchPath_GetBSSearchPath {
struct MemoryManager;

struct SearchPath
{
    const void* vtable;
    uint32_t flags;
    char directory[260];
    char filename[260];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* BSSearchPath_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
SearchPath* NiSearchPath_ctor(SearchPath* path);

SearchPath* BSSearchPath_GetBSSearchPath()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    SearchPath* path = static_cast<SearchPath*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(SearchPath), 0, false));
    if (path)
    {
        NiSearchPath_ctor(path);
        path->vtable = &BSSearchPath_vftable;
        return path;
    }
    return 0;
}
}   // namespace ns_BSSearchPath_GetBSSearchPath

// @f4 0x141b67310
namespace ns_BSSearchPath_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiSearchPath_ctor(ConstructedObject* object);

extern const char BSSearchPath_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSSearchPath_ctor(ConstructedObject* object)
{
    NiSearchPath_ctor(object);
    object->vtable = &BSSearchPath_vftable;
    return object;
}
}   // namespace ns_BSSearchPath_ctor

// @f4 0x141b67350
namespace ns_BSSearchPath_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSSearchPath;

void NiSearchPath_dtor(BSSearchPath* object);  // BSSearchPath's destructor

// src: RTTI (slot 0 of BSSearchPath's vtable, .?AVBSSearchPath@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSearchPath* object, unsigned int flags)
{
    NiSearchPath_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSearchPath_scalar_deleting_dtor
