// FindClosestLandingZoneFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class TESObjectREFR;

class FindClosestLandingZoneFunctor
{
public:
    bool IsLandingAreaClear(TESObjectREFR *);

    NiPoint3 StartLocation;   // 0x0
    float fClosestLandMarkerDistanceSquared;   // 0xc
    TESObjectREFR *pClosestLandMarker;   // 0x10
    float fClosestCrashMarkerDistanceSquared;   // 0x18
    TESObjectREFR *pClosestCrashMarker;   // 0x20
};   // 0x28
