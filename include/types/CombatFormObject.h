// CombatFormObject: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class CombatFormObject
{
public:
    virtual ~CombatFormObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
};
