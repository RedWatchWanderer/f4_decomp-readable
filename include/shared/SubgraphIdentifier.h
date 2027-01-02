#pragma once
#include "f4_common.h"

struct SubgraphIdentifier {
#if defined(SUBGRAPHIDENTIFIER_SPECIAL_MEMBERS)
    // opt-in, because most files were matched with the plain number: #define SUBGRAPHIDENTIFIER_SPECIAL_MEMBERS before the first #include
    SubgraphIdentifier(const unsigned __int64 aulIdentifier);   // 0x1414a5bf0
#endif
    unsigned __int64 ulIdentifier;

    bool operator==(const SubgraphIdentifier& arOther) const { return ulIdentifier == arOther.ulIdentifier; }   // 0x1400352e0
};
