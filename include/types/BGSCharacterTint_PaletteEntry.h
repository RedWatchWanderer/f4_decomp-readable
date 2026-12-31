// BGSCharacterTint::PaletteEntry: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BGSCharacterTint_MaskEntry.h"

namespace BGSCharacterTint {
class PaletteEntry : public BGSCharacterTint::MaskEntry
{
public:
    virtual ~PaletteEntry();
};
}   // namespace BGSCharacterTint
