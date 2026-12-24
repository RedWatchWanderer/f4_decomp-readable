// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14124d290
namespace ns_PlayerCamera_SetFOVAdjust {
// Retarget a value and estimate how long the change will take: no work if the
// target is unchanged; otherwise divide the distance from the current base by
// the rate, or snap to the target when the rate is not positive.
// src: reasoned name

void PlayerCamera_SetFOVAdjust(void* selfRaw, float target, float rate)
{
    char* self = (char*)selfRaw;
    float* base = (float*)(self + 0x170);
    float* current = (float*)(self + 0x174);
    float* timeLeft = (float*)(self + 0x178);

    if (target == *current)
        return;

    *current = target;
    if (rate <= 0.0f) {
        *base = target;
        *timeLeft = 0.0f;
    } else {
        *timeLeft = (target - *base) / rate;
    }
}
}   // namespace ns_PlayerCamera_SetFOVAdjust
