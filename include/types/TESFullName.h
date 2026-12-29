// TESFullName: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "shared/BGSLocalizedString.h"

class BGSLocalizedString;
class BaseFormComponent;
class TESFile;
class TESForm;

class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();
    virtual unsigned int GetFullNameLength() const;
    virtual const char *GetFullName() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    static unsigned int GetFullNameLength(TESForm *);
    static const char *GetFullName(const TESForm *);
    void SetFullName(const char *);
    static void LoadFullNameChunk(TESFullName *, TESFile *);
    static void SetSparseFullName(TESForm *, const BGSLocalizedString &);

    BGSLocalizedString strFullName;   // 0x8
};   // 0x10
