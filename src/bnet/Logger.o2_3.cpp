// Functions of bnet/Logger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>

// @f4 0x1426087a0
namespace ns_bnet_Logger_Log_bnet_EventLoggingLogT {
extern unsigned char bnet_EventLoggingLogT_s_isEnabled;
extern int bnet_EventLoggingLogT_s_channel;

void bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(int, int, const char*, const char*, void*);

void bnet_Logger_Log_bnet_EventLoggingLogT(int severity, const char* fmt, ...)
{
    if (bnet_EventLoggingLogT_s_isEnabled != 0)
    {
        va_list ap;
        va_start(ap, fmt);
        bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(severity, bnet_EventLoggingLogT_s_channel, "EventLogging", fmt, ap);
        va_end(ap);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_EventLoggingLogT
