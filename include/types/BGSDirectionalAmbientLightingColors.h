// BGSDirectionalAmbientLightingColors: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESFile;

class BGSDirectionalAmbientLightingColors
{
public:
    void Load(TESFile *);

    unsigned int uiColorValuesA[7];   // 0x0
    float fFresnelPower;   // 0x1c
};   // 0x20
