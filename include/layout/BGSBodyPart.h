// BGSBodyPart: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/PART_DATA.h"

class BGSArtObject;
class BGSMaterialType;
class BGSTextureSet;

namespace layout {
struct BGSBodyPart
{
    char pad00[0x80];
    PART_DATA Data;   // 0x80
    ::BGSArtObject* pDismemberBlood;   // 0x128
    ::BGSMaterialType* pBloodImpactMaterial;   // 0x130
    char pad138[0x10];
    ::BGSTextureSet* pMeatCollarTextureSet;   // 0x148
};   // 0x150
}
