// BackgroundProcessThread: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSEventFlag.h"

namespace layout {
struct BackgroundProcessThread
{
    char pad00[0x40];
    unsigned int m_ThreadID;   // 0x40
    char pad44[0x133c];
    BSEventFlag PauseEvent;   // 0x1380
    char pad1388[0x78];
};   // 0x1400
}
