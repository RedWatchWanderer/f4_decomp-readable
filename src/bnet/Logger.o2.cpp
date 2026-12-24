// Functions of bnet/Logger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdarg.h>
#include <stdint.h>
#include <type_traits>
#include <cstdint>
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <vector>

// @f4 0x1425ee650
namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_char {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_BdkNetworkLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_BdkNetworkLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Network" channel when it is enabled.  src: STRING "BDK Network"
void bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_char(int32_t level, const char* format, ...)
{
    if (bnet_BdkNetworkLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(level, bnet_BdkNetworkLogT_s_channel, "BDK Network", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_char

// @f4 0x1426194a0
namespace ns_bnet_Logger_Log_bnet_BdkTestLogT {
extern bool bnet_BdkTestLogT_s_isEnabled;
extern uint32_t bnet_BdkTestLogT_s_channel;

void bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(void* context, uint32_t channel, const char* tag, const char* format, va_list args);

void bnet_Logger_Log_bnet_BdkTestLogT(void* context, const char* format, ...)
{
    if (bnet_BdkTestLogT_s_isEnabled)
    {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(context, bnet_BdkTestLogT_s_channel, "BDK Test", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkTestLogT

// @f4 0x14261f040
namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_wchar_t {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_BdkNetworkLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_BdkNetworkLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_wchar_t_char(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Network" channel when it is enabled.  src: STRING "BDK Network"
void bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_wchar_t(int32_t level, const char* format, ...)
{
    if (bnet_BdkNetworkLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_wchar_t_char(level, bnet_BdkNetworkLogT_s_channel, "BDK Network", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_BdkNetworkLogT_bnet_LoggerSeverity_wchar_t

// @f4 0x14262b780
namespace ns_bnet_Logger_Log_bnet_UgcLogT {
// Whether the channel's messages are written.  src: reasoned name
extern bool bnet_UgcLogT_s_isEnabled;
// The channel's id.  src: reasoned name
extern int32_t bnet_UgcLogT_s_channel;

// Writes one formatted message to a log channel.  src: reasoned name
void bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "UGC" channel when it is enabled.  src: STRING "UGC"
void bnet_Logger_Log_bnet_UgcLogT(int32_t level, const char* format, ...)
{
    if (bnet_UgcLogT_s_isEnabled) {
        va_list args;
        va_start(args, format);
        bnet_Logger_Log_bnet_LoggerSeverity_bnet_LoggerChannel_char_char_char(level, bnet_UgcLogT_s_channel, "UGC", format, args);
    }
}
}   // namespace ns_bnet_Logger_Log_bnet_UgcLogT
