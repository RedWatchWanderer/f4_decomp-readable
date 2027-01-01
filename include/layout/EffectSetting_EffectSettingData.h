// EffectSetting::EffectSettingData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSArtObject;
class BGSDualCastData;
class BGSExplosion;
class BGSImpactDataSet;
class BGSPerk;
class BGSReferenceEffect;
class SpellItem;
class TESEffectShader;
class TESForm;
class TESImageSpaceModifier;
class TESObjectLIGH;

namespace layout {
struct ActorValueInfo;
struct BGSProjectile;

struct EffectSetting_EffectSettingData
{
    unsigned int iFlags;   // 0x00
    float fBaseCost;   // 0x04
    ::TESForm* pAssociatedForm;   // 0x08
    ActorValueInfo* pAssociatedSkill;   // 0x10
    ActorValueInfo* pResistVariable;   // 0x18
    short iNumCounterEffects;   // 0x20
    char pad22[0x6];
    ::TESObjectLIGH* pLight;   // 0x28
    float fTaperWeight;   // 0x30
    char pad34[0x4];
    ::TESEffectShader* pEffectShader;   // 0x38
    ::TESEffectShader* pEnchantEffect;   // 0x40
    int iMinimumSkill;   // 0x48
    int iSpellmakingArea;   // 0x4c
    float fSpellmakingChargeTime;   // 0x50
    float fTaperCurve;   // 0x54
    float fTaperDuration;   // 0x58
    float fSecondaryAVWeight;   // 0x5c
    int eArchetype;   // 0x60
    char pad64[0x4];
    ActorValueInfo* pPrimaryAV;   // 0x68
    BGSProjectile* pProjectileBase;   // 0x70
    ::BGSExplosion* pExplosion;   // 0x78
    int eCastingType;   // 0x80
    int eDelivery;   // 0x84
    ActorValueInfo* pSecondaryAV;   // 0x88
    ::BGSArtObject* pCastingArt;   // 0x90
    ::BGSArtObject* pHitEffectArt;   // 0x98
    ::BGSImpactDataSet* pImpactDataSet;   // 0xa0
    float fSkillUsageMult;   // 0xa8
    char padac[0x4];
    ::BGSDualCastData* pDualCastData;   // 0xb0
    float fDualCastScale;   // 0xb8
    char padbc[0x4];
    ::BGSArtObject* pEnchantEffectArt;   // 0xc0
    ::BGSReferenceEffect* pHitVisuals;   // 0xc8
    ::BGSReferenceEffect* pEnchantVisuals;   // 0xd0
    ::SpellItem* pEquipAbility;   // 0xd8
    ::TESImageSpaceModifier* pImageSpaceMod;   // 0xe0
    ::BGSPerk* pPerk;   // 0xe8
    int eCastingSoundLevel;   // 0xf0
    float fAIScore;   // 0xf4
    float fAIDelayTime;   // 0xf8
    char padfc[0x4];
};   // 0x100
}
