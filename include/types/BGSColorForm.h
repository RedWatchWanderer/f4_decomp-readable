// BGSColorForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/TESFullName.h"

class TESFile;

class BGSColorForm : public TESForm, public TESFullName
{
public:
    virtual ~BGSColorForm();
    virtual bool Load(TESFile *);
    bool QPlayable() const;

    union
    {
        unsigned int uiColor;   // 0x30
        float fRemappingIndex;   // 0x30
    };
    TESCondition Conditions;   // 0x38
    unsigned int uiFlags;   // 0x40
};   // 0x48
