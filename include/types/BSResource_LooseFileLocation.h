// BSResource::LooseFileLocation: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSResource_Location.h"

namespace BSResource {
class LooseFileLocation : public BSResource::Location
{
public:
    virtual ~LooseFileLocation();
};
}   // namespace BSResource
