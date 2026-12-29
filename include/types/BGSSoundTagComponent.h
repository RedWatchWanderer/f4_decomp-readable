// BGSSoundTagComponent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BaseFormComponent;
class TESFile;
class TESForm;

class BGSSoundTagComponent : public BaseFormComponent
{
public:
    virtual ~BGSSoundTagComponent();
    void Load(TESFile *);
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
    virtual void CopyComponent(BaseFormComponent *);
};   // 0x8
