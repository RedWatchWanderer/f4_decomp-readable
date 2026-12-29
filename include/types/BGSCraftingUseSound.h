// BGSCraftingUseSound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSSoundDescriptorForm;
class TESFile;
class TESForm;

class BGSCraftingUseSound : public BaseFormComponent
{
public:
    virtual ~BGSCraftingUseSound();
    void Load(TESFile *);
    virtual void InitComponent(TESForm *);

    BGSSoundDescriptorForm *pCraftingUseSound;   // 0x8
};   // 0x10
