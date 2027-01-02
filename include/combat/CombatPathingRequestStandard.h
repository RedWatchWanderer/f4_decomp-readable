// CombatPathingRequestStandard: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathingRequest.h"

class BSPathingSolution;
class CombatPathBuilder;

class CombatPathingRequestStandard : public CombatPathingRequest
{
public:
    virtual unsigned int GetBuilderType() const;
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
};   // 0x168
