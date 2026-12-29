// PathingRequestFlee: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequest.h"

class BSPathingRequest;

class PathingRequestFlee : public PathingRequest
{
public:
    virtual ~PathingRequestFlee();
    virtual void CopyTo(BSPathingRequest *) const;

    float fMinFleeDistance;   // 0x140
};   // 0x148
