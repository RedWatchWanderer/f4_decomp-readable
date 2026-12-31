// PipboySubMenu: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

struct PipboyValueChangedEvent;

class PipboySubMenu
{
public:
    virtual ~PipboySubMenu();
    virtual int ProcessEvent(const PipboyValueChangedEvent &, void *);   // BSTEventSource<PipboyValueChangedEvent> *
    virtual void UpdateData();
};
