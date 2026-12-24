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
#include <memory>
#include <type_traits>
#include <cstdint>
#include <cstdarg>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <atomic>

// @f4 0x14259b4e0
namespace ns_bnet_Logger_Log_bnet_BdkAssertLogT {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_BdkAssertLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_BdkAssertLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Assert" channel when it is enabled.  src: STRING "BDK Assert"
void bnet_Logger_Log_bnet_BdkAssertLogT(int32_t level, const char* format, ...)
{
    if (bnet_BdkAssertLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(level, bnet_BdkAssertLogT_s_channel, "BDK Assert", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkAssertLogT

// @f4 0x1425ee650
namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_char {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_BdkNetworkLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_BdkNetworkLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Network" channel when it is enabled.  src: STRING "BDK Network"
void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int32_t level, const char* format, ...)
{
    if (bnet_BdkNetworkLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(level, bnet_BdkNetworkLogT_s_channel, "BDK Network", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_char

// @f4 0x1426087a0
namespace ns_bnet_Logger_Log_bnet_EventLoggingLogT {
extern unsigned char bnet_EventLoggingLogT_s_isEnabled;
extern int bnet_EventLoggingLogT_s_channel;

void bnet_Logger_Log(int, int, const char*, const char*, void*);

void bnet_Logger_Log_bnet_EventLoggingLogT(int severity, const char* fmt, ...)
{
    if (bnet_EventLoggingLogT_s_isEnabled != 0)
    {
        va_list ap;
        va_start(ap, fmt);
        bnet_Logger_Log(severity, bnet_EventLoggingLogT_s_channel, "EventLogging", fmt, ap);
        va_end(ap);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_EventLoggingLogT

// @f4 0x1426194a0
namespace ns_bnet_Logger_Log_bnet_BdkTestLogT {
extern bool bnet_BdkTestLogT_s_isEnabled;
extern uint32_t bnet_BdkTestLogT_s_channel;

void bnet_Logger_Log(void* context, uint32_t channel, const char* tag, const char* format, va_list args);

void bnet_Logger_Log_bnet_BdkTestLogT(void* context, const char* format, ...)
{
    if (bnet_BdkTestLogT_s_isEnabled)
    {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(context, bnet_BdkTestLogT_s_channel, "BDK Test", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkTestLogT

// @f4 0x14261f040
namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_BdkNetworkLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_BdkNetworkLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log_wchar_t(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Network" channel when it is enabled.  src: STRING "BDK Network"
void bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t(int32_t level, const char* format, ...)
{
    if (bnet_BdkNetworkLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log_wchar_t(level, bnet_BdkNetworkLogT_s_channel, "BDK Network", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t

// @f4 0x14262b780
namespace ns_bnet_Logger_Log_bnet_UgcLogT {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_UgcLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_UgcLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "UGC" channel when it is enabled.  src: STRING "UGC"
void bnet_Logger_Log_bnet_UgcLogT(int32_t level, const char* format, ...)
{
    if (bnet_UgcLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log(level, bnet_UgcLogT_s_channel, "UGC", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_UgcLogT
