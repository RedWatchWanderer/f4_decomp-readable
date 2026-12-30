// BGSEntryPointFunctionData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSPerk;
class BGSPerkEntry;
class TESFile;
class TESForm;

class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    virtual int GetType() const;
    virtual void InitItem(TESForm *);
    virtual void ApplyOnAdd(TESForm *, BGSPerkEntry *);
    virtual BGSEntryPointFunctionData *CheckConvert(unsigned char) const;
    virtual bool LoadImpl(TESFile *);
    bool Load(TESFile *);
    unsigned short GetID() const;
    void SetParentPerk(BGSPerk *);
    static BGSEntryPointFunctionData *CreateFunctionDataOfType(int, BGSPerk *, unsigned short);

    BGSPerk *pParent;   // 0x8
    unsigned short ID;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSPerk *GetParentPerk() const;
};   // 0x18
