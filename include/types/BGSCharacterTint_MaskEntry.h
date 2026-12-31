// BGSCharacterTint::MaskEntry: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BGSCharacterTint_Entry.h"

namespace BGSCharacterTint {
class MaskEntry : public BGSCharacterTint::Entry
{
public:
    virtual ~MaskEntry();
};
}   // namespace BGSCharacterTint
