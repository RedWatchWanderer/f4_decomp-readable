// Functions of gamebryo/corelibs/nianimation/BSTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "types/NiFloatKey.h"
#include "types/NiFloatData.h"
#include "types/NiKeyBasedInterpolator.h"
#include "types/BSTreadTransfInterpolator.h"

class NiObjectNET;
// @f4 0x141c4a3b0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:172




float __fastcall NiFloatKey_GenInterp(float afTime, void* pkKeys, int eType, unsigned int numKeys, unsigned int* pLastIdx, unsigned char ucSize); // NiFloatKey::GenInterp  // src: PDB 1.10.155

// BSTreadTransfInterpolator::Update  // src: PC_PDB_2019 0x141c4a3b0
bool __fastcall BSTreadTransfInterpolator_Update_NiQuatTransform(BSTreadTransfInterpolator* thisPtr, float afTime, NiObjectNET* pTarget, void* pValue)
{
    NiFloatData* data = thisPtr->spLerpData;
    unsigned int uinumLerpKeys = data->m_uiNumKeys;
    int elerpType = data->m_eType;
    unsigned char uclerpSize = data->m_ucKeySize;
    float currentTime = afTime;
    NiFloatKey* plerpKeys = data->m_pkKeys;

    if (uinumLerpKeys != 0)
    {
        unsigned int uitempLast = thisPtr->uiLastLerpIdx;
        float fnewLerp = NiFloatKey_GenInterp(afTime, plerpKeys, elerpType, uinumLerpKeys, &uitempLast, uclerpSize);
        bool wentBack = currentTime < thisPtr->m_fLastTime;
        thisPtr->uiLastLerpIdx = uitempLast;
        float result = fnewLerp;
        if (wentBack)
        {
            float curr = thisPtr->fCurrLerp;
            if (result < curr)
                thisPtr->fDiffLerp = (1.0f - curr) + result;
            else
                thisPtr->fDiffLerp = result - curr;
        }
        else
        {
            thisPtr->fDiffLerp = result - thisPtr->fCurrLerp;
        }
        thisPtr->fCurrLerp = result;
    }
    thisPtr->m_fLastTime = currentTime;
    return true;
}

// @f4 0x142af1e60  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator;

// Dynamic initializer: the scale is the numerator over the square root of the base value.
void init_ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator()
{
    ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator = 1.000311f / sqrtf(0.959066f);
}

// @f4 0x142af1e80  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSTreadTransfInterpolator;

void init_ISQRT_FACTOR_BSTreadTransfInterpolator()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSTreadTransfInterpolator = result;
}
