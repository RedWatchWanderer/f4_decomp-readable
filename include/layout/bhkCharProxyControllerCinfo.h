// bhkCharProxyControllerCinfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpCharacterProxyCinfo.h"

namespace layout {
struct bhkCharProxyControllerCinfo
{
    char pad00[0xa0];
    hknpCharacterProxyCinfo ProxyInfo;   // 0xa0
};   // 0x150
}
