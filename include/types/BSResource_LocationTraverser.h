// BSResource::LocationTraverser: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSResource { class Location; }

namespace BSResource {
class LocationTraverser
{
public:
    virtual ~LocationTraverser();
    virtual void ProcessName(const char *, BSResource::Location &);
};
}   // namespace BSResource
