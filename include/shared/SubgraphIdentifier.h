#pragma once
#include "f4_common.h"

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;

    bool operator==(const SubgraphIdentifier& arOther) const { return ulIdentifier == arOther.ulIdentifier; }   // 0x1400352e0
};
