// FlashHitIndicator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HUDComponentBase.h"

class HUDDataBase;

class FlashHitIndicator : public HUDComponentBase
{
public:
    virtual ~FlashHitIndicator();
    virtual bool ProcessHUDMessage(const HUDDataBase &);
};   // 0xf8
