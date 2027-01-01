// BSScript::ObjectTypeInfo: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSScript_IComplexType.h"

namespace BSScript {
class ObjectTypeInfo : public BSScript::IComplexType
{
public:
    // src: PC_PDB_2019
    enum ParentTraversalOrder
    {
        PARENTS_FIRST,
        THIS_TYPE_ONLY,
        PARENTS_LAST,
    };

    virtual ~ObjectTypeInfo();
};
}   // namespace BSScript
