// NiPSysInitialRotSpeedCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierFloatCtlr.h"

class NiObject;
class NiRTTI;

class NiPSysInitialRotSpeedCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysInitialRotSpeedCtlr();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool IsEqual(NiObject *);
};   // 0x60
