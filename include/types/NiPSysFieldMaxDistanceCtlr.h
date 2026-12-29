// NiPSysFieldMaxDistanceCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierFloatCtlr.h"

class NiRTTI;

class NiPSysFieldMaxDistanceCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysFieldMaxDistanceCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SetTargetFloatValue(float);
};   // 0x60
