// Functions of shared/misc/LipSynchAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "SEX.h"
#include "types/LipSynchAnim.h"

// @f4 0x1401d51f0  shared/misc/LipSynchAnim.cpp:326
namespace ns_LipSynchUtility_UpdateOldModifier {

struct ModifierTranslation { float values[54]; };
extern ModifierTranslation pOldModifierTranslationTable[2][17];   // pOldModifierTranslationTable

namespace LipSynchUtility {
void UpdateOldModifier(unsigned int auiModifier, float const* apData, SEX aeSex);
}

// src: PC_PDB_2019 0x1401d51f0
void LipSynchUtility::UpdateOldModifier(unsigned int auiModifier, float const* apData, SEX aeSex)
{
    if (auiModifier >= 17 || !apData)
        return;
    float* pdest = pOldModifierTranslationTable[aeSex][auiModifier].values;
    float* pend = pdest + 54;
    for (; pdest != pend; ++pdest, ++apData) {
        float v = *apData;
        if (v < 1.0f)
            v = v < 0.0f ? 0.0f : v;
        else
            v = 1.0f;
        *pdest = v;
    }
}
}   // namespace ns_LipSynchUtility_UpdateOldModifier

// @f4 0x1401d5ba0  shared/misc/LipSynchAnim.cpp:1586

namespace LipSynchUtility {
void TranslateFrameFromOldLipToNewMorphs(const float* apSource, float* apDest, unsigned int auiNumChannels, SEX aeSex);
void TranslateFrameFromOldLipModifierToNewMorphs(const float* apSource, float* apDest, unsigned int auiNumChannels, SEX aeSex);
}  // namespace LipSynchUtility

// The time of one lip-sync frame (30 frames a second).
static const float LIP_FRAME_TIME = 1.0f / 30.0f;
static const float LIP_FADE_RATE = 5.0f;
// The channels of the current morph set, the phonemes of the old lip format and its modifiers.
static const unsigned int LIP_MAX_CHANNELS = 54;
static const unsigned int LIP_OLD_PHONEME_COUNT = 43;
static const unsigned int LIP_OLD_MODIFIER_COUNT = 8;


// Writes the morph weights for afTime into apDest: the frame at that time blended toward the next one, faded out past
// the last frame. Returns whether the weights changed (always true for the old per-frame format).
// src: PC_PDB_2019 0x1401d5ba0
bool LipSynchAnim::GetPhonemesForTime(float afTime, float* apDest, unsigned int auiNumChannels, SEX aeSex) {
    bool bchanged = false;
    afTime += iStartingFrame < 0 ? static_cast<float>(-iStartingFrame) * LIP_FRAME_TIME : 0.0f;
    const unsigned int uitargetCount = auiNumChannels < LIP_MAX_CHANNELS ? auiNumChannels : LIP_MAX_CHANNELS;
    const unsigned int uiNumTargets = uiNumPhonemeTargets;
    const float fTotalTime = static_cast<float>(iNumFrames) * LIP_FRAME_TIME;
    if (afTime > fTotalTime) {
        for (unsigned int i = 0; i < uitargetCount; ++i) {
            if (apDest[i] != 0.0f) {
                bchanged = true;
                i = uitargetCount;
            }
        }
        memset(apDest, 0, uitargetCount * sizeof(float));
        return bchanged;
    }

    bool bOnLastFrame = false;
    float fframe = afTime / LIP_FRAME_TIME;
    unsigned int uiframe = static_cast<unsigned int>(fframe);
    float fblend;
    if (uiframe >= iNumFrames) {
        fblend = 1.0f - (afTime - fTotalTime) * LIP_FADE_RATE;
        if (fblend > 1.0f) {
            fblend = 1.0f;
        } else if (fblend < 0.0f) {
            fblend = 0.0f;
        }
        uiframe = iNumFrames > 1 ? iNumFrames - 1 : 0;
        bOnLastFrame = true;
    } else {
        fblend = fframe - floorf(fframe);
    }

    if (pPhonemes) {
        const float* pframestart = &pPhonemes[uiframe * uiNumTargets];
        for (unsigned int i = 0; i < uitargetCount; ++i) {
            if (fblend * pframestart[i] != apDest[i]) {
                bchanged = true;
                i = uitargetCount;
            }
        }
        if (!bOnLastFrame && fblend != 0.0f && uiframe + 1 < iNumFrames) {
            const float* pnextFrameStart = &pframestart[uiNumTargets];
            for (unsigned int i = 0; i < uitargetCount; ++i) {
                const float fCurrent = pframestart[i];
                apDest[i] = (pnextFrameStart[i] - fCurrent) * fblend + fCurrent;
            }
        } else {
            memcpy_s(apDest, uitargetCount * 4, pframestart, uitargetCount * 4);
        }
    } else if (ppPhonemes) {
        const unsigned int uicount = uiNumTargets < LIP_OLD_PHONEME_COUNT ? uiNumTargets : LIP_OLD_PHONEME_COUNT;
        float fphonemeValueForCurrentTime[LIP_OLD_PHONEME_COUNT];
        memcpy_s(fphonemeValueForCurrentTime, uicount * 4, ppPhonemes[uiframe], uicount * 4);
        if (!bOnLastFrame && fblend != 0.0f && uiframe + 1 < iNumFrames) {
            float fnextFrame[LIP_OLD_PHONEME_COUNT];
            memcpy_s(fnextFrame, uicount * 4, ppPhonemes[uiframe + 1], uicount * 4);
            for (unsigned int i = 0; i < uicount; ++i) {
                fphonemeValueForCurrentTime[i] = (fnextFrame[i] - fphonemeValueForCurrentTime[i]) * fblend + fphonemeValueForCurrentTime[i];
            }
        }
        if (uiNumPhonemeTargets >= LIP_OLD_PHONEME_COUNT) {
            LipSynchUtility::TranslateFrameFromOldLipToNewMorphs(fphonemeValueForCurrentTime, apDest, uitargetCount, aeSex);
        } else {
            memcpy_s(apDest, uicount * sizeof(float), fphonemeValueForCurrentTime, uicount * sizeof(float));
        }

        if (bHasGestures) {
            float fmodifierValueForCurrentTime[LIP_OLD_MODIFIER_COUNT];
            memcpy_s(fmodifierValueForCurrentTime, sizeof(fmodifierValueForCurrentTime), ppModifiers[uiframe], sizeof(fmodifierValueForCurrentTime));
            if (!bOnLastFrame && fblend != 0.0f && uiframe + 1 < iNumFrames) {
                float fnextFrame[LIP_OLD_MODIFIER_COUNT];
                memcpy_s(fnextFrame, sizeof(fnextFrame), ppModifiers[uiframe + 1], sizeof(fnextFrame));
                for (unsigned int i = 0; i < LIP_OLD_MODIFIER_COUNT; ++i) {
                    fmodifierValueForCurrentTime[i] = fmodifierValueForCurrentTime[i] + (fnextFrame[i] - fmodifierValueForCurrentTime[i]) * fblend;
                }
            }
            LipSynchUtility::TranslateFrameFromOldLipModifierToNewMorphs(fmodifierValueForCurrentTime, apDest, uitargetCount, aeSex);
            // The strongest modifier weight of this frame; not used further in this build.
            float fStrongestModifier = 0.0f;
            for (unsigned int m = 0; m < LIP_OLD_MODIFIER_COUNT; ++m) {
                if (fmodifierValueForCurrentTime[m] > fStrongestModifier) {
                    fStrongestModifier = fmodifierValueForCurrentTime[m];
                }
            }
        }
        return true;
    }
    return bchanged;
}
