#pragma once
#include "f4_common.h"

struct SubgraphHandle {
    unsigned __int64 ulHandle;

    bool operator==(const SubgraphHandle& arOther) const { return ulHandle == arOther.ulHandle; }   // 0x1416f9420
};
