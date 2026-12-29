// MouseMoveEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IDEvent.h"

class MouseMoveEvent : public IDEvent
{
public:
    virtual ~MouseMoveEvent();

    int iMouseInputX;   // 0x38
    int iMouseInputY;   // 0x3c
};   // 0x40
