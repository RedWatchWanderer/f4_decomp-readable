// Scaleform::FmtResource: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform {
class FmtResource
{
public:
    virtual ~FmtResource();
    virtual unsigned int Reflect(void **) const;   // const Scaleform::FmtResource::TAttrs *&
};
}   // namespace Scaleform
