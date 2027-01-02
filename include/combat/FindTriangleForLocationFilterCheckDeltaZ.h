// FindTriangleForLocationFilterCheckDeltaZ: struct
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "shared/FindTriangleForLocationFilter.h"

class BSNavmesh;
class NiPoint3;

struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationFilterCheckDeltaZ(float, float);
    FindTriangleForLocationFilterCheckDeltaZ();
    void Setup(float, float);
    virtual bool IsValidTri(const NiPoint3 &, const BSNavmesh &, unsigned short, const NiPoint3 &);
    float QMaxDistanceAbove() const;
    float QMaxDistanceBelow() const;
    void SetMaxDistanceAbove(const float);
    void SetMaxDistanceBelow(const float);

    float fMaxDistAbove;   // 0x8
    float fMaxDistBelow;   // 0xc
};   // 0x10
