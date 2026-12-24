#pragma once
#include "f4_common.h"
#include "shared/BSNavmeshTriangleEdgePortal.h"

struct BSNavmeshEdgeExtraInfo {
    unsigned type;
    BSNavmeshTriangleEdgePortal portal;
};
