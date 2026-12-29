// PathingRequestHide: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "types/PathingRequest.h"

class PathingRequestHide : public PathingRequest
{
public:
    virtual ~PathingRequestHide();

    BSPathingLocation ThreatLocation;   // 0x140
    float fMinHideDistance;   // 0x170
};   // 0x178
