// BSScript::StructTypeInfo: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSScript_IComplexType.h"

namespace BSScript {
class StructTypeInfo : public BSScript::IComplexType
{
public:
    // src: PC_PDB_2019
    enum LinkValidState
    {
        NOT_LINKED,
        CURRENTLY_LINKING,
        LINKED_INVALID,
        LINKED_VALID,
    };

    virtual ~StructTypeInfo();
};
}   // namespace BSScript
