// CombatCoveredPathParameters: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatCoveredPathParameters
{
public:
    CombatCoveredPathParameters(float, float, float, unsigned int);
    float QAdvanceDistance() const;
    float QStopDistance() const;
    float QActorHeading() const;
    unsigned int QCoverKey() const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    float fAdvanceDistance;   // 0x0
    float fStopDistance;   // 0x4
    float fActorHeading;   // 0x8
    unsigned int uiCoverKey;   // 0xc
};   // 0x10
