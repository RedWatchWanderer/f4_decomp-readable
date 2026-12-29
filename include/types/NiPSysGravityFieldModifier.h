// NiPSysGravityFieldModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPSysFieldModifier.h"

class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysGravityFieldModifier : public NiPSysFieldModifier
{
public:
    virtual ~NiPSysGravityFieldModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetDirection(const NiPoint3 &);
    void UpdateNoAttenuationNoDist(float, NiPSysData *);

    NiPoint3 m_kDirection;   // 0x50
    NiPoint3 m_kUnitDirection;   // 0x5c
};   // 0x68
