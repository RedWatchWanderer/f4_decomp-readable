// TargetEntry: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class ZoneEntry;
class bhkWorld;

class TargetEntry
{
public:
    virtual ~TargetEntry();
    virtual void Run(const bhkWorld &, ZoneEntry *, bool &);
    virtual void DataSetupFinished(ZoneEntry *, bool);
};
