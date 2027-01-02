// Functions of shared/tesforms/character/BGSSceneActionTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/BGSSceneActionTimer.h"

// @f4 0x14059d200  shared/tesforms/character/BGSSceneActionTimer.cpp:201
float CombatFormulas_GetRandomBetween(float, float);

void BGSSceneActionTimer_StartAction(uint64_t self)
{
    BGSSceneActionTimer* pBGSSceneActionTimer = reinterpret_cast<BGSSceneActionTimer*>(self);
    const float seconds = pBGSSceneActionTimer->fSeconds;
    const float minSeconds = pBGSSceneActionTimer->fMinSeconds;
    *reinterpret_cast<uint8_t*>(self + 0x14) = (*reinterpret_cast<const uint8_t*>(self + 0x14) | 1);
    reinterpret_cast<BGSSceneActionTimer*>(self)->fCurrentSeconds = seconds;
    if (seconds == minSeconds) {
        return;
    } else {
        const float callResult331 = CombatFormulas_GetRandomBetween(minSeconds, seconds);
        pBGSSceneActionTimer->fCurrentSeconds = callResult331;
        return;
    }
}

// @f4 0x14059d380  shared/tesforms/character/BGSSceneActionTimer.cpp:228
extern "C" float appTimer_fDelta;

struct BGSSceneActionTimer_UpdateAction_Object
{
    void* vtable;
    uint8_t unk08[0x20];
    float fTimer;
    uint8_t unk2c[0x4];
    float fCurrentSeconds;
};

typedef void (*VFn_98)(void* self);

extern "C" void BGSSceneActionTimer_UpdateAction(BGSSceneActionTimer_UpdateAction_Object* self)
{
    float val = appTimer_fDelta + self->fTimer;
    if (val < self->fCurrentSeconds)
    {
        self->fTimer = val;
        return;
    }
    self->fTimer = val;
    VFn_98* vtable = *(VFn_98**)self;
    vtable[0x98 / 8](self);
}

// @f4 0x14059d5e0  shared/tesforms/character/BGSSceneActionTimer.cpp:326
namespace ns_BGSSceneActionTimer_ComputeSeconds {
// An interpolator keeping its current and target values.  src: PDB 1.10.155 (name)
struct BGSSceneActionTimer {
    uint8_t pad00[0x20];
    float   fSeconds;   // +0x20
    float   fMinSeconds;    // +0x24
    uint8_t pad28[8];
    float   fCurrentSeconds;    // +0x30
    void ComputeSeconds();
};

// src: reasoned name
extern "C" float CombatFormulas_GetRandomBetween(float target, float current);

// Seeds the output from the current value and recomputes it when the target
// differs.  src: PDB 1.10.155 (name)
void BGSSceneActionTimer::ComputeSeconds()
{
    float current = fSeconds;
    float target = fMinSeconds;
    fCurrentSeconds = current;
    if (current != target)
        fCurrentSeconds = CombatFormulas_GetRandomBetween(target, current);
}
}   // namespace ns_BGSSceneActionTimer_ComputeSeconds
