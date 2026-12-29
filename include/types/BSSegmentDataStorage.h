// BSSegmentDataStorage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiPointer.h"

class BSGeometrySegmentData;
class NiRTTI;

class BSSegmentDataStorage : public NiExtraData
{
public:
    virtual ~BSSegmentDataStorage();
    virtual const NiRTTI *GetRTTI() const;

    NiPointer<BSGeometrySegmentData> spSegmentData;   // 0x18
};   // 0x20
