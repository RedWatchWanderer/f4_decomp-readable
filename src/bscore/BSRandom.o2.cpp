// Functions of bscore/BSRandom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aecd40
namespace ns_init_Float2PIDist {
extern float TWOPI_BSRandom;
extern float Float2PIDist__Par__Max;

float init_Float2PIDist()
{
    Float2PIDist__Par__Max = TWOPI_BSRandom - 1e-05f;
    return TWOPI_BSRandom - 1e-05f;
}
}   // namespace ns_init_Float2PIDist

// @f4 0x142aecd60
namespace ns_init_Generator {
extern uint32_t Generator_2;
extern uint32_t Generator__Ax_1[];
extern uint32_t Generator__Ax_624;

// src: PC_PDB_2019 0x142aecd60 (`anonymous namespace'::`dynamic initializer for 'Generator'')
void GeneratorDynamicInitializer()
{
    intptr_t value = 0x1571;
    uint32_t index = 1;
    uint32_t* current = Generator__Ax_1;
    uint32_t* end = &Generator__Ax_624;

    do
    {
        uint32_t shifted = (uint32_t)value >> 30;
        value = (intptr_t)((uint32_t)value ^ shifted);
        value = (intptr_t)((uint32_t)value * 0x6c078965 + index);
        ++index;
        *current++ = (uint32_t)value;
    } while ((intptr_t)current < (intptr_t)end);

    Generator_2 = 0x270;
}
}   // namespace ns_init_Generator
