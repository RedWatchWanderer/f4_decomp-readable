// hkbStringCondition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbCondition.h"

class hkbStringCondition : public hkbCondition
{
public:
    virtual ~hkbStringCondition();

    hkStringPtr m_conditionString;   // 0x10
};   // 0x18
