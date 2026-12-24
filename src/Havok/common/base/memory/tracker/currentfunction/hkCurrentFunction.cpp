// Functions of Havok/common/base/memory/tracker/currentfunction/hkCurrentFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac78b0
namespace ns_hkCurrentFunctionUtil_getClassName {
void hkGetMsvcClassName();

void hkCurrentFunctionUtil_getClassName(void)
{
    hkGetMsvcClassName();
    return;
}
}   // namespace ns_hkCurrentFunctionUtil_getClassName

// @f4 0x141ac78c0
namespace ns_hkGetMsvcClassName {
// src: reasoned name — copies the part of a string before its last ':' into a buffer.
// hkString_strLen is a strlen-style helper; hkString_strNcpy is a strncpy-style helper.
extern "C" {
int hkString_strLen(const char* str, const char* ignored);
void hkString_strNcpy(char* dst, const char* src, unsigned int count);
}

void hkGetMsvcClassName(const char* src, char* dst)
{
    char* p = (char*)src + hkString_strLen(src, dst) - 1;
    while (p >= src && *p != ':')
        --p;
    --p;
    hkString_strNcpy(dst, src, (unsigned int)(p - src));
    dst[p - src] = 0;
}
}   // namespace ns_hkGetMsvcClassName
