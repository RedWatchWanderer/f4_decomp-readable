// BGSMessageIcon: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "types/TESIcon.h"

class BaseFormComponent;
class TESFile;

class BGSMessageIcon : public BaseFormComponent
{
public:
    virtual ~BGSMessageIcon();
    static void LoadMessageIcon(BGSMessageIcon *, TESFile *);
    virtual void CopyComponent(BaseFormComponent *);
    void SetMessageIconTextureName(const char *);

    TESIcon Icon;   // 0x8
};   // 0x18
