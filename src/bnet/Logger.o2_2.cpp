// Functions of bnet/Logger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259b4e0
namespace ns_bnet_Logger_Log_bnet_BdkAssertLogT {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_BdkAssertLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_BdkAssertLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Assert" channel when it is enabled.  src: STRING "BDK Assert"
void bnet_Logger_Log_bnet_BdkAssertLogT(int32_t level, const char* format, ...)
{
    if (bnet_BdkAssertLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(level, bnet_BdkAssertLogT_s_channel, "BDK Assert", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkAssertLogT
