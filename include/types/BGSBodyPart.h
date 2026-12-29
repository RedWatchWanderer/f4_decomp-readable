// BGSBodyPart: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/BGSLocalizedString.h"
#include "types/PART_DATA.h"
#include "types/TESModel.h"

class Actor;
class ActorValueInfo;
class BGSArtObject;
class BGSMaterialType;
class BGSTextureSet;
class NiAVObject;
class TESFile;

class BGSBodyPart
{
public:
    bool Load(TESFile *);
    bool IsOnCripplePart() const;
    int GetPartType() const;
    const ActorValueInfo *QActorValue() const;
    static void ShowLimb(unsigned char, NiAVObject *);
    static void HideShowMeatcap(NiAVObject *, unsigned int, unsigned int, bool, bool);
    void RemoveOnCrippleArtObject(Actor *);

    BSFixedString NodeName;   // 0x0
    BSFixedString TargetName;   // 0x8
    BSFixedString HitReactionVariablePrefix;   // 0x10
    __declspec(align(8)) uint8_t RuntimeHitReactionData[0x28];   // BGSBodyPartDefs::HitReactionData, 0x18
    BGSLocalizedString PartName;   // 0x40
    BSFixedString GoreObjectName;   // 0x48
    TESModel ExplosionSpecialDebris;   // 0x50
    PART_DATA Data;   // 0x80
    BGSArtObject *pDismemberBlood;   // 0x128
    BGSMaterialType *pBloodImpactMaterial;   // 0x130
    BGSMaterialType *pOnCrippleBloodImpactMaterial;   // 0x138
    BGSTextureSet *pMeatCapTextureSet;   // 0x140
    BGSTextureSet *pMeatCollarTextureSet;   // 0x148
};   // 0x150
