// CombatMovementRequest: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/CombatSharedObject.h"

class CombatMovementRequest : public CombatSharedObject
{
public:
    virtual ~CombatMovementRequest();
    virtual void Start();
    virtual void Update();
    virtual void Clear();
};
