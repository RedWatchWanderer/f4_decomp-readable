// Functions of game/ai/FaceEmotionalIdles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x1409c1820  game/ai/FaceEmotionalIdles.cpp:103
// src: PC_PDB_2019 0x1409c1820
extern float* state_pStateDataA;
namespace
{
enum StateTransitionResult { NotDone = 0, Done = 1 };
struct InternalInstanceData { unsigned int uiCurrentState; };
StateTransitionResult BlendInHelper(float* apCurrentValues, InternalInstanceData& arData, const float afCurrentTime, const float afTotalTimeInv, const unsigned int auiTargetState, const float afUpdateTime)
{
    StateTransitionResult eResult = NotDone;
    float* ptargetStateValuesA = state_pStateDataA + auiTargetState * 54;
    float fCurrentTimeScaled = afCurrentTime * afTotalTimeInv;
    float fTotalTime = (afCurrentTime + afUpdateTime) * afTotalTimeInv;
    if (fTotalTime >= 1.0f)
    {
        arData.uiCurrentState = auiTargetState;
        memcpy_s(apCurrentValues, 54 * sizeof(float), ptargetStateValuesA, 54 * sizeof(float));
        eResult = Done;
    }
    else
    {
        float t1sq = fTotalTime * fTotalTime;
        float fTotalTime3 = t1sq * fTotalTime;
        t1sq *= fTotalTime3;
        float fTotalTimeComplement = 1.0f - fTotalTime;
        float fTotalTimeComplement2 = fTotalTimeComplement * fTotalTimeComplement;
        float fTotalTimeComplement3 = fTotalTimeComplement2 * fTotalTimeComplement;
        float fTotalTimeComplement5 = fTotalTimeComplement2 * fTotalTimeComplement3;
        float fNewWeight = t1sq / (fTotalTimeComplement5 + t1sq);
        float fNewWeightInv = 1.0f - fNewWeight;
        float newvalues[54];
        if (fCurrentTimeScaled > 0.0f)
        {
            float ot1sq = fCurrentTimeScaled * fCurrentTimeScaled;
            float fCurrentTime3 = ot1sq * fCurrentTimeScaled;
            ot1sq *= fCurrentTime3;
            float fCurrentTimeComplement2 = (1.0f - fCurrentTimeScaled) * (1.0f - fCurrentTimeScaled);
            float fCurrentTimeComplement3 = fCurrentTimeComplement2 * (1.0f - fCurrentTimeScaled);
            float fCurrentTimeComplement5 = fCurrentTimeComplement2 * fCurrentTimeComplement3;
            float fOldWeight = ot1sq / (fCurrentTimeComplement5 + ot1sq);
            float fOldWeightInv = 1.0f - fOldWeight;
            if (fOldWeightInv > 0.0f)
            {
                unsigned int i = 0;
                float* pNewValue = newvalues;
                while (pNewValue != newvalues + 54)
                {
                    *pNewValue = (apCurrentValues[i] - ptargetStateValuesA[i] * fOldWeight) / fOldWeightInv * fNewWeightInv + ptargetStateValuesA[i] * fNewWeight;
                    ++pNewValue;
                    ++i;
                }
                memcpy_s(apCurrentValues, sizeof(newvalues), newvalues, sizeof(newvalues));
            }
            else
            {
                memcpy_s(apCurrentValues, 54 * sizeof(float), ptargetStateValuesA, 54 * sizeof(float));
            }
        }
        else
        {
            unsigned int i = 0;
            float* pNewValue = newvalues;
            while (pNewValue != newvalues + 54)
            {
                *pNewValue = ptargetStateValuesA[i] * fNewWeight + apCurrentValues[i] * fNewWeightInv;
                ++pNewValue;
                ++i;
            }
            memcpy_s(apCurrentValues, sizeof(newvalues), newvalues, sizeof(newvalues));
        }
    }
    return eResult;
}
}
