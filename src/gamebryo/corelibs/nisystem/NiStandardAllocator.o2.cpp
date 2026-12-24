// Functions of gamebryo/corelibs/nisystem/NiStandardAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141b41010
namespace ns_NiStandardAllocator_SetSizeToAddress {
struct Byte8
{
    uint8_t bytes[8];
};

void NiStandardAllocator_SetSizeToAddress(Byte8* dest, uint64_t value)
{
    uint8_t* source = (uint8_t*)&value;
    dest->bytes[0] = source[0];
    dest->bytes[1] = source[1];
    dest->bytes[2] = source[2];
    dest->bytes[3] = source[3];
    dest->bytes[4] = source[4];
    dest->bytes[5] = source[5];
    dest->bytes[6] = source[6];
    dest->bytes[7] = source[7];
}
}   // namespace ns_NiStandardAllocator_SetSizeToAddress

// @f4 0x141b41050
namespace ns_NiSmallObjectAllocator_dtor {
typedef uint8_t SlotStorage68[0x68];
extern void NiFixedAllocator_dtor(SlotStorage68*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy256SlotsInReverse(SlotStorage68* slots) {
    SlotStorage68* end = slots + 256;
    for (int remaining = 255; remaining >= 0; --remaining) {
        NiFixedAllocator_dtor(--end);
    }
}
}   // namespace ns_NiSmallObjectAllocator_dtor

// @f4 0x141b41090
namespace ns_NiSmallObjectAllocator_scalar_deleting_dtor {
extern "C" void NiFixedAllocator_dtor(void* a_item);
extern "C" void MemoryManager_UpdateInitState(void* a_manager, void* a_state);
extern "C" void MemoryManager_Deallocate(void* a_manager, void* a_object, int a_flags);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

// Clears the 256 inline sub-objects and, when requested, drops the object's
// handle bookkeeping.  src: NiSmallObjectAllocator_scalar_deleting_dtor (name unresolved)
void* NiSmallObjectAllocator_scalar_deleting_dtor(void* a_object, int a_flags)
{
    char* item = (char*)a_object + 0x6800;
    for (int i = 255; i >= 0; --i) {
        item -= 0x68;
        NiFixedAllocator_dtor(item);
    }
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a_object, 0);
    }
    return a_object;
}
}   // namespace ns_NiSmallObjectAllocator_scalar_deleting_dtor

// @f4 0x141b41120
namespace ns_ourMemalignRealloc {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned int MemoryManager_Reallocate_void_u_int64_u_int_bool(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

unsigned int ourMemalignRealloc(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	if (auiArg0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned int r1 = MemoryManager_Reallocate_void_u_int64_u_int_bool(MemoryManager_Instance_cbuffer, auiArg0, auiArg2, (unsigned int)auiArg1, 1);
	return (unsigned int)r1;
	}
	return 0;
}
}   // namespace ns_ourMemalignRealloc
