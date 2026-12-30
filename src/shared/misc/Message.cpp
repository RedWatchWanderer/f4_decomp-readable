// Functions of shared/misc/Message in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

class Message;
// @f4 0x1401e10a0
// Returns the object itself.
void* Message_GetMessageA(Message* self) { return self; }

// @f4 0x1401e10b0
void* Message_GetMessage2(Message* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
