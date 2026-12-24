// Functions of bnet/EventLogType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>

// @f4 0x142607960
namespace ns_bnet_EventLogType_EnvironmentEnumToString {
extern const char string_2[];
extern const char string_2807[];

const char* bnet_EventLogType_EnvironmentEnumToString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return string_2807;
    case 1:
        return "live";
    default:
        return string_2;
    }
}
}   // namespace ns_bnet_EventLogType_EnvironmentEnumToString
