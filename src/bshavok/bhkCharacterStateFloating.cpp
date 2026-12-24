// Functions of bshavok/bhkCharacterStateFloating in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e14ac0
namespace ns_bhkCharacterStateFloating_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* bhkCharacterStateFloating_vftable[];

Object* bhkCharacterStateFloating_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = bhkCharacterStateFloating_vftable;
	return apThis;
}
}   // namespace ns_bhkCharacterStateFloating_ctor

// @f4 0x141e14ae0
namespace ns_bhkCharacterStateFloating_getType {
class bhkCharacterStateFloating;

unsigned int bhkCharacterStateFloating_getType(const bhkCharacterStateFloating*)
{
    return 0x6u;
}
}   // namespace ns_bhkCharacterStateFloating_getType

// @f4 0x141e14d40
namespace ns_bhkCharacterStateFloating_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateFloating; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateFloating(void* object, uint32_t flags) {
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
}   // namespace ns_bhkCharacterStateFloating_scalar_deleting_dtor

// @f4 0x142b146d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateFloating {
extern float fHk2BSScaleSC_bhkCharacterStateFloating;
extern float fBS2HkScaleSC_bhkCharacterStateFloating;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateFloating()
{
    fBS2HkScaleSC_bhkCharacterStateFloating = 1.0f / fHk2BSScaleSC_bhkCharacterStateFloating;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateFloating
