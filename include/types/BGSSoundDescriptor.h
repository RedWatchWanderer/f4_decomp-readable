// BGSSoundDescriptor: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "shared/BSISoundDescriptor.h"

class BGSSoundCategory;
class TESFile;
class TESForm;

class BGSSoundDescriptor : public BSISoundDescriptor
{
public:
    BGSSoundDescriptor();
    virtual ~BGSSoundDescriptor();
    virtual void InitItem(TESForm *);
    virtual void Load(TESFile *);
    const unsigned int GetType() const;
    float GetMaxAudibleDistance() const;
    bool GetIsLoop() const;
    const BGSSoundCategory *QCategory() const;
    void SetCategory(BGSSoundCategory *);
    bool HasChildForm(const TESForm *, unsigned int) const;
    unsigned int QAlternate() const;
    virtual unsigned int DoGetType() const = 0;
    virtual float DoGetMaxAudibleDistance() const = 0;
    virtual bool DoGetIsLoop() const = 0;
    virtual bool DoHasChildForm(const TESForm *, unsigned int) const;

    BGSSoundCategory *pCategory;   // 0x8
    unsigned int uiAlternateID;   // 0x10
};   // 0x18
