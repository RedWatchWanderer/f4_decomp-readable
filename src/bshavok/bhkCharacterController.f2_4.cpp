// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141d9dd50
namespace ns_bhkCharacterController_IntegrateStep {
struct bhkCharacterController_IntegrateStep_Struct {
    void* vtable;
    uint8_t unk08[0x150];
    float unk158;
    uint8_t unk15c[0x24];
    __m128 unk180;
    uint8_t unk190[0x178];
    float unk308;
};

extern "C" void bhkCharacterController_IntegrateStep(bhkCharacterController_IntegrateStep_Struct* self)
{
    float value = self->unk308;
    if (value > 0.0f) {
        value -= self->unk158;
        self->unk308 = value;
        if (value <= 0.0f) {
            self->unk308 = 0.0f;
            self->unk180 = _mm_setzero_ps();
        }
    }
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(bhkCharacterController_IntegrateStep_Struct*)>(vtable[0x3C])(self);
}
}   // namespace ns_bhkCharacterController_IntegrateStep
