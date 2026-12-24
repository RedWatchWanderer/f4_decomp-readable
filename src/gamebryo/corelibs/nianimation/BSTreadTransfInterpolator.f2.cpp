// Functions of gamebryo/corelibs/nianimation/BSTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c4a3b0
namespace ns_BSTreadTransfInterpolator_Update_float_NiObjectNET_NiQuatTransform {
struct NiFloatData // src: PDB 1.10.155
{
    char pad0[0x10];
    unsigned int m_uiNumKeys;  // 0x10
    void* m_pkKeys;            // 0x18
    int m_eType;               // 0x20
    unsigned char m_ucKeySize; // 0x24
};

struct NiKeyBasedInterpolator // src: PDB 1.10.155
{
    char pad0[0x10];
    float m_fLastTime; // 0x10
    char pad1[0x4];
};

struct BSTreadTransfInterpolator : NiKeyBasedInterpolator // src: PDB 1.10.155
{
    void* Links;                // 0x18
    unsigned int uiNumLinks;    // 0x20
    float fCurrLerp;            // 0x24
    float fDiffLerp;            // 0x28
    unsigned int uiLastLerpIdx; // 0x2c
    NiFloatData* spLerpData;    // 0x30
};

extern const float real_3f800000;

float __fastcall NiFloatKey_GenInterp(float afTime, void* pkKeys, int eType, unsigned int numKeys, unsigned int* pLastIdx, unsigned char ucSize); // NiFloatKey::GenInterp  // src: PDB 1.10.155

// BSTreadTransfInterpolator::Update  // src: PC_PDB_2019 0x141c4a3b0
bool __fastcall BSTreadTransfInterpolator_Update_float_NiObjectNET_NiQuatTransform(BSTreadTransfInterpolator* thisPtr, float afTime, void* pTarget, void* pValue)
{
    NiFloatData* data = thisPtr->spLerpData;
    unsigned int numKeys = data->m_uiNumKeys;
    int eType = data->m_eType;
    unsigned char ucSize = data->m_ucKeySize;
    float currentTime = afTime;
    void* keys = data->m_pkKeys;

    if (numKeys != 0)
    {
        unsigned int lastIdx = thisPtr->uiLastLerpIdx;
        float interp = NiFloatKey_GenInterp(afTime, keys, eType, numKeys, &lastIdx, ucSize);
        bool wentBack = currentTime < thisPtr->m_fLastTime;
        thisPtr->uiLastLerpIdx = lastIdx;
        float result = interp;
        if (wentBack)
        {
            float curr = thisPtr->fCurrLerp;
            if (result < curr)
                thisPtr->fDiffLerp = (real_3f800000 - curr) + result;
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
}   // namespace ns_BSTreadTransfInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x142af1e60
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator {
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator;

// Dynamic initializer: the scale is the numerator over the square root of the base value.
void init_ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator()
{
    ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator = real_3f800a31 / sqrtf(real_3f758559);
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator

// @f4 0x142af1e80
namespace ns_init_ISQRT_FACTOR_BSTreadTransfInterpolator {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSTreadTransfInterpolator;

void init_ISQRT_FACTOR_BSTreadTransfInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSTreadTransfInterpolator = result;
}
}   // namespace ns_init_ISQRT_FACTOR_BSTreadTransfInterpolator
