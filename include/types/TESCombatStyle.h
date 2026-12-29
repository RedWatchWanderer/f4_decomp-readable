// TESCombatStyle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/CombatStyleCloseRangeData.h"
#include "types/CombatStyleCoverData.h"
#include "types/CombatStyleFlightData.h"
#include "types/CombatStyleGeneralData.h"
#include "types/CombatStyleLongRangeData.h"
#include "types/CombatStyleMeleeData.h"
#include "types/CombatStyleRangedData.h"

class TESFile;

class TESCombatStyle : public TESForm
{
public:
    virtual ~TESCombatStyle();
    virtual void InitializeData();
    virtual bool Load(TESFile *);

    CombatStyleGeneralData GeneralData;   // 0x20
    CombatStyleMeleeData MeleeData;   // 0x50
    CombatStyleRangedData RangedData;   // 0x78
    CombatStyleCloseRangeData CloseRangeData;   // 0x7c
    CombatStyleLongRangeData LongRangeData;   // 0xa8
    CombatStyleCoverData CoverData;   // 0xbc
    CombatStyleFlightData FlightData;   // 0xc0
    unsigned int uiFlags;   // 0xe0
};   // 0xe8
