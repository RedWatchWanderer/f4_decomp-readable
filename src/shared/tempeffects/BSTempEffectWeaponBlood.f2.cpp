// Functions of shared/tempeffects/BSTempEffectWeaponBlood in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1407392b0
namespace ns_BSTempEffectWeaponBlood_SetBlood {
extern const float real_3f800000;
extern const float fWeaponBloodLifetime_uValue_str;
extern const float fWeaponBloodFalloffThreshold_uValue_str;
extern const float fWeaponBloodAlphaToRGBScale_uValue_str;

struct FadeTarget;
void BSShaderUtil_SetWeaponBloodAmount(FadeTarget* target, float value);
void BSEffectShader_SetBloodParams(float a, float b);

struct FadeController {
    void BSTempEffectWeaponBlood_SetBlood(float value, bool force);

    uint8_t unk00[0x10];
    float fadeEnd;
    uint8_t unk14[0xc];
    float fadeStart;
    uint8_t unk24[0xc];
    FadeTarget* target;
    float current;
};

// Sets the fade amount (clamped to 0..1).
void FadeController::BSTempEffectWeaponBlood_SetBlood(float value, bool force) {
    if (value > real_3f800000) {
        value = real_3f800000;
    } else if (!(value >= 0.0f)) {
        value = 0.0f;
    }
    if (force || value < current) {
        current = value;
        BSShaderUtil_SetWeaponBloodAmount(target, value);
    }
    BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);
    if (force) {
        fadeEnd = fWeaponBloodLifetime_uValue_str + fadeStart;
    }
}
}   // namespace ns_BSTempEffectWeaponBlood_SetBlood

// @f4 0x140739330
namespace ns_BSTempEffectWeaponBlood_AddBlood {
extern "C" void BSShaderUtil_SetWeaponBloodAmount(void* self, float amount);
extern "C" void BSEffectShader_SetBloodParams(float a, float b);
extern "C" float real_3f800000;
extern "C" float fWeaponBloodAlphaToRGBScale_uValue_str;
extern "C" float fWeaponBloodFalloffThreshold_uValue_str;
extern "C" float fWeaponBloodLifetime_uValue_str;

struct Cls {
    uint8_t unk00[0x10];
    float unk10;
    uint8_t unk14[0xc];
    float unk20;
    uint8_t unk24[0xc];
    void* unk30;
    float unk38;
};

extern "C" void BSTempEffectWeaponBlood_AddBlood(Cls* self, float xmm1)
{
    float v = xmm1 + self->unk38;
    float one = real_3f800000;
    if (v > one) {
        v = one;
    } else if (v < 0.0f) {
        v = 0.0f;
    }
    self->unk38 = v;
    BSShaderUtil_SetWeaponBloodAmount(self->unk30, v);
    BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);
    self->unk10 = fWeaponBloodLifetime_uValue_str + self->unk20;
}
}   // namespace ns_BSTempEffectWeaponBlood_AddBlood

// @f4 0x140739410
namespace ns_BSTempEffectWeaponBlood_Update {
extern const float real_3f800000;
extern unsigned char BSTempEffectWeaponBlood_EffectMap_at_8[];
extern unsigned __int64 BSTempEffectWeaponBlood_EffectMap_pTable;
extern float fWeaponBloodFadeDuration_uValue_str;
extern float fWeaponBloodFalloffThreshold_uValue_str;
extern float fWeaponBloodAlphaToRGBScale_uValue_str;

extern char BSTempEffect_Update(void* pEffect, float fDelta);
extern void BSEffectShader_SetBloodParams(float fFalloff, float fScale);
extern void BSCRC32_GenerateCRC_uint64(unsigned int* pCRC, unsigned __int64 key, int iZero);
extern void BSShaderUtil_SetWeaponBloodAmount(void* pWeapon, float fAmount);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(unsigned char* pTable, unsigned __int64 pData, unsigned int uCRC, void** ppKey, void* pFunctor);

struct NiObjectBase {
    void* pVftable;
    unsigned int nRefCount;
    unsigned int nReserved;
};

class TESObjectCELL;
struct BSTempEffect {
    NiObjectBase base;
    float fLifetime;          // 0x10
    TESObjectCELL* pCell;              // 0x18
    float fAge;               // 0x20
    bool bInitialized;        // 0x24
    unsigned char pad1[3];
    unsigned int uiEffectID;  // 0x28
    unsigned int pad2;        // 0x2c
};

class NiAVObject;
struct BSTempEffectWeaponBlood : BSTempEffect {
    NiAVObject* spWeapon;        // 0x30
    float fBloodAmount;    // 0x38
};

// BSTempEffectWeaponBlood::Update  // src: PDB 1.10.155
char BSTempEffectWeaponBlood_Update(BSTempEffectWeaponBlood* pThis, float fDelta)
{
    char bResult = BSTempEffect_Update(pThis, fDelta);
    BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);

    if (!bResult) {
        float fDiff = pThis->fAge - pThis->fLifetime;
        float fFade = fWeaponBloodFadeDuration_uValue_str;
        if (fDiff <= fFade) {
            float fAlpha = (fFade - fDiff) / fFade;
            float fBound = real_3f800000;
            if (fAlpha > fBound || (fBound = 0.0f, fAlpha < fBound))
                fAlpha = fBound;

            if (fAlpha < pThis->fBloodAmount) {
                void* pWeapon = pThis->spWeapon;
                pThis->fBloodAmount = fAlpha;
                BSShaderUtil_SetWeaponBloodAmount(pWeapon, fAlpha);
            }

            BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);
            return 1;
        }

        void* arKey = pThis->spWeapon;
        unsigned int aiCRC;
        BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)arKey, 0);

        char arFunctor;
        BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(BSTempEffectWeaponBlood_EffectMap_at_8, BSTempEffectWeaponBlood_EffectMap_pTable, aiCRC, &arKey, &arFunctor);
    }

    return bResult;
}
}   // namespace ns_BSTempEffectWeaponBlood_Update
