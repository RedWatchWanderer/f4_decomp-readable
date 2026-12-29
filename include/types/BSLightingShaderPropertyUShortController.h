// BSLightingShaderPropertyUShortController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatInterpController.h"

class NiCloningProcess;
class NiObject;

class BSLightingShaderPropertyUShortController : public NiFloatInterpController
{
public:
    virtual ~BSLightingShaderPropertyUShortController();
    virtual NiObject *CreateClone(NiCloningProcess &);

    unsigned int uiType;   // 0x50
};   // 0x58
