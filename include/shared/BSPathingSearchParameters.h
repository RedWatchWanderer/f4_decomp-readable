#pragma once
#include "f4_common.h"

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
class BSPathingStreamWrite;
class BSPathingStreamRead;
struct BSPathingSearchParameters {
    // src: PC_PDB_2019
    enum FLAGS
    {
        ALLOW_INCOMPLETE_PATH = 1,
        GO_DIRECT_IF_PATHING_FAILS,
        IGNORE_SMOOTHING_IF_FAILS = 4,
        USE_PREFERRED_PATH = 8,
        REQUIRES_HAVOK = 16,
        AVOID_PREFERRED_PATH = 32,
        MUST_QUEUE = 64,
        CAN_SHORTCUT = 128,
        ALLOW_UNATTACHED_CELL = 256,
        PROCESS_SYNCHRONOUSLY = 512,
        RESOLVE_GOAL_TO_CLOSEST = 1024,
    };

    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned short QFlags() const;
    bool QFlag(int) const;
    void SetFlag(int);
    void ClearFlag(int);
    void Write(BSPathingStreamWrite &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Read(BSPathingStreamRead &);
};
