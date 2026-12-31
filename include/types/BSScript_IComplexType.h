// BSScript::IComplexType: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSScript {
class IComplexType
{
public:
    virtual ~IComplexType();
    virtual int GetRawType() const;
};
}   // namespace BSScript
