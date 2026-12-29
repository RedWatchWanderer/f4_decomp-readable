// NiPSysColorModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiColorA;
class NiColorData;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;

class NiPSysColorModifier : public NiPSysModifier
{
public:
    virtual ~NiPSysColorModifier();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPSysColorModifier *, NiCloningProcess &);
    static NiObject *CreateObject();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);

    NiPointer<NiColorData> m_spColorData;   // 0x30
    float m_fLoKeyTime;   // 0x38
    float m_fHiKeyTime;   // 0x3c
};   // 0x40
