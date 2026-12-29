// BGSImpactData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/DecalData.h"
#include "types/TESModel.h"

class BGSExplosion;
class BGSHazard;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class NiPoint3A;

class BGSImpactData : public TESForm, public TESModel
{
public:
    virtual ~BGSImpactData();
    virtual void InitializeData();
    virtual void InitItemImpl();
    float GetMaxFootstepParticleDist() const;
    static void CalculateOrientationVector(int, const NiPoint3A &, const NiPoint3A &, bool, NiPoint3A &);

    __declspec(align(8)) uint8_t Data[0x18];   // BGSImpactData::IMPACT_DATA_DATA, 0x50
    BGSTextureSet *pDecalTextureSet;   // 0x68
    BGSTextureSet *pDecalTextureSet2;   // 0x70
    BGSSoundDescriptorForm *pSound1;   // 0x78
    BGSSoundDescriptorForm *pSound2;   // 0x80
    BGSExplosion *pExplosion;   // 0x88
    BGSHazard *pHazard;   // 0x90
    DecalData DData;   // 0x98
    float MaxFootstepParticleDist;   // 0xbc
};   // 0xc0
