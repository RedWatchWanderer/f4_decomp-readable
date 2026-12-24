// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4020
namespace ns_hkbFootIkModifier_Leg_scalar_deleting_dtor {
class hkbFootIkModifier_Leg {
public:
    char pad[0x58];
    hkReferencedObject* m_ground;
    char pad2[0x90 - 0x60];

    __forceinline void operator delete(void* p, hk_size_t) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
};

// src: PC_PDB_2019 0x141de4020
extern "C" hkbFootIkModifier_Leg* hkbFootIkModifier_Leg_scalar_deleting_dtor(hkbFootIkModifier_Leg* self, unsigned int flags)
{
    hkReferencedObject** g = (hkReferencedObject**)((char*)self + 0x58);
    if (*g) (*g)->removeReference();
    *g = 0;
    if ((flags & 1) && self) {
        hkbFootIkModifier_Leg::operator delete(self, 0x90);
    }
    return self;
}
}   // namespace ns_hkbFootIkModifier_Leg_scalar_deleting_dtor
