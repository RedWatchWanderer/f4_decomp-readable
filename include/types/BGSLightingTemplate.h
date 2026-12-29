// BGSLightingTemplate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BGSDirectionalAmbientLightingColors.h"
#include "types/INTERIOR_DATA.h"

class BGSGodRays;
class TESFile;

class BGSLightingTemplate : public TESForm
{
public:
    virtual ~BGSLightingTemplate();
    unsigned int GetDataDirectionalZ();
    float GetDataFogHighNearColorScale();
    float GetDataFogHighFarColorScale();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    INTERIOR_DATA Data;   // 0x20
    BGSGodRays *pGodRays;   // 0xb0
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors;   // 0xb8
};   // 0xd8
