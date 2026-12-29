// BSShaderMaterialExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BSShaderMaterial;
class NiRTTI;

class BSShaderMaterialExtraData : public NiExtraData
{
public:
    virtual ~BSShaderMaterialExtraData();
    virtual const NiRTTI *GetRTTI() const;

    BSShaderMaterial *pSecondaryMaterial;   // 0x18
};   // 0x20
