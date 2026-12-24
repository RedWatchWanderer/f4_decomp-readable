// Functions of Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f785b0
namespace ns_hclAntiPinchConstraintSet_ctor_hclAntiPinchConstraintSetCpu {
// The derived-class vtable.  src: RTTI (??_7hclAntiPinchConstraintSet@@6B@)
extern "C" void* hclAntiPinchConstraintSet_vftable[];

// The base-class constructor.  src: traced callee
extern "C" void hclConstraintSet_ctor_hclConstraintSetType(void* self, uint32_t type);

// The anti-pinch constraint set.  src: RTTI (hclAntiPinchConstraintSet)
struct Object
{
    void*    m_pVTable;    // +0x00
    uint8_t  m_pad08[0x18];
    uint64_t m_uField20;   // +0x20
    uint32_t m_uField28;   // +0x28
    volatile uint32_t m_uField2c;   // +0x2c
};

// Initialises the constraint set and its defaults.  src: RTTI
Object* hclAntiPinchConstraintSet_ctor(Object* self)
{
    hclConstraintSet_ctor_hclConstraintSetType(self, 0x13);
    self->m_pVTable = hclAntiPinchConstraintSet_vftable;
    self->m_uField2c = 0x80000000;
    self->m_uField20 = 0;
    self->m_uField28 = 0;
    return self;
}
}   // namespace ns_hclAntiPinchConstraintSet_ctor_hclAntiPinchConstraintSetCpu
