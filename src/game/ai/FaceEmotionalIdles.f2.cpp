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
    float oldT1 = afCurrentTime * afTotalTimeInv;
    float newT1 = (afCurrentTime + afUpdateTime) * afTotalTimeInv;
    if (newT1 >= 1.0f)
    {
        arData.uiCurrentState = auiTargetState;
        memcpy_s(apCurrentValues, 54 * sizeof(float), ptargetStateValuesA, 54 * sizeof(float));
        eResult = Done;
    }
    else
    {
        float t1sq = newT1 * newT1;
        float fTotalTime3 = t1sq * newT1;
        t1sq *= fTotalTime3;
        float addInvNewT1 = 1.0f - newT1;
        float fTotalTimeComplement2 = addInvNewT1 * addInvNewT1;
        float fTotalTimeComplement3 = fTotalTimeComplement2 * addInvNewT1;
        float fTotalTimeComplement5 = fTotalTimeComplement2 * fTotalTimeComplement3;
        float fNewWeight = t1sq / (fTotalTimeComplement5 + t1sq);
        float t2 = 1.0f - fNewWeight;
        float newvalues[54];
        if (oldT1 > 0.0f)
        {
            float ot1sq = oldT1 * oldT1;
            float fCurrentTime3 = ot1sq * oldT1;
            ot1sq *= fCurrentTime3;
            float fCurrentTimeComplement2 = (1.0f - oldT1) * (1.0f - oldT1);
            float fCurrentTimeComplement3 = fCurrentTimeComplement2 * (1.0f - oldT1);
            float fCurrentTimeComplement5 = fCurrentTimeComplement2 * fCurrentTimeComplement3;
            float fOldWeight = ot1sq / (fCurrentTimeComplement5 + ot1sq);
            float fOldWeightInv = 1.0f - fOldWeight;
            if (fOldWeightInv > 0.0f)
            {
                unsigned int i = 0;
                float* pNewValue = newvalues;
                while (pNewValue != newvalues + 54)
                {
                    *pNewValue = (apCurrentValues[i] - ptargetStateValuesA[i] * fOldWeight) / fOldWeightInv * t2 + ptargetStateValuesA[i] * fNewWeight;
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
                *pNewValue = ptargetStateValuesA[i] * fNewWeight + apCurrentValues[i] * t2;
                ++pNewValue;
                ++i;
            }
            memcpy_s(apCurrentValues, sizeof(newvalues), newvalues, sizeof(newvalues));
        }
    }
    return eResult;
}
}
