// ZoneEntry: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class TargetEntry;
class bhkWorld;

class ZoneEntry
{
public:
    virtual ~ZoneEntry();
    virtual TargetEntry *AddTarget(void *, unsigned int, unsigned int, bool &);   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > by value; hknpBodyId by value
    virtual void Run(const bhkWorld &, bool &);
};
