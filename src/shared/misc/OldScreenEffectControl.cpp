// Functions of shared/misc/OldScreenEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint2.h"

// @f4 0x1401e2570  shared/misc/OldScreenEffectControl.cpp:49
struct OldScreenEffectControl {
    NiPoint2 UVOffset;
    float fBurstAmount, fBrightness, fVScanState, fVScanRate, fPulseIntensity, fPulseRate;
    float fFlickerMinDelay, fFlickerMaxDelay, fFlickerMinDuration, fFlickerMaxDuration, fFlickerFrequency, fFlickerBrightness;
    float fVScanDelayMin, fVScanDelayMax, reserved, fBurstState, fBurstFadeRate, fShudderState;
    float fVScanDelay, fFlickerDelay, fVHoldState, fShudderScale, fShudderLength, fVHoldRate, fTime;
    bool bFlickering;
    void Update();
};
extern float appTimer_fRealTimeDelta;
extern float BSRandom_Float(float minimum, float maximum);
extern float BSRandom_Float0To1();
extern float BSNoise1D_Noise(float angle);

void OldScreenEffectControl::Update() {
    const float fseconds = appTimer_fRealTimeDelta;
    fTime += fseconds;
    if (fBurstState > 0.0f)
        fBurstState -= fseconds * fBurstFadeRate;
    if (fBurstState < 0.0f)
        fBurstState = 0.0f;
    if (fVScanDelay <= 0.0f) {
        fVScanDelay = BSRandom_Float(fVScanDelayMin, fVScanDelayMax);
        fVScanState = -0.5f;
    }
    if (fVScanState >= -0.5f) {
        fVScanState += fseconds * fVScanRate;
        if (fVScanState > 1.5f)
            fVScanState = -1.0f;
    } else {
        fVScanDelay -= fseconds;
    }
    fFlickerDelay -= fseconds;
    if (fFlickerDelay <= 0.0f) {
        bFlickering = !bFlickering;
        fFlickerDelay = bFlickering ? BSRandom_Float(fFlickerMinDuration, fFlickerMaxDuration)
                                              : BSRandom_Float(fFlickerMinDelay, fFlickerMaxDelay);
        if (!bFlickering && BSRandom_Float0To1() < 0.15f) {
            fBurstState = 0.25f;
            fBurstFadeRate = 2.0f;
        }
    }
    if (fShudderState >= 0.0f)
        fShudderState += fseconds * 64.0f;
    if (fShudderState >= fShudderLength)
        fShudderState = -1.0f;
    if (fVHoldState > 0.0f) {
        fVHoldState -= fseconds * fVHoldRate;
        if (fVHoldState <= 0.0f) {
            fShudderState = 0.0f;
            fShudderScale = 0.2f;
            fShudderLength = 16.0f;
            fVHoldState = 0.0f;
        }
    }
    fBurstAmount = fBurstState * 4.0f;
    float y = fmodf(fVHoldState, 1.0f);
    if (fShudderState >= 0.0f)
        y -= sinf(fShudderState) * (fShudderLength - fShudderState) / fShudderLength * fShudderScale;
    NiPoint2 offset = {0.0f, y};
    UVOffset = offset;
    fBrightness = 1.0f + BSNoise1D_Noise(fPulseRate * fTime) * fPulseIntensity;
    if (bFlickering)
        fBrightness += BSNoise1D_Noise(fFlickerFrequency * fTime) + fFlickerBrightness;
}
