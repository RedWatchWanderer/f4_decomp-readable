// NiPSysAirFieldSpreadCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierFloatCtlr.h"

class NiRTTI;

class NiPSysAirFieldSpreadCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysAirFieldSpreadCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetTargetFloatValue(float &);
};   // 0x60
