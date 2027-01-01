// bnet::UgcContent: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct bnet_UgcContent
{
    char pad00[0x2324];
    bool m_isPublished;   // 0x2324
    bool m_isSubscribed;   // 0x2325
    bool m_isPublic;   // 0x2326
    char pad2327[0x49];
    bool m_isWip;   // 0x2370
    char pad2371[0x63bf];
    bool m_cc_isCreationClubContent;   // 0x8730
    char pad8731[0x38af];
};   // 0xbfe0
}
