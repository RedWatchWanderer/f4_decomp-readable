// Functions of shared/misc/OldScreenEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1401e2570
struct NiPoint2 {
    float x, y;
};
struct OldScreenEffectControl {
    NiPoint2 UVOffset;
    float impulseOutput, scale, phase, phaseRate, waveAmplitude, waveFrequency;
    float shortMin, shortMax, longMin, longMax, extraFrequency, extraBias;
    float intervalMin, intervalMax, reserved, impulse, decay, waveTime;
    float interval, toggleTime, delay, amplitude, duration, delayRate, elapsed;
    bool bFlickering;
};
extern float appTimer_fRealTimeDelta;
extern float BSRandom_Float(float minimum, float maximum);
extern float BSRandom_Float0To1();
extern float BSNoise1D_Noise(float angle);

void OldScreenEffectControl_Update(OldScreenEffectControl *state) {
    const float dt = appTimer_fRealTimeDelta;
    state->elapsed += dt;
    if (state->impulse > 0.0f)
        state->impulse -= dt * state->decay;
    if (state->impulse < 0.0f)
        state->impulse = 0.0f;
    if (state->interval <= 0.0f) {
        state->interval = BSRandom_Float(state->intervalMin, state->intervalMax);
        state->phase = -0.5f;
    }
    if (state->phase >= -0.5f) {
        state->phase += dt * state->phaseRate;
        if (state->phase > 1.5f)
            state->phase = -1.0f;
    } else {
        state->interval -= dt;
    }
    state->toggleTime -= dt;
    if (state->toggleTime <= 0.0f) {
        state->bFlickering = !state->bFlickering;
        state->toggleTime = state->bFlickering ? BSRandom_Float(state->longMin, state->longMax)
                                              : BSRandom_Float(state->shortMin, state->shortMax);
        if (!state->bFlickering && BSRandom_Float0To1() < 0.15f) {
            state->impulse = 0.25f;
            state->decay = 2.0f;
        }
    }
    if (state->waveTime >= 0.0f)
        state->waveTime += dt * 64.0f;
    if (state->waveTime >= state->duration)
        state->waveTime = -1.0f;
    if (state->delay > 0.0f) {
        state->delay -= dt * state->delayRate;
        if (state->delay <= 0.0f) {
            state->waveTime = 0.0f;
            state->amplitude = 0.2f;
            state->duration = 16.0f;
            state->delay = 0.0f;
        }
    }
    state->impulseOutput = state->impulse * 4.0f;
    float y = fmodf(state->delay, 1.0f);
    if (state->waveTime >= 0.0f)
        y -= sinf(state->waveTime) * (state->duration - state->waveTime) / state->duration * state->amplitude;
    NiPoint2 offset = {0.0f, y};
    state->UVOffset = offset;
    state->scale = 1.0f + BSNoise1D_Noise(state->waveFrequency * state->elapsed) * state->waveAmplitude;
    if (state->bFlickering)
        state->scale += BSNoise1D_Noise(state->extraFrequency * state->elapsed) + state->extraBias;
}
