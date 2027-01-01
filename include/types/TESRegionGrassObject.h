// TESRegionGrassObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESRegionObjectBase.h"

class NiPoint3;
class TESGrass;
class TESLandTexture;
class TESWorldSpace;

class TESRegionGrassObject : public TESRegionObjectBase
{
public:
    // src: PC_PDB_2019
    enum REGION_GRASS_OBJECT_VALID
    {
        RGOV_VALID,
        RGOV_INVALID_GENERAL,
        RGOV_INVALID_DELETED,
        RGOV_INVALID_NOT_GRASS,
        RGOV_INVALID_MODEL_LENGTH,
    };

    virtual ~TESRegionGrassObject();
    virtual TESLandTexture *GetParentTexture() const;
    virtual void SetParentTexture(TESLandTexture *);
    virtual TESRegionGrassObject *Copy(TESRegionGrassObject *) const;
    virtual float GetGenerateChance(const NiPoint3 &, TESWorldSpace *, bool);
    virtual int GetID() const;

    TESGrass *pObject;   // 0x8
    TESLandTexture *pParent;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int ValidObject(TESGrass *);
};   // 0x18
