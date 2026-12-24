// Functions of Havok/common/base/container/string/hkString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141655020
namespace ns_hkString_strLwr {
uint8_t hkString_toLower(uint8_t character);

char* hkString_strLwr(char* text)
{
    char* original = text;
    if (*text != 0)
    {
        char* current = text;
        while (*current != 0)
        {
            *current++ = hkString_toLower((uint8_t)*current);
        }
    }
    return original;
}
}   // namespace ns_hkString_strLwr

// @f4 0x141655060
namespace ns_hkString_strUpr {
uint8_t hkString_toUpper(uint8_t character);

char* hkString_strUpr(char* text)
{
    char* original = text;
    if (*text != 0)
    {
        char* current = text;
        while (*current != 0)
        {
            *current++ = hkString_toUpper((uint8_t)*current);
        }
    }
    return original;
}
}   // namespace ns_hkString_strUpr

// @f4 0x1416550a0
namespace ns_hkString_memCpy {
void memcpy_2(void*, void*, uint64_t) throw();
void hkString_memCpy(void* apArg1, void* __restrict apArg2, uint32_t apArg3)
{
    memcpy_2(apArg1, apArg2, apArg3);
}
}   // namespace ns_hkString_memCpy

// @f4 0x1416550b0
namespace ns_hkString_memMove {
// src: PC_PDB_2019 0x1416550b0

namespace hkString
{
void memMove(void* dst, void const* src, int n)
{
    memmove(dst, src, (unsigned int)n);
}
}
}   // namespace ns_hkString_memMove

// @f4 0x1416550c0
namespace ns_hkString_memSet {
void memset_2(void*, void*, uint64_t) throw();
void hkString_memSet(void* apArg1, void* apArg2, uint32_t apArg3)
{
    memset_2(apArg1, apArg2, apArg3);
}
}   // namespace ns_hkString_memSet

// @f4 0x1416550d0
namespace ns_hkString_memClear128 {
extern __m128 g_vectorfConstants_2_m128_f32_0;

void hkString_memClear128(uint8_t* dest, int byteCount)
{
    __m128 value = g_vectorfConstants_2_m128_f32_0;
    int count = (byteCount >> 4) - 1;
    if (count >= 0)
    {
        do
        {
            uint8_t* p = dest;
            dest += 16;
            --count;
            _mm_store_ps((float*)p, value);
        } while (count >= 0);
    }
}
}   // namespace ns_hkString_memClear128

// @f4 0x141655100
namespace ns_hkString_memCmp {
// src: PC_PDB_2019 (hkString, Havok string helpers)
class hkString {
public:
    static int memCmp(const void* buf1, const void* buf2, int n);
};

// Compares the first n bytes of two buffers like memcmp.
// src: PC_PDB_2019 0x141655100
int hkString::memCmp(const void* buf1, const void* buf2, int n)
{
    return memcmp(buf1, buf2, (unsigned int)n);
}
}   // namespace ns_hkString_memCmp
