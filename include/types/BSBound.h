// BSBound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiPoint3.h"

class NiObjectNET;
class NiRTTI;
class NiStream;

class BSBound : public NiExtraData
{
public:
    virtual ~BSBound();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    static BSBound *Find(const NiObjectNET *);

    NiPoint3 Center;   // 0x18
    NiPoint3 Extents;   // 0x24
};   // 0x30
