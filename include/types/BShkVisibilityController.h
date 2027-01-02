// BShkVisibilityController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "types/BShkFloatController.h"

class NiAVObject;
class hkbGeneratorOutput;

class BShkVisibilityController : public BShkFloatController
{
public:
    BShkVisibilityController();
    virtual void Sync(const hkbGeneratorOutput &);
    NiAVObject *QAVObjectTarget() const;
};   // 0x18
