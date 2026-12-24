// Functions of Havok/common/base/algorithm/sort/hkRadixSort in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1419df3d0
namespace ns_hkRadixSort_sort16 {
// src: PC_PDB_2019 0x1419df3d0

extern "C" __m128 g_vectorfConstants_2_m128_f32_0;

class hkRadixSort {
public:
    struct SortData16 {
        union {
            unsigned short m_key;
            unsigned char m_keys[2];
        };
        unsigned short m_userData;
    };

    static void sort16(SortData16* data, int numObjects, SortData16* buffer);
};

void hkRadixSort::sort16(SortData16* data, int numObjects, SortData16* buffer)
{
    int countsB[256];
    int countsA[256];
    SortData16* ptrsA[256];
    SortData16* ptrsB[256];

    const __m128 zero = g_vectorfConstants_2_m128_f32_0;
    __m128* a = reinterpret_cast<__m128*>(countsA);
    for (int i = 63; i >= 0; --i)
        _mm_store_ps(reinterpret_cast<float*>(a++), zero);
    __m128* b = reinterpret_cast<__m128*>(countsB);
    for (int i = 63; i >= 0; --i)
        _mm_store_ps(reinterpret_cast<float*>(b++), zero);

    {
        SortData16* p = data;
        for (int i = 0; i < numObjects; i += 4, p += 4) {
            { unsigned int k0 = p[0].m_keys[0]; unsigned int k1 = p[0].m_keys[1]; countsA[k0]++; countsB[k1]++; }
            _mm_prefetch(reinterpret_cast<const char*>(p) + 0x400, _MM_HINT_NTA);
            { unsigned int k0 = p[1].m_keys[0]; unsigned int k1 = p[1].m_keys[1]; countsA[k0]++; countsB[k1]++; }
            _mm_prefetch(reinterpret_cast<const char*>(buffer) + (reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(data)) + 0x400, _MM_HINT_NTA);
            { unsigned int k0 = p[2].m_keys[0]; unsigned int k1 = p[2].m_keys[1]; countsA[k0]++; countsB[k1]++; }
            { unsigned int k0 = p[3].m_keys[0]; unsigned int k1 = p[3].m_keys[1]; countsA[k0]++; countsB[k1]++; }
        }
    }
    ptrsA[0] = buffer;
    ptrsB[0] = data;
    for (int j = 1; j < 256; ++j) {
        ptrsA[j] = ptrsA[j - 1] + countsA[j - 1];
        ptrsB[j] = ptrsB[j - 1] + countsB[j - 1];
    }

    __int64 n = numObjects;
    {
        SortData16* p = data;
        for (__int64 i = 0; i < n; i += 4, p += 4) {
            { SortData16** pp = &ptrsA[p[0].m_keys[0]]; SortData16* d = *pp; *d = p[0]; *pp = d + 1; }
            { SortData16** pp = &ptrsA[p[1].m_keys[0]]; SortData16* d = *pp; *d = p[1]; *pp = d + 1; }
            { SortData16** pp = &ptrsA[p[2].m_keys[0]]; SortData16* d = *pp; *d = p[2]; *pp = d + 1; }
            { SortData16** pp = &ptrsA[p[3].m_keys[0]]; SortData16* d = *pp; *d = p[3]; *pp = d + 1; }
        }
    }
    {
        SortData16* q = buffer;
        const unsigned char* kp = &buffer->m_keys[1];
        for (__int64 i = 0; i < n; i += 4, q += 4, kp += 16) {
            { SortData16** pp = &ptrsB[kp[0 * 4]]; SortData16* d = *pp; *d = q[0]; *pp = d + 1; }
            { SortData16** pp = &ptrsB[kp[1 * 4]]; SortData16* d = *pp; *d = q[1]; *pp = d + 1; }
            { SortData16** pp = &ptrsB[kp[2 * 4]]; SortData16* d = *pp; *d = q[2]; *pp = d + 1; }
            { SortData16** pp = &ptrsB[kp[3 * 4]]; SortData16* d = *pp; *d = q[3]; *pp = d + 1; }
        }
    }
}
}   // namespace ns_hkRadixSort_sort16

// @f4 0x1419df6b0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkRadixSort_sort32 {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

// src: PC_PDB_2019 hkRadixSort, hkRadixSort::SortData32
class hkRadixSort
{
  public:
    struct SortData32
    {
        union {
            unsigned int m_key;
            unsigned char m_keys[4];
        };
        unsigned int m_userData;
    };
    static void sort32(SortData32 *data, int numObjects, SortData32 *buffer);
};
static_assert(sizeof(hkRadixSort::SortData32) == 8, "sort record size");

// src: PC_PDB_2019 0x1419df6b0
void hkRadixSort::sort32(SortData32 *data, int numObjects, SortData32 *buffer)
{
    __declspec(align(16)) int c0[256];
    __declspec(align(16)) int c1[256];
    __declspec(align(16)) int c2[256];
    __declspec(align(16)) int c3[256];
    SortData32 *table0[256];
    SortData32 *table1[256];
    SortData32 *table2[256];
    SortData32 *table3[256];
    hkString::memClear16(c0, 64);
    hkString::memClear16(c1, 64);
    hkString::memClear16(c2, 64);
    hkString::memClear16(c3, 64);
    // The input and scratch arrays contain complete groups of four records.
    SortData32 *countingData = data;
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            const int key0 = countingData[0].m_keys[0];
            const int key1 = countingData[0].m_keys[1];
            const int key2 = countingData[0].m_keys[2];
            const int key3 = countingData[0].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        hkMath::prefetch128(countingData + 128);
        {
            const int key0 = countingData[1].m_keys[0];
            const int key1 = countingData[1].m_keys[1];
            const int key2 = countingData[1].m_keys[2];
            const int key3 = countingData[1].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        hkMath::prefetch128(hkAddByteOffset(countingData, hkGetByteOffset(data, buffer)) + 128);
        {
            const int key0 = countingData[2].m_keys[0];
            const int key1 = countingData[2].m_keys[1];
            const int key2 = countingData[2].m_keys[2];
            const int key3 = countingData[2].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        {
            const int key0 = countingData[3].m_keys[0];
            const int key1 = countingData[3].m_keys[1];
            const int key2 = countingData[3].m_keys[2];
            const int key3 = countingData[3].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        countingData += 4;
    }
    table0[0] = buffer;
    table1[0] = data;
    table2[0] = buffer;
    table3[0] = data;
    for (int i = 1; i < 256; ++i)
    {
        table0[i] = table0[i - 1] + c0[i - 1];
        table1[i] = table1[i - 1] + c1[i - 1];
        table2[i] = table2[i - 1] + c2[i - 1];
        table3[i] = table3[i - 1] + c3[i - 1];
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table0[data[i + 0].m_keys[0]];
            *bucket++ = data[i + 0];
        }
        {
            SortData32 *&bucket = table0[data[i + 1].m_keys[0]];
            *bucket++ = data[i + 1];
        }
        {
            SortData32 *&bucket = table0[data[i + 2].m_keys[0]];
            *bucket++ = data[i + 2];
        }
        {
            SortData32 *&bucket = table0[data[i + 3].m_keys[0]];
            *bucket++ = data[i + 3];
        }
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table1[buffer[i + 0].m_keys[1]];
            *bucket++ = buffer[i + 0];
        }
        {
            SortData32 *&bucket = table1[buffer[i + 1].m_keys[1]];
            *bucket++ = buffer[i + 1];
        }
        {
            SortData32 *&bucket = table1[buffer[i + 2].m_keys[1]];
            *bucket++ = buffer[i + 2];
        }
        {
            SortData32 *&bucket = table1[buffer[i + 3].m_keys[1]];
            *bucket++ = buffer[i + 3];
        }
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table2[data[i + 0].m_keys[2]];
            *bucket++ = data[i + 0];
        }
        {
            SortData32 *&bucket = table2[data[i + 1].m_keys[2]];
            *bucket++ = data[i + 1];
        }
        {
            SortData32 *&bucket = table2[data[i + 2].m_keys[2]];
            *bucket++ = data[i + 2];
        }
        {
            SortData32 *&bucket = table2[data[i + 3].m_keys[2]];
            *bucket++ = data[i + 3];
        }
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table3[buffer[i + 0].m_keys[3]];
            *bucket++ = buffer[i + 0];
        }
        {
            SortData32 *&bucket = table3[buffer[i + 1].m_keys[3]];
            *bucket++ = buffer[i + 1];
        }
        {
            SortData32 *&bucket = table3[buffer[i + 2].m_keys[3]];
            *bucket++ = buffer[i + 2];
        }
        {
            SortData32 *&bucket = table3[buffer[i + 3].m_keys[3]];
            *bucket++ = buffer[i + 3];
        }
    }
}
}   // namespace ns_hkRadixSort_sort32
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419dfc00
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkRadixSort_sort64 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS

class hkRadixSort {
  public:
    struct SortData64 {
        union {
            uint64_t m_key;
            uint8_t m_keys[8];
        };
        uint32_t m_userData;
    };
    static void sort64(SortData64 *, int32_t, SortData64 *);
};

// src: PC_PDB_2019 0x1419dfc00
void hkRadixSort::sort64(hkRadixSort::SortData64 *data, int32_t numObjects,
                         hkRadixSort::SortData64 *buffer) {
    int c0[256];
    hkString::memClear16(c0, 64);
    int c1[256];
    hkString::memClear16(c1, 64);
    int c2[256];
    hkString::memClear16(c2, 64);
    int c3[256];
    hkString::memClear16(c3, 64);
    int c4[256];
    hkString::memClear16(c4, 64);
    int c5[256];
    hkString::memClear16(c5, 64);
    int c6[256];
    hkString::memClear16(c6, 64);
    int c7[256];
    hkString::memClear16(c7, 64);

    const SortData64 *record = data;
    const SortData64 *bufferRecord = buffer;
    for (int32_t i = 0; i < numObjects; i += 4, record += 4, bufferRecord += 4) {
        {
            const int key0 = record[0].m_keys[0];
            const int key1 = record[0].m_keys[1];
            const int key2 = record[0].m_keys[2];
            const int key3 = record[0].m_keys[3];
            const int key4 = record[0].m_keys[4];
            const int key5 = record[0].m_keys[5];
            const int key6 = record[0].m_keys[6];
            const int key7 = record[0].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
        hkMath::prefetch128(record + 64);
        {
            const int key0 = record[1].m_keys[0];
            const int key1 = record[1].m_keys[1];
            const int key2 = record[1].m_keys[2];
            const int key3 = record[1].m_keys[3];
            const int key4 = record[1].m_keys[4];
            const int key5 = record[1].m_keys[5];
            const int key6 = record[1].m_keys[6];
            const int key7 = record[1].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
        hkMath::prefetch128(bufferRecord + 64);
        {
            const int key0 = record[2].m_keys[0];
            const int key1 = record[2].m_keys[1];
            const int key2 = record[2].m_keys[2];
            const int key3 = record[2].m_keys[3];
            const int key4 = record[2].m_keys[4];
            const int key5 = record[2].m_keys[5];
            const int key6 = record[2].m_keys[6];
            const int key7 = record[2].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
        {
            const int key0 = record[3].m_keys[0];
            const int key1 = record[3].m_keys[1];
            const int key2 = record[3].m_keys[2];
            const int key3 = record[3].m_keys[3];
            const int key4 = record[3].m_keys[4];
            const int key5 = record[3].m_keys[5];
            const int key6 = record[3].m_keys[6];
            const int key7 = record[3].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
    }

    hkRadixSort::SortData64 *table0[256];
    hkRadixSort::SortData64 *table1[256];
    hkRadixSort::SortData64 *table2[256];
    hkRadixSort::SortData64 *table3[256];
    hkRadixSort::SortData64 *table4[256];
    hkRadixSort::SortData64 *table5[256];
    hkRadixSort::SortData64 *table6[256];
    hkRadixSort::SortData64 *table7[256];

    table0[0] = buffer;
    table1[0] = data;
    table2[0] = buffer;
    table3[0] = data;
    table4[0] = buffer;
    table5[0] = data;
    table6[0] = buffer;
    table7[0] = data;

    for (int32_t i = 1; i < 256; ++i) {
        table0[i] = table0[i - 1] + c0[i - 1];
        table1[i] = table1[i - 1] + c1[i - 1];
        table2[i] = table2[i - 1] + c2[i - 1];
        table3[i] = table3[i - 1] + c3[i - 1];
        table4[i] = table4[i - 1] + c4[i - 1];
        table5[i] = table5[i - 1] + c5[i - 1];
        table6[i] = table6[i - 1] + c6[i - 1];
        table7[i] = table7[i - 1] + c7[i - 1];
    }

    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[0];
        hkRadixSort::SortData64 *slot0 = table0[bucket0];
        *slot0 = data[i + 0];
        table0[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[0];
        hkRadixSort::SortData64 *slot1 = table0[bucket1];
        *slot1 = data[i + 1];
        table0[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[0];
        hkRadixSort::SortData64 *slot2 = table0[bucket2];
        *slot2 = data[i + 2];
        table0[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[0];
        hkRadixSort::SortData64 *slot3 = table0[bucket3];
        *slot3 = data[i + 3];
        table0[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[1];
        hkRadixSort::SortData64 *slot0 = table1[bucket0];
        *slot0 = buffer[i + 0];
        table1[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[1];
        hkRadixSort::SortData64 *slot1 = table1[bucket1];
        *slot1 = buffer[i + 1];
        table1[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[1];
        hkRadixSort::SortData64 *slot2 = table1[bucket2];
        *slot2 = buffer[i + 2];
        table1[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[1];
        hkRadixSort::SortData64 *slot3 = table1[bucket3];
        *slot3 = buffer[i + 3];
        table1[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[2];
        hkRadixSort::SortData64 *slot0 = table2[bucket0];
        *slot0 = data[i + 0];
        table2[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[2];
        hkRadixSort::SortData64 *slot1 = table2[bucket1];
        *slot1 = data[i + 1];
        table2[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[2];
        hkRadixSort::SortData64 *slot2 = table2[bucket2];
        *slot2 = data[i + 2];
        table2[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[2];
        hkRadixSort::SortData64 *slot3 = table2[bucket3];
        *slot3 = data[i + 3];
        table2[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[3];
        hkRadixSort::SortData64 *slot0 = table3[bucket0];
        *slot0 = buffer[i + 0];
        table3[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[3];
        hkRadixSort::SortData64 *slot1 = table3[bucket1];
        *slot1 = buffer[i + 1];
        table3[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[3];
        hkRadixSort::SortData64 *slot2 = table3[bucket2];
        *slot2 = buffer[i + 2];
        table3[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[3];
        hkRadixSort::SortData64 *slot3 = table3[bucket3];
        *slot3 = buffer[i + 3];
        table3[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[4];
        hkRadixSort::SortData64 *slot0 = table4[bucket0];
        *slot0 = data[i + 0];
        table4[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[4];
        hkRadixSort::SortData64 *slot1 = table4[bucket1];
        *slot1 = data[i + 1];
        table4[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[4];
        hkRadixSort::SortData64 *slot2 = table4[bucket2];
        *slot2 = data[i + 2];
        table4[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[4];
        hkRadixSort::SortData64 *slot3 = table4[bucket3];
        *slot3 = data[i + 3];
        table4[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[5];
        hkRadixSort::SortData64 *slot0 = table5[bucket0];
        *slot0 = buffer[i + 0];
        table5[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[5];
        hkRadixSort::SortData64 *slot1 = table5[bucket1];
        *slot1 = buffer[i + 1];
        table5[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[5];
        hkRadixSort::SortData64 *slot2 = table5[bucket2];
        *slot2 = buffer[i + 2];
        table5[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[5];
        hkRadixSort::SortData64 *slot3 = table5[bucket3];
        *slot3 = buffer[i + 3];
        table5[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[6];
        hkRadixSort::SortData64 *slot0 = table6[bucket0];
        *slot0 = data[i + 0];
        table6[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[6];
        hkRadixSort::SortData64 *slot1 = table6[bucket1];
        *slot1 = data[i + 1];
        table6[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[6];
        hkRadixSort::SortData64 *slot2 = table6[bucket2];
        *slot2 = data[i + 2];
        table6[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[6];
        hkRadixSort::SortData64 *slot3 = table6[bucket3];
        *slot3 = data[i + 3];
        table6[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[7];
        hkRadixSort::SortData64 *slot0 = table7[bucket0];
        *slot0 = buffer[i + 0];
        table7[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[7];
        hkRadixSort::SortData64 *slot1 = table7[bucket1];
        *slot1 = buffer[i + 1];
        table7[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[7];
        hkRadixSort::SortData64 *slot2 = table7[bucket2];
        *slot2 = buffer[i + 2];
        table7[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[7];
        hkRadixSort::SortData64 *slot3 = table7[bucket3];
        *slot3 = buffer[i + 3];
        table7[bucket3] = slot3 + 1;
    }
}
}   // namespace ns_hkRadixSort_sort64
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
