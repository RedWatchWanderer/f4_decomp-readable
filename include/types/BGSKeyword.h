// BGSKeyword: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"

class BGSAttractionRule;
class TESFile;

class BGSKeyword : public TESForm
{
public:
    virtual ~BGSKeyword();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    bool QRestrictedKeyword() const;
    bool IsType(int) const;
    virtual void InitItemImpl();
    const char *GetDisplayName() const;
    static BGSAttractionRule *GetAttractionRuleForKeyword(const BGSKeyword *);
    static unsigned short GetIndexForTypedKeyword(const BGSKeyword *, int);
    static BGSKeyword *GetTypedKeywordByIndex(int, unsigned short);
    virtual bool SetFormEditorID(const char *);
    virtual const char *GetFormEditorID() const;

    BSFixedString cFormEditorID;   // 0x20
};   // 0x28
