// CombatCoverSearch: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class CombatCoverSearchResult;
class CombatPathingRequest;

namespace layout {
struct CombatCoverSearch
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x124];
    ::CombatCoverSearchResult* pCoverSearchResult;   // 0x130
    const ::CombatPathingRequest* pRequest;   // 0x138
    char pad140[0x38];
};   // 0x178
}
