// BSMultiBoundAABB: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSMultiBoundShape.h"

class NiPlane;

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundAABB();
    virtual bool IntersectPlane(const NiPlane &) const;
};
