// Functions of shared/misc/Message in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1401e10a0
namespace ns_Message_GetMessageA {
// Returns the object itself.
void* Message_GetMessageA(void* self) { return self; }
}   // namespace ns_Message_GetMessageA

// @f4 0x1401e10b0
namespace ns_Message_GetMessage2 {
void* Message_GetMessage2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_Message_GetMessage2
