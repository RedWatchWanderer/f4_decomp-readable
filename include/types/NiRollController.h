// NiRollController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatController.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class NiRollController : public NiFloatController
{
public:
    virtual ~NiRollController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void Update(NiUpdateData &);
};   // 0x58
