// CombatObjectBase: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase(const CombatObjectBase &);
    CombatObjectBase() {}
    virtual ~CombatObjectBase();
    virtual unsigned int GetObjectType() const = 0;
    static unsigned int GenerateClassType(const char *);
    CombatObjectBase &operator=(const CombatObjectBase &);
};   // 0x10
