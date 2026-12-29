// NiPSysModifierBoolCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierCtlr.h"

class NiRTTI;
class NiStream;

class NiPSysModifierBoolCtlr : public NiPSysModifierCtlr
{
public:
    virtual ~NiPSysModifierBoolCtlr();
    virtual void GetTargetBoolValue(bool &);
    virtual void SetTargetBoolValue(bool);
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
};   // 0x60
