// TESObjectWEAP::InstanceData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSImpactDataSet;
class BGSZoomData;

namespace layout {
struct BSTArray_BGSMaterialSwap;
struct BSTArray_EnchantmentItem;
struct TESObjectWEAP_RangedData;

struct TESObjectWEAP_InstanceData
{
    char pad00[0x58];
    ::BGSImpactDataSet* pImpactDataSet;   // 0x58
    char pad60[0x30];
    ::BGSZoomData* pZoomData;   // 0x90
    TESObjectWEAP_RangedData* pRangedData;   // 0x98
    BSTArray_EnchantmentItem* pEnchantments;   // 0xa0
    BSTArray_BGSMaterialSwap* pMaterialSwapA;   // 0xa8
    char padb0[0x1c];
    float fReach;   // 0xcc
    char padd0[0x14];
    float fSecondaryDamage;   // 0xe4
    char pade8[0x18];
    float fColorRemappingIndex;   // 0x100
    char pad104[0xc];
    unsigned int uiFlags;   // 0x110
    char pad114[0x1e];
    unsigned short usAttackDamage;   // 0x132
    char pad134[0x2];
    unsigned char cAccuracyBonus;   // 0x136
    char eType;   // 0x137
};   // 0x138
}
