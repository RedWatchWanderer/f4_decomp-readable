// Functions of bshavok/bhkCharacterStateSwimming in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x141e16170
namespace ns_bhkCharacterStateSwimming_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* bhkCharacterStateSwimming_vftable[];

Object* bhkCharacterStateSwimming_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = bhkCharacterStateSwimming_vftable;
	return apThis;
}
}   // namespace ns_bhkCharacterStateSwimming_ctor

// @f4 0x141e16190
namespace ns_bhkCharacterStateSwimming_getType {
class bhkCharacterStateSwimming;

unsigned int bhkCharacterStateSwimming_getType(const bhkCharacterStateSwimming*)
{
    return 0x5u;
}
}   // namespace ns_bhkCharacterStateSwimming_getType

// @f4 0x141e16510
namespace ns_bhkCharacterStateSwimming_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateSwimming; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateSwimming(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_bhkCharacterStateSwimming_scalar_deleting_dtor
