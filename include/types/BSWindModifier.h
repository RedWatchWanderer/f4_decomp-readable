// BSWindModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSWindModifier : public NiPSysModifier
{
public:
    virtual ~BSWindModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSWindModifier *, NiCloningProcess &);
    virtual bool IsEqual(NiObject *);

    float fStrength;   // 0x30
};   // 0x38
