// Functions of Scaleform/kernel/SF_UTF8Util in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <stdint.h>
#include <Windows.h>

// @f4 0x14211e010
namespace ns_Scaleform_UTF8Util_GetEncodeStringSize {
// src: PC_PDB_2019 0x14211e010

static inline int GetEncodeCharSize(uint32_t c) {
    if (c <= 0x7Fu) return 1;
    if (c <= 0x7FFu) return 2;
    if (c <= 0xFFFFu) return 3;
    if (c <= 0x1FFFFFu) return 4;
    if (c <= 0x3FFFFFFu) return 5;
    if (c <= 0x7FFFFFFFu) return 6;
    return 0;
}

int64_t target(const uint16_t* pchar, int64_t length) {
    int64_t size = 0;
    if (length != -1) {
        for (int32_t i = 0; i < length; ++i) {
            size += GetEncodeCharSize(pchar[i]);
        }
        return size;
    }
    for (int64_t i = 0; pchar[i] != 0; ++i) {
        size += GetEncodeCharSize(pchar[i]);
    }
    return size;
}
}   // namespace ns_Scaleform_UTF8Util_GetEncodeStringSize

// @f4 0x14211e120
namespace ns_Scaleform_UTF8Util_GetLength {
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef __int64 SPInt;

    namespace UTF8Util
    {
        // Decodes one character and advances past it, also past a terminating zero (returns 0 there). Malformed
        // sequences give 0xFFFD.
        inline UInt32 DecodeNextChar_Advance0(const char** putf8Buffer)
        {
            UInt32 uc;
            char c;

            c = **putf8Buffer;
            (*putf8Buffer)++;
            if (c == 0)
                return 0;

            if ((c & 0x80) == 0)
                return (UInt32)c;

            if ((c & 0xE0) == 0xC0)
            {
                uc = (c & 0x1F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x80)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF0) == 0xE0)
            {
                uc = (c & 0x0F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x800)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF8) == 0xF0)
            {
                uc = (c & 0x07) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x010000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFC) == 0xF8)
            {
                uc = (c & 0x03) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x0200000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFE) == 0xFC)
            {
                uc = (c & 0x01) << 30;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x04000000)
                    return 0x0FFFD;
                return uc;
            }
            else
            {
                return 0x0FFFD;
            }
        }

        SPInt GetLength(const char* buf, SPInt buflen);
    }
}

// Number of characters in buflen bytes (zeros included), or up to the terminating zero when buflen is -1.
// src: PC_PDB_2019 0x14211e120
Scaleform::SPInt Scaleform::UTF8Util::GetLength(const char* buf, SPInt buflen)
{
    const char* p = buf;
    SPInt length = 0;

    if (buflen != -1)
    {
        while (p - buf < buflen)
        {
            DecodeNextChar_Advance0(&p);
            length++;
        }
    }
    else
    {
        while (DecodeNextChar_Advance0(&p))
            length++;
    }

    return length;
}
}   // namespace ns_Scaleform_UTF8Util_GetLength
