// Functions of bsplatform/BSBethesdaPlatform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <intrin.h>
#include <new>
#include "enums/bnet_LoggerSeverity.h"

// @f4 0x14257a230  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_char_256_0_1_uint64 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* category, const char* message);

__forceinline void LogWarning(const char* message) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", message);
    }
}

struct bnet__impl__detail_FixedString {
    void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(const char* pSrc, size_t count);

    uint64_t unk00;
    size_t m_length;
    char m_buffer[0x100];
};

// Appends up to length characters of source.
void bnet__impl__detail_FixedString::bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(const char* pSrc, size_t count) {
    if (pSrc) {
        if (count) {
            if (m_length + count > 0xff) {
                LogWarning("Source is bigger than available space on buffer");
            }
            size_t available = 0xff - m_length;
            size_t countToAppend = std::min(available, count);
            memcpy(m_buffer + m_length, pSrc, countToAppend);
            m_length += countToAppend;
            m_buffer[m_length] = 0;
        }
    } else if (count) {
        LogWarning("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_256_0_1_uint64

// @f4 0x14257a450  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_33_0_uint64 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct bnet__impl__detail_FixedString {
    uint64_t m_header;
    size_t m_length;
    char m_buffer[0x21];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void bnet__impl__detail_FixedString::Append(const char* pSrc, size_t count) {
    if (pSrc) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x20)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Source is bigger than available space on buffer");
            }
        }
        size_t countToAppend = std::min(static_cast<size_t>(0x20) - m_length, count);
        memcpy(m_buffer + m_length, pSrc, countToAppend);
        m_length += countToAppend;
        m_buffer[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_33_0_uint64

// @f4 0x14257a5d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_129_0_uint64 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const void* category, const char* message);

// A string in a fixed 128-byte buffer.
struct bnet__impl__detail_FixedString {
    void bnet_impl_detail_FixedString_Append_129_0_uint64(const char* source, size_t length);

    uint64_t unk00;
    size_t m_length;
    char m_buffer[0x81];
};

// Appends length characters of source, truncating at the buffer size.
void bnet__impl__detail_FixedString::bnet_impl_detail_FixedString_Append_129_0_uint64(const char* pSrc, size_t count) {
    if (pSrc) {
        if (count) {
            if (m_length + count > 0x80 && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Source is bigger than available space on buffer");
            }
            size_t available = 0x80 - m_length;
            size_t countToAppend = std::min(available, count);
            memcpy(m_buffer + m_length, pSrc, countToAppend);
            m_length += countToAppend;
            m_buffer[m_length] = 0;
        }
    } else if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_129_0_uint64
