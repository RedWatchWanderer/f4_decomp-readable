// Functions of bnet/JsonSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>

// @f4 0x142608120
namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char {
struct StringRef
{
    const char* data;
    size_t length;
};

struct FixedString
{
    uint64_t unk00;
    size_t length;
    char buffer[0x200];

    void Append(char c)
    {
        size_t available = 0x1ff - length;
        size_t copied = std::min(available, static_cast<size_t>(1));
        memcpy(buffer + length, &c, copied);
        length += copied;
        buffer[length] = 0;
    }
};

size_t bnet_impl_StringUtil_UTF16toUTF8(const char* text, size_t length, FixedString& out);
char bnet_JsonSubString_GetSpecialChar(char c);

void bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char(const StringRef& text, FixedString& out)
{
    const char* end = text.data + text.length;
    bool escaped = false;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                const char* start = p - 1;
                size_t consumed = bnet_impl_StringUtil_UTF16toUTF8(start, 6, out);
                // continue after the decoded escape sequence
                p += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = bnet_JsonSubString_GetSpecialChar(*p);
        }
        else
        {
            if (*p == '\\')
            {
                escaped = true;
                continue;
            }
            c = *p;
        }
        out.Append(c);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char
