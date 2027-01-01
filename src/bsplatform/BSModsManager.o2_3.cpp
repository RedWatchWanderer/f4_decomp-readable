// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include "enums/bnet_LoggerSeverity.h"

// @f4 0x1425947f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_dynamicBuffer__Myfirst;
    void* m_dynamicBuffer__Mylast;
    char* m_dynamicBuffer__Myend;
    size_t m_length;
    char m_buffer[0x200];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_dynamicBuffer__Myend - m_dynamicBuffer__Myfirst);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1ff);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* pSrc, size_t count) {
    if (pSrc) {
        if (count == 0) {
            return;
        }
        bool isAlreadyDynamicBuffer = (m_dynamicBuffer__Myend - m_dynamicBuffer__Myfirst) != 0;
        size_t newLength = m_length + count;
        if (isAlreadyDynamicBuffer || newLength > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLength + 1);
            if (!isAlreadyDynamicBuffer) {
                memcpy(m_dynamicBuffer__Myfirst, m_buffer, m_length + 1);
                m_buffer[0] = '\0';
            }
            memcpy(m_dynamicBuffer__Myfirst + m_length, pSrc, count);
            m_dynamicBuffer__Myfirst[newLength] = '\0';
            m_length = newLength;
        } else {
            size_t countToAppend = std::min(Capacity() - m_length, count);
            memcpy(m_buffer + m_length, pSrc, countToAppend);
            m_length += countToAppend;
            m_buffer[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(bnet::Warning, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
    }
}
