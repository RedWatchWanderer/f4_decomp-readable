// BSAttachTechniques::AttachTechniqueInput: struct
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSAttachTechniques {
struct AttachTechniqueInput
{
    virtual ~AttachTechniqueInput();
    virtual void Clear();
};
}   // namespace BSAttachTechniques
