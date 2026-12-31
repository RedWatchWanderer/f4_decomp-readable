// BSDeferredDecal::BSDFDecal: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

namespace BSDeferredDecal {
class BSDFDecal : public NiRefObject
{
public:
    virtual ~BSDFDecal();
};
}   // namespace BSDeferredDecal
