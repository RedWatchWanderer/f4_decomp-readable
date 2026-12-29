#pragma once
#include "f4_common.h"
#include "shared/BSNavmeshTriangleEdgePortal.h"

class BSPathingStreamWrite;
struct BSNavmeshEdgeExtraInfo {
    unsigned type;
    BSNavmeshTriangleEdgePortal portal;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
};
