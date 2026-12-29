// NiTriBasedGeom: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiGeometry.h"

class NiRTTI;
class NiStream;

class NiTriBasedGeom : public NiGeometry
{
public:
    virtual ~NiTriBasedGeom();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
};   // 0x150
