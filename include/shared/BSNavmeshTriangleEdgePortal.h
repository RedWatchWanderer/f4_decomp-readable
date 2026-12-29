#pragma once
#include "f4_common.h"

struct BSNavmeshTriangleEdgePortal {
    unsigned otherMeshID;
    unsigned short triangle;
    unsigned char edgeIndex;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetInvalid();
    bool IsValid() const;
};
