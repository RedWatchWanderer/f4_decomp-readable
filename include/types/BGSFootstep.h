// BGSFootstep: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"

class BGSImpactDataSet;
class TESFile;

class BGSFootstep : public TESForm
{
public:
    virtual ~BGSFootstep();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    BSFixedString TagString;   // 0x20
    BGSImpactDataSet *pImpactSet;   // 0x28
};   // 0x30
