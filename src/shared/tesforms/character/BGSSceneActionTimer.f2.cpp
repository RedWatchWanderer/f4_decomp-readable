// Functions of shared/tesforms/character/BGSSceneActionTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14059d200
namespace ns_BGSSceneActionTimer_StartAction {
float CombatFormulas_GetRandomBetween(float, float);

float BGSSceneActionTimer_StartAction(uint64_t self)
{
    const float value61 = *reinterpret_cast<const float*>(self + 0x20);
    const float value111 = *reinterpret_cast<const float*>(self + 0x24);
    *reinterpret_cast<uint8_t*>(self + 0x14) = (*reinterpret_cast<const uint8_t*>(self + 0x14) | 1);
    *reinterpret_cast<float*>(self + 0x30) = value61;
    if (value61 == value111) {
        return value111;
    } else {
        const float callResult331 = CombatFormulas_GetRandomBetween(value111, value61);
        *reinterpret_cast<float*>(self + 0x30) = callResult331;
        return callResult331;
    }
}
}   // namespace ns_BGSSceneActionTimer_StartAction

// @f4 0x14059d380
namespace ns_BGSSceneActionTimer_UpdateAction {
extern "C" float appTimer_fDelta;

struct BGSSceneActionTimer_UpdateAction_Object
{
    void* vtable;
    uint8_t unk08[0x20];
    float unk28;
    uint8_t unk2c[0x4];
    float unk30;
};

typedef void (*VFn_98)(void* self);

extern "C" void BGSSceneActionTimer_UpdateAction(BGSSceneActionTimer_UpdateAction_Object* self)
{
    float val = appTimer_fDelta + self->unk28;
    if (val < self->unk30)
    {
        self->unk28 = val;
        return;
    }
    self->unk28 = val;
    VFn_98* vtable = *(VFn_98**)self;
    vtable[0x98 / 8](self);
}
}   // namespace ns_BGSSceneActionTimer_UpdateAction

// @f4 0x14059d5e0
namespace ns_BGSSceneActionTimer_ComputeSeconds {
// An interpolator keeping its current and target values.  src: reasoned name
struct Interpolator {
    uint8_t pad00[0x20];
    float   current;   // +0x20
    float   target;    // +0x24
    uint8_t pad28[8];
    float   output;    // +0x30
};

// src: reasoned name
extern "C" float CombatFormulas_GetRandomBetween(float target, float current);

// Seeds the output from the current value and recomputes it when the target
// differs.  src: reasoned name
void BGSSceneActionTimer_ComputeSeconds(Interpolator* self)
{
    float current = self->current;
    float target = self->target;
    self->output = current;
    if (current != target)
        self->output = CombatFormulas_GetRandomBetween(target, current);
}
}   // namespace ns_BGSSceneActionTimer_ComputeSeconds
