// TESRegionPoint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"

class TESRegionPoint
{
public:
    TESRegionPoint *Copy(TESRegionPoint *) const;
    float GetDistance(const TESRegionPoint *) const;
    float GetDistanceSquared(const TESRegionPoint *) const;
    static float XIntercept(const TESRegionPoint *, const TESRegionPoint *, float);
    static bool LineSegmentsIntersect(const TESRegionPoint *, const TESRegionPoint *, const TESRegionPoint *, const TESRegionPoint *);
    static bool PointLiesOnLine(const TESRegionPoint *, const TESRegionPoint *, const TESRegionPoint *, float);

    NiPoint2 Point;   // 0x0
};   // 0x8
