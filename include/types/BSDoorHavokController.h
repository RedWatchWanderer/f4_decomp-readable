// BSDoorHavokController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class TESObjectREFR;

class BSDoorHavokController : public NiTimeController
{
public:
    virtual ~BSDoorHavokController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static void ReenableDoors();
    static void ReleaseDoor(TESObjectREFR *);

    bool bFirst;   // 0x48
};   // 0x50
