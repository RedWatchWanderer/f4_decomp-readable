// Functions of bnet/EventLogType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>

// @f4 0x142607960

const char* bnet_EventLogType_EnvironmentEnumToString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "dev";
    case 1:
        return "live";
    default:
        return "";
    }
}
