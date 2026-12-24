// Functions of bnet/StringUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <string.h>
#include <memory>
#include <stdarg.h>
#include <cstdarg>
#include <vector>
#include <stdexcept>
#include <utility>
#include <xutility>
#include <intrin.h>
#include <atomic>
#include <stdlib.h>
#include <stdio.h>
#include <type_traits>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmemory>

// @f4 0x142609350
namespace ns_bnet_impl_StringUtil_UTF16toUTF8 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142609350
struct FixedString_142609350 {
    char reserved[8];
    size_t length;
    char data[0x200];

    void append(const char* pSrc, size_t count)
    {
        size_t available = 0x1FF - length;
        const size_t n = std::min(available, count);
        memcpy(data + length, pSrc, n);
        length += n;
        data[length] = 0;
    }
};

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code
// src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);

// src: PDB 1.10.155 0x142609350
size_t bnet_impl_StringUtil_UTF16toUTF8(const char* const pSrc, size_t length, FixedString_142609350* out)
{
    const char* const pEnd = pSrc + length;
    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);
            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                out->append(buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                out->append(buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                out->append(buffer, 3);
            }
            p = pHex + 3;
        } else {
            out->append(p, 1);
        }
    }
    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8

// @f4 0x142625100
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_2 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_10(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_2(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_10(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_10(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_10(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSModsManager_10(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_2

// @f4 0x14262b9e0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_3 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x14262b9e0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_2(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_3(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_2(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_2(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_2(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSModsManager_2(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_3

// @f4 0x142631430
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_4 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142631430

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_4(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSBNetAccountManager_2(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_4

// @f4 0x142634f90
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_5 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_12(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_5(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_12(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_12(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_12(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSModsManager_12(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_5

// @f4 0x14264fda0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_6 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<1024,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedStringBig;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(FixedStringBig* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_6(const char* const pSrc, size_t length, FixedStringBig* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSBNetAccountManager_4(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_6

// @f4 0x14264ff20
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_7 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x14264ff20

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_46(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_7(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_46(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_46(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_46(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_46(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_7

// @f4 0x142663010
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_8 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142663010

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_3(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_8(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_3(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_3(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_3(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_3(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_8

// @f4 0x142663190
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_9 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142663190

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_48(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_9(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_48(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_48(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_48(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_48(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_9

// @f4 0x142667760
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_10 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142667760

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_15(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_10(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_15(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_15(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_15(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_15(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_10

// @f4 0x142683e60
namespace ns_bnet_impl_StringUtil_HexEncode {
extern char* bnet_impl_StringUtil_HEX_DIGITS;
void bnet_impl_detail_FixedString_Append_62(void* a, char* b, int c);

void bnet_impl_StringUtil_HexEncode(char a, void* p)
{
    bnet_impl_detail_FixedString_Append_62(p, bnet_impl_StringUtil_HEX_DIGITS + ((unsigned char)a >> 4), 1);
    bnet_impl_detail_FixedString_Append_62(p, bnet_impl_StringUtil_HEX_DIGITS + (a & 0x0f), 1);
}
}   // namespace ns_bnet_impl_StringUtil_HexEncode

// @f4 0x142683ec0
namespace ns_bnet_impl_StringUtil_PercentEncode {
struct DynFixedString
{
    void Append(const char* text, size_t length);
};

bool IsUrlUnreservedCharacter(char c);

extern const char string_17[];      // "%"
extern const char* bnet_impl_StringUtil_HEX_DIGITS;       // hex digit table

void bnet_impl_StringUtil_PercentEncode(const char* str, DynFixedString* out)
{
    if (!str)
        return;
    const char* p = str;
    if (*p == 0)
        return;
    do
    {
        if (IsUrlUnreservedCharacter(*p))
        {
            out->Append(p, 1);
        }
        else
        {
            out->Append(string_17, 1);
            char c = *p;
            out->Append(bnet_impl_StringUtil_HEX_DIGITS + ((unsigned char)c >> 4), 1);
            out->Append(bnet_impl_StringUtil_HEX_DIGITS + (c & 0xf), 1);
        }
        ++p;
    } while (*p);
}
}   // namespace ns_bnet_impl_StringUtil_PercentEncode

// @f4 0x142699bf0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_11 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142699bf0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_11(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSBNetAccountManager_6(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_11

// @f4 0x1426a1ef0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_12 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a1ef0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_4(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_12(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_4(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_4(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_4(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSModsManager_4(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_12

// @f4 0x1426a2070
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_13 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a2070

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_76(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_13(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_76(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_76(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_76(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_76(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_13

// @f4 0x1426a21f0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_14 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a21f0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_6(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_14(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_6(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_6(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_6(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSModsManager_6(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_14

// @f4 0x1426a2370
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_15 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a2370

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_39(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_15(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_39(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_39(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_39(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_39(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_15

// @f4 0x1426a24f0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_16 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a24f0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_BSModsManager_8(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_16(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_8(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_8(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_BSModsManager_8(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_BSModsManager_8(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_16

// @f4 0x1426a2670
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_17 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a2670

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_13(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_17(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_13(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_13(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_13(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_13(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_17

// @f4 0x1426a27f0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_18 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426a27f0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_78(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_18(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_78(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_78(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_78(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_78(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_18

// @f4 0x1426b5400
namespace ns_bnet_impl_StringUtil_HexEncode_2 {
extern const char* bnet_impl_StringUtil_HEX_DIGITS; // "0123456789ABCDEF"

void bnet_impl_detail_FixedString_Append_38(void* stream, const char* text, uint32_t length);

// Writes the byte as two hex digits.
void bnet_impl_StringUtil_HexEncode_2(char value, void* stream)
{
    bnet_impl_detail_FixedString_Append_38(stream, bnet_impl_StringUtil_HEX_DIGITS + ((uint8_t)value >> 4), 1);
    bnet_impl_detail_FixedString_Append_38(stream, bnet_impl_StringUtil_HEX_DIGITS + (value & 0xF), 1);
}
}   // namespace ns_bnet_impl_StringUtil_HexEncode_2

// @f4 0x1426b5460
namespace ns_bnet_impl_StringUtil_PercentEncode_2 {
// src: reasoned name
// Percent-encodes a zero terminated string into a string builder, leaving
// URL-unreserved characters intact and writing others as %HH.

bool IsUrlUnreservedCharacter(char c);
void bnet_impl_detail_FixedString_Append_38(void* dst, const char* src, uint32_t len);

extern const char* bnet_impl_StringUtil_HEX_DIGITS;

void bnet_impl_StringUtil_PercentEncode_2(const char* src, void* dst)
{
    if (!src)
        return;

    for (const char* p = src; *p; ++p)
    {
        if (IsUrlUnreservedCharacter((unsigned char)*p))
        {
            bnet_impl_detail_FixedString_Append_38(dst, p, 1);
        }
        else
        {
            bnet_impl_detail_FixedString_Append_38(dst, "%", 1);
            char c = *p;
            bnet_impl_detail_FixedString_Append_38(dst, bnet_impl_StringUtil_HEX_DIGITS + ((unsigned char)c >> 4), 1);
            bnet_impl_detail_FixedString_Append_38(dst, bnet_impl_StringUtil_HEX_DIGITS + (c & 0xF), 1);
        }
    }
}
}   // namespace ns_bnet_impl_StringUtil_PercentEncode_2

// @f4 0x1426ce670
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_23 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426ce670

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_91(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_23(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_91(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_91(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_91(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_91(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_23

// @f4 0x1426d10c0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_24 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d10c0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_67(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_24(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_67(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_67(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_67(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_67(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_24

// @f4 0x1426d3a60
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_25 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d3a60

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_38(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_25(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_38(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_38(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_38(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_38(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_25

// @f4 0x1426d7f00
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_26 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d7f00

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_28(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_26(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_28(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_28(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_28(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_28(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_26

// @f4 0x1426d8080
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_27 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d8080

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_68(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_27(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_68(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_68(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_68(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_68(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_27

// @f4 0x1426dad70
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_28 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426dad70

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_77(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_28(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_77(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_77(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_77(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_77(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_28

// @f4 0x1426dbfc0
namespace ns_bnet_impl_StringUtil_UTF16toUTF8_29 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426dbfc0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void bnet_impl_detail_FixedString_Append_85(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t bnet_impl_StringUtil_UTF16toUTF8_29(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                bnet_impl_detail_FixedString_Append_85(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                bnet_impl_detail_FixedString_Append_85(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                bnet_impl_detail_FixedString_Append_85(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            bnet_impl_detail_FixedString_Append_85(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace ns_bnet_impl_StringUtil_UTF16toUTF8_29
