// Functions of Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1419e28e0
namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData16 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkRadixSort_SortData16(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData16

// @f4 0x1419e2920
namespace ns_hkMemoryAllocator_bufAlloc_hkAabb16 {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

struct hkAabb16 {
    char d[16];   // src: reasoned
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkAabb16* hkMemoryAllocator::_bufAlloc<hkAabb16>(int&);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkAabb16

// @f4 0x1419e2960
namespace ns_hkMemoryAllocator_bufAlloc_hkAabb24_16_24_WithKey {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkAabb24_16_24_WithKey(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkAabb24_16_24_WithKey

// @f4 0x1419e2b20
namespace ns_hk1AxisSweepT_scanList_1_unsigned_short_hkAabb16 {
// src: PC_PDB_2019 for the type and field names. Sixteen-bit bounds: the sweep axis is element 0, and the other
// two axes of min and max are read as one packed dword each.
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    // src: reasoned name; the packed y/z pair of the min or max corner
    unsigned int GetMinYz() const { return *reinterpret_cast<const unsigned int*>(&m_min[1]); }
    unsigned int GetMaxYz() const { return *reinterpret_cast<const unsigned int*>(&m_max[1]); }

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb16& other) const
    {
        return (uint64_t(GetMaxYz() - other.GetMinYz()) | uint64_t(other.GetMaxYz() - GetMinYz())) & 0x80008000u;
    }
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair; Order 1 puts the candidate's key first, Order 0 the query's.
    template <int Order>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (Order)
            {
                pairsOut->m_keyA = candidate.m_key;
                pairsOut->m_keyB = query.m_key;
            }
            else
            {
                pairsOut->m_keyA = query.m_key;
                pairsOut->m_keyB = candidate.m_key;
            }
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2b20 (the Order 1 instance for 16-bit bounds)
template <>
hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanList<1, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const unsigned int queryMaxSweep = query.m_max[0];
    while (sxyz[0].m_min[0] <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_1_unsigned_short_hkAabb16

// @f4 0x1419e2ca0
namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb16 {
struct hkAabb16_1419e2ca0 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

struct KeyPair {
    uint32_t m_keyA;
    uint32_t m_keyB;
};

static __forceinline uint32_t getKey(const hkAabb16_1419e2ca0& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint(const hkAabb16_1419e2ca0& a, const hkAabb16_1419e2ca0& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 4-way unrolled 1-axis sweep scan against hkAabb16 list emitting swapped 32-bit key pairs.
// src: PC_PDB_2019 0x1419e2ca0
KeyPair* hk1AxisSweepT_scanList(
    const hkAabb16_1419e2ca0& pa,
    const hkAabb16_1419e2ca0* __restrict pb,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint(pa, pb[0]);
        uint64_t t1 = yzDisjoint(pa, pb[1]);
        uint64_t t2 = yzDisjoint(pa, pb[2]);
        uint64_t t3 = yzDisjoint(pa, pb[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey(pb[0]);
                    pairsOut->m_keyB = getKey(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey(pb[1]);
                    pairsOut->m_keyB = getKey(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && pb[2].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey(pb[2]);
                    pairsOut->m_keyB = getKey(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && pb[3].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey(pb[3]);
                    pairsOut->m_keyB = getKey(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb16

// @f4 0x1419e2e70
namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb24_16_24_WithKey {
// src: PC_PDB_2019 for the bounds and key layout. Packed field names describe their contents.
struct hkAabb24_16_24
{
    union
    {
        uint64_t m_min;
        struct
        {
            uint32_t m_minLow;
            uint32_t m_minSweep;
        };
    };

    union
    {
        uint64_t m_max;
        struct
        {
            uint32_t m_maxLow;
            uint32_t m_maxSweep;
        };
    };

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb24_16_24& other) const
    {
        const uint64_t separationMask = (uint64_t(1) << 39) | (uint64_t(1) << 23);
        return ((m_max - other.m_min) | (other.m_max - m_min)) & separationMask;
    }
};

struct __declspec(align(16)) hkAabb24_16_24_WithKey : hkAabb24_16_24
{
    unsigned int m_key;
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair.
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            pairsOut->m_keyA = candidate.m_key;
            pairsOut->m_keyB = query.m_key;
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2e70
template <>
hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanList<1, unsigned int, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& query, const hkAabb24_16_24_WithKey* __restrict sxyz,
    hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const uint32_t queryMaxSweep = query.m_maxSweep;
    while (sxyz[0].m_minSweep <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_1_unsigned_int_hkAabb24_16_24_WithKey

// @f4 0x1419e2fe0
namespace ns_hk1AxisSweepT_scanList_0_unsigned_short_hkAabb16 {
// src: PC_PDB_2019 for the type and field names. Sixteen-bit bounds: the sweep axis is element 0, and the other
// two axes of min and max are read as one packed dword each.
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    // src: reasoned name; the packed y/z pair of the min or max corner
    unsigned int GetMinYz() const { return *reinterpret_cast<const unsigned int*>(&m_min[1]); }
    unsigned int GetMaxYz() const { return *reinterpret_cast<const unsigned int*>(&m_max[1]); }

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb16& other) const
    {
        return (uint64_t(GetMaxYz() - other.GetMinYz()) | uint64_t(other.GetMaxYz() - GetMinYz())) & 0x80008000u;
    }
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair; Order 1 puts the candidate's key first, Order 0 the query's.
    template <int Order>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (Order)
            {
                pairsOut->m_keyA = candidate.m_key;
                pairsOut->m_keyB = query.m_key;
            }
            else
            {
                pairsOut->m_keyA = query.m_key;
                pairsOut->m_keyB = candidate.m_key;
            }
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2fe0 (the Order 0 instance for 16-bit bounds)
template <>
hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanList<0, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const unsigned int queryMaxSweep = query.m_max[0];
    while (sxyz[0].m_min[0] <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace ns_hk1AxisSweepT_scanList_0_unsigned_short_hkAabb16

// @f4 0x1419e50d0
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collide_hk1AxisSweep16_2 {
struct hkAabb16 {
  unsigned short m_min[3];
  unsigned short m_key;
  unsigned short m_max[3];
  unsigned short m_key1;
};

template <typename T, typename AABB> class hk1AxisSweepT {
public:
  struct KeyPair {
    T m_keyA;
    T m_keyB;
  };
  static int collide(const AABB *pa, int numA, KeyPair *__restrict pairsOut,
                     int maxNumPairs, hkPadSpu<int> &numPairsSkippedOut);
};

static __forceinline unsigned long long yzDisjoint(const hkAabb16 &a,
                                                   const hkAabb16 &b) {
  unsigned minA = *reinterpret_cast<const unsigned *>(&a.m_min[1]);
  unsigned maxA = *reinterpret_cast<const unsigned *>(&a.m_max[1]);
  unsigned minB = *reinterpret_cast<const unsigned *>(&b.m_min[1]);
  unsigned maxB = *reinterpret_cast<const unsigned *>(&b.m_max[1]);
  unsigned long long x = maxA - minB;
  unsigned long long y = maxB - minA;
  return (x | y) & 0x80008000;
}

static __forceinline unsigned getKey(const hkAabb16 &a) {
  return (unsigned(a.m_key1) << 16) | a.m_key;
}

template <class Pair>
static __forceinline Pair *
emit(const hkAabb16 &a, const hkAabb16 &b, Pair *__restrict out,
     const Pair *__restrict end, hkPadSpu<int> &skipped) {
  if (out < end) {
    out->m_keyA = getKey(a);
    out->m_keyB = getKey(b);
    ++out;
  } else {
    skipped = int(skipped) + 1;
  }
  return out;
}

template <class AABB, class Pair>
static __forceinline Pair *
scan(const AABB &cur, const AABB *__restrict boxes, Pair *__restrict out,
     const Pair *__restrict end, hkPadSpu<int> &numPairsSkippedOut) {
  unsigned maxX = cur.m_max[0];
  while (boxes->m_min[0] <= maxX) {
    unsigned long long d0 = yzDisjoint(cur, boxes[0]);
    unsigned long long d1 = yzDisjoint(cur, boxes[1]);
    unsigned long long d2 = yzDisjoint(cur, boxes[2]);
    unsigned long long d3 = yzDisjoint(cur, boxes[3]);
    if (!(d0 & d1 & d2 & d3)) {
      if (!d0)
        out = emit(cur, boxes[0], out, end, numPairsSkippedOut);
      if (!d1 && boxes[1].m_min[0] <= maxX)
        out = emit(cur, boxes[1], out, end, numPairsSkippedOut);
      if (!d2 && boxes[2].m_min[0] <= maxX)
        out = emit(cur, boxes[2], out, end, numPairsSkippedOut);
      if (!d3 && boxes[3].m_min[0] <= maxX)
        out = emit(cur, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e50d0
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collide(const AABB *pa, int numA,
                                    KeyPair *__restrict pairsOut,
                                    int maxNumPairs,
                                    hkPadSpu<int> &numPairsSkippedOut) {
  KeyPair *end = pairsOut + maxNumPairs;
  KeyPair *out = pairsOut;
  numPairsSkippedOut = 0;
  for (int remaining = numA - 1; remaining > 0; --remaining, ++pa) {
    out = scan(*pa, pa + 1, out, end, numPairsSkippedOut);
  }
  return int(out - pairsOut);
}
template class hk1AxisSweepT<unsigned, hkAabb16>;
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collide_hk1AxisSweep16_2

// @f4 0x1419e5300
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16 {
// src: PC_PDB_2019 (24-bit sweep, 16-bit and 24-bit cross axes packed in each 64-bit bound)
__declspec(align(16)) struct hkAabb24_16_24
{
    union
    {
        hkUint64 m_min;
        struct
        {
            hkUint32 m_minLow;
            hkUint32 m_minSweep;
        };
    };
    union
    {
        hkUint64 m_max;
        struct
        {
            hkUint32 m_maxLow;
            hkUint32 m_maxSweep;
        };
    };

    // src: reasoned, Havok hkAabb24_16_24 API (inline yzDisjoint); a set top bit in a cross-axis lane means the two boxes are apart on that axis
    hkUint64 yzDisjoint(const hkAabb24_16_24& other) const
    {
        return ((m_max - other.m_min) | (other.m_max - m_min)) & 0x8000800000ULL;
    }
};

// src: PC_PDB_2019
struct hkAabb24_16_24_WithKey : hkAabb24_16_24
{
    unsigned int m_key;
};

// src: PC_PDB_2019
template <typename KEY, typename AABB>
class hk1AxisSweepT
{
public:
    struct KeyPair
    {
        KEY m_keyA;
        KEY m_keyB;
    };

    static int collide(const AABB* pa, int numA, const AABB* pb, int numB,
                       KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

// src: PC_PDB_2019 0x1419e2e70 (flipKeys = true), 0x1419e3330 (flipKeys = false)
// @f4-second-body 0x1419e2e70
// Tests the query against the sorted list four boxes at a time, until the list starts past the query's max.
template <bool flipKeys, typename KEY, typename AABB>
__forceinline typename hk1AxisSweepT<KEY, AABB>::KeyPair* hk1AxisSweepT_scanList(const AABB& query,
    const AABB* __restrict sxyz, typename hk1AxisSweepT<KEY, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<KEY, AABB>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    const hkUint32 maxSweep = query.m_maxSweep;
    while (sxyz[0].m_minSweep <= maxSweep)
    {
        hkUint64 m0 = query.yzDisjoint(sxyz[0]);
        hkUint64 m1 = query.yzDisjoint(sxyz[1]);
        hkUint64 m2 = query.yzDisjoint(sxyz[2]);
        hkUint64 m3 = query.yzDisjoint(sxyz[3]);
        if (!(m0 & m1 & m2 & m3))
        {
            if (!m0)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[0].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[0].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!m1 && sxyz[1].m_minSweep <= maxSweep)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[1].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[1].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!m2 && sxyz[2].m_minSweep <= maxSweep)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[2].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[2].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!m3 && sxyz[3].m_minSweep <= maxSweep)
            {
                if (pairsOut < end)
                {
                    pairsOut->m_keyA = flipKeys ? sxyz[3].m_key : query.m_key;
                    pairsOut->m_keyB = flipKeys ? query.m_key : sxyz[3].m_key;
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}

// src: PC_PDB_2019 0x1419e5300
// Both lists are sorted along the sweep axis; the lower box is tested against the other list each step.
template <>
int hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::collide(const hkAabb24_16_24_WithKey* pa, int numA,
    const hkAabb24_16_24_WithKey* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs,
    hkPadSpu<int>& numPairsSkipped)
{
    const KeyPair* end = pairsOut + maxNumPairs;
    numPairsSkipped = 0;
    KeyPair* pairs = pairsOut;
    while (true)
    {
        if (pb < pa)
        {
            pairs = hk1AxisSweepT_scanList<true, unsigned int, hkAabb24_16_24_WithKey>(*pb, pa, pairs, end, numPairsSkipped);
            pb++;
            if (--numB <= 0)
            {
                break;
            }
        }
        else
        {
            pairs = hk1AxisSweepT_scanList<false, unsigned int, hkAabb24_16_24_WithKey>(*pa, pb, pairs, end, numPairsSkipped);
            pa++;
            if (--numA <= 0)
            {
                break;
            }
        }
    }
    return int(pairs - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16

// @f4 0x1419e5610
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16_2 {
struct hkAabb24_16_24_WithKey_1419e5610 {
    uint32_t m_min[2];
    uint32_t m_max[2];
    uint32_t m_key;
    uint32_t m_pad[3];
};

struct KeyPair {
    uint32_t m_keyA;
    uint32_t m_keyB;
};

static __forceinline uint64_t yzDisjoint(const hkAabb24_16_24_WithKey_1419e5610& a, const hkAabb24_16_24_WithKey_1419e5610& b) {
    uint64_t amin = *reinterpret_cast<const uint64_t*>(&a.m_min[0]);
    uint64_t amax = *reinterpret_cast<const uint64_t*>(&a.m_max[0]);
    uint64_t bmin = *reinterpret_cast<const uint64_t*>(&b.m_min[0]);
    uint64_t bmax = *reinterpret_cast<const uint64_t*>(&b.m_max[0]);
    return ((amax - bmin) | (bmax - amin)) & 0x0000008000800000ULL;
}

static __forceinline KeyPair* scanList(
    const hkAabb24_16_24_WithKey_1419e5610& pa,
    const hkAabb24_16_24_WithKey_1419e5610* __restrict pb,
    KeyPair* __restrict pairsOut,
    const KeyPair* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[1];
    while (pb[0].m_min[1] <= maxX) {
        uint64_t t0 = yzDisjoint(pa, pb[0]);
        uint64_t t1 = yzDisjoint(pa, pb[1]);
        uint64_t t2 = yzDisjoint(pa, pb[2]);
        uint64_t t3 = yzDisjoint(pa, pb[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[1] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && pb[2].m_min[1] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[2].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && pb[3].m_min[1] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[3].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 4;
    }
    return pairsOut;
}

// Single-list 1-axis sweep-and-prune collision test over sorted hkAabb24_16_24_WithKey entries with 32-bit keys.
// src: PC_PDB_2019 0x1419e5610
int collide(
    const hkAabb24_16_24_WithKey_1419e5610* pa,
    int numA,
    KeyPair* __restrict pairsOut,
    int maxNumPairs,
    int& numPairsSkipped)
{
    const KeyPair* pairsEnd = pairsOut + maxNumPairs;
    numPairsSkipped = 0;
    KeyPair* cur = pairsOut;
    for (int i = numA - 1; i > 0; --i, ++pa) {
        cur = scanList(*pa, pa + 1, cur, pairsEnd, numPairsSkipped);
    }
    return static_cast<int>(cur - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collide_hk1AxisSweep16_2

// @f4 0x1419e57d0
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16 {
struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};


struct KeyPair16 {
    unsigned short m_keyA;
    unsigned short m_keyB;
};

static __forceinline unsigned long long yzDisjoint(const hkAabb16& a, const hkAabb16& b)
{
    unsigned minA = *reinterpret_cast<const unsigned*>(&a.m_min[1]);
    unsigned maxA = *reinterpret_cast<const unsigned*>(&a.m_max[1]);
    unsigned minB = *reinterpret_cast<const unsigned*>(&b.m_min[1]);
    unsigned maxB = *reinterpret_cast<const unsigned*>(&b.m_max[1]);
    unsigned long long x = maxA - minB;
    unsigned long long y = maxB - minA;
    return (x | y) & 0x80008000;
}

template <bool FIRST>
static __forceinline KeyPair16* emit(const hkAabb16& cur, const hkAabb16& q, KeyPair16* __restrict out, const KeyPair16* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    if (out < end) {
        out->m_keyA = FIRST ? q.m_key : cur.m_key;
        auto t1 = cur.m_key;
        out->m_keyB = FIRST ? t1 : q.m_key;
        out++;
    } else numPairsSkipped++;
    return out;
}

template <bool FIRST>
static __forceinline KeyPair16* scanListPadding2(const hkAabb16& cur, const hkAabb16* __restrict p, KeyPair16* __restrict out, const KeyPair16* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned maxX = cur.m_max[0];
    if (p->m_min[0] <= maxX) {
        do {
            unsigned long long d0 = yzDisjoint(cur, p[0]);
            unsigned long long d1 = yzDisjoint(cur, p[1]);
            if ((d0 & d1) == 0) {
                if (d0 == 0)
                    out = emit<FIRST>(cur, p[0], out, end, numPairsSkipped);
                if (d1 == 0 && p[1].m_min[0] <= maxX)
                    out = emit<FIRST>(cur, p[1], out, end, numPairsSkipped);
            }
            p += 2;
        } while (p->m_min[0] <= maxX);
    }
    return out;
}

static __forceinline void Help_1(int& numA, const hkAabb16*& pa)
{
    numA--;
    pa++;
}

int hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB, KeyPair16* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    KeyPair16* end = pairsOut + maxNumPairs;

    numPairsSkipped = 0;

    KeyPair16* out = pairsOut;
    for (;;) {
        if (pb->m_min[0] < pa->m_min[0]) {
            out = scanListPadding2<true>(*pb, pa, out, end, numPairsSkipped);
            numB--;
            pb++;
            if (numB <= 0) break;
        } else {
            out = scanListPadding2<false>(*pa, pb, out, end, numPairsSkipped);
            Help_1(numA, pa);
            if (numA <= 0) break;
        }
    }
    return int(out - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16

// @f4 0x1419e5b00
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16 {
struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

template <typename TYPE>
class hkPadSpu {
public:
    hkPadSpu& operator=(TYPE e) { m_storage = e; return *this; }
    hkPadSpu& operator++(int) { m_storage++; return *this; }
    TYPE m_storage;
};

template <typename T, typename AABB>
class hk1AxisSweepT {
public:
    struct KeyPair {
        T m_keyA;
        T m_keyB;
    };
    static int collidePadding2(const AABB* pa, int numA, const AABB* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

static __forceinline unsigned long long yzDisjoint(const hkAabb16& a, const hkAabb16& b)
{
    unsigned minA = *reinterpret_cast<const unsigned*>(&a.m_min[1]);
    unsigned maxA = *reinterpret_cast<const unsigned*>(&a.m_max[1]);
    unsigned minB = *reinterpret_cast<const unsigned*>(&b.m_min[1]);
    unsigned maxB = *reinterpret_cast<const unsigned*>(&b.m_max[1]);
    unsigned long long x = maxA - minB;
    unsigned long long y = maxB - minA;
    return (x | y) & 0x80008000;
}

static __forceinline unsigned getKey(const hkAabb16& a)
{
    return (a.m_key1 << 16) | a.m_key;
}

template <bool FIRST, typename KP>
static __forceinline KP* emit(const hkAabb16& cur, const hkAabb16& q, KP* __restrict out, const KP* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    if (out < end) {
        out->m_keyA = FIRST ? getKey(q) : getKey(cur);
        out->m_keyB = FIRST ? getKey(cur) : getKey(q);
        out++;
    } else numPairsSkipped++;
    return out;
}

template <bool FIRST, typename KP>
static __forceinline KP* scanListPadding2(const hkAabb16& cur, const hkAabb16* __restrict p, KP* __restrict out, const KP* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned maxX = cur.m_max[0];
    if (p->m_min[0] <= maxX) {
        do {
            unsigned long long d0 = yzDisjoint(cur, p[0]);
            unsigned long long d1 = yzDisjoint(cur, p[1]);
            if ((d0 & d1) == 0) {
                if (d0 == 0)
                    out = emit<FIRST>(cur, p[0], out, end, numPairsSkipped);
                if (d1 == 0 && p[1].m_min[0] <= maxX)
                    out = emit<FIRST>(cur, p[1], out, end, numPairsSkipped);
            }
            p += 2;
        } while (p->m_min[0] <= maxX);
    }
    return out;
}

// src: reasoned name from the 16-bit box layout and the unrolled two-list pair loop
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collidePadding2(const AABB* pa, int numA, const AABB* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    KeyPair* end = pairsOut + maxNumPairs;
    KeyPair* out = pairsOut;
    numPairsSkipped = 0;

    for (;;) {
        if (pb->m_min[0] < pa->m_min[0]) {
            out = scanListPadding2<true>(*pb, pa, out, end, numPairsSkipped);
            numB--;
            pb++;
            if (numB <= 0) break;
        } else {
            out = scanListPadding2<false>(*pa, pb, out, end, numPairsSkipped);
            numA--;
            pa++;
            if (numA <= 0) break;
        }
    }
    return int(out - pairsOut);
}

template class hk1AxisSweepT<unsigned, hkAabb16>;
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16

// @f4 0x1419e5d50
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16_2 {
struct hkAabb {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key2;

    __forceinline uint16_t getMinX() const { return m_min[0]; }
    __forceinline uint16_t getMaxX() const { return m_max[0]; }
    __forceinline uint32_t getMinYZ() const { return *(const uint32_t*)&m_min[1]; }
    __forceinline uint32_t getMaxYZ() const { return *(const uint32_t*)&m_max[1]; }
    __forceinline uint32_t getKey() const { return ((uint32_t)m_key2 << 16) | (uint32_t)m_key; }
    __forceinline uintptr_t yzDisjoint(const hkAabb& other) const {
        uint32_t d0 = other.getMaxYZ() - getMinYZ();
        uint32_t d1 = getMaxYZ() - other.getMinYZ();
        return ((uintptr_t)d0 | (uintptr_t)d1) & 0x80008000u;
    }
};

struct KeyPair { uint32_t m_keyA; uint32_t m_keyB; };
struct hkPadSpu { int32_t m_storage; };

static __forceinline KeyPair* scanList(
    const hkAabb& a,
    const hkAabb* __restrict pb,
    KeyPair* __restrict currentPair,
    const KeyPair* __restrict endPair,
    hkPadSpu& numPairsSkipped)
{
    uint32_t maxX = a.getMaxX();
    if (pb->getMinX() <= maxX) {
        do {
            uintptr_t yz0 = a.yzDisjoint(pb[0]);
            uintptr_t yz1 = a.yzDisjoint(pb[1]);
            if ((yz0 & yz1) == 0) {
                if (yz0 == 0) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[0].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
                if (yz1 == 0 && pb[1].getMinX() <= maxX) {
                    if (currentPair < endPair) {
                        currentPair->m_keyA = a.getKey();
                        currentPair->m_keyB = pb[1].getKey();
                        ++currentPair;
                    } else {
                        ++numPairsSkipped.m_storage;
                    }
                }
            }
            pb += 2;
        } while (pb->getMinX() <= maxX);
    }
    return currentPair;
}

struct hk1AxisSweepT {
    static int32_t collide(const hkAabb* pa, int32_t numA, KeyPair* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu& numPairsSkipped);
};

// src: PC_PDB_2019 0x1419e5d50
int32_t hk1AxisSweepT::collide(const hkAabb* pa, int32_t numA, KeyPair* __restrict pairsOut, int32_t maxNumPairs, hkPadSpu& numPairsSkipped) {
    KeyPair* endPair = pairsOut + maxNumPairs;
    numPairsSkipped.m_storage = 0;
    KeyPair* currentPair = pairsOut;

    for (int32_t i = numA - 1; i > 0; --i, ++pa) {
        currentPair = scanList(*pa, pa + 1, currentPair, endPair, numPairsSkipped);
    }
    return (int32_t)(currentPair - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_collidePadding2_hk1AxisSweep16_2

// @f4 0x1419e5eb0
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collidePadding2_hk1AxisSweep16 {
// hk1AxisSweepT<unsigned int,hkAabb24_16_24_WithKey>::collidePadding2 (0x1419e5eb0)
// src: SDK headers Common/Base/Algorithm/Collide/1AxisSweep16/hk1AxisSweep16.h:21-45 (declaration), Common/Base/Types/Geometry/Aabb20/hkAabb20.h:20-110 and hkAabb20.inl:110-122 (hkAabb24_16_24::yzDisjoint, HK_FORCE_INLINE); PDB layouts

struct hkAabb24_16_24
{
    union Coords
    {
        unsigned __int64 m_u64;
        struct
        {
            unsigned int m_lyzzz;
            unsigned int m_xxxhy;
        } m_comp;
        unsigned char m_u8[8];
    };
    Coords m_min;
    Coords m_max;

    static __forceinline unsigned __int64 yzDisjoint(const hkAabb24_16_24& a, const hkAabb24_16_24& b)
    {
        unsigned __int64 m0 = a.m_max.m_u64 - b.m_min.m_u64;
        unsigned __int64 m1 = b.m_max.m_u64 - a.m_min.m_u64;
        m0 |= m1;
        m0 &= 0x0000008000800000LL;
        return m0;
    }
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
    unsigned int m_key;
    char m_pad[12];
};

template <typename T, typename AABB>
class hk1AxisSweepT
{
public:
    struct KeyPair
    {
        T m_keyA;
        T m_keyB;
    };
    static int collidePadding2(const AABB* pa, int numA, const AABB* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped);
};

template <int flipKeys, typename T, typename AABB>
static __forceinline typename hk1AxisSweepT<T, AABB>::KeyPair* appendPair(const AABB& query, const AABB& s, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut, const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end)
    {
        if (flipKeys)
        {
            pairsOut->m_keyA = s.m_key;
            pairsOut->m_keyB = query.m_key;
        }
        else
        {
            pairsOut->m_keyA = query.m_key;
            pairsOut->m_keyB = s.m_key;
        }
        pairsOut++;
    }
    else
    {
        numPairsSkipped = numPairsSkipped + 1;
    }
    return pairsOut;
}

template <int flipKeys, typename T, typename AABB>
static __forceinline typename hk1AxisSweepT<T, AABB>::KeyPair* scanListPadding2(const AABB& query, const AABB* __restrict sxyz, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut, const typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned int maxX = query.m_max.m_comp.m_xxxhy;
    while (sxyz->m_min.m_comp.m_xxxhy <= maxX)
    {
        unsigned __int64 ov0 = AABB::yzDisjoint(query, sxyz[0]);
        unsigned __int64 ov1 = AABB::yzDisjoint(query, sxyz[1]);
        if (!(ov0 & ov1))
        {
            if (!ov0)
            {
                pairsOut = appendPair<flipKeys, T, AABB>(query, sxyz[0], pairsOut, end, numPairsSkipped);
            }
            if (!ov1)
            {
                if (sxyz[1].m_min.m_comp.m_xxxhy <= maxX)
                {
                    pairsOut = appendPair<flipKeys, T, AABB>(query, sxyz[1], pairsOut, end, numPairsSkipped);
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}

template <>
int hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::collidePadding2(const hkAabb24_16_24_WithKey* pa, int numA, const hkAabb24_16_24_WithKey* pb, int numB, KeyPair* __restrict pairsOut, int maxNumPairs, hkPadSpu<int>& numPairsSkipped)
{
    typedef unsigned int T;
    typedef hkAabb24_16_24_WithKey AABB;
    KeyPair* end = pairsOut + maxNumPairs;
    KeyPair* __restrict pairs = pairsOut;
    numPairsSkipped = 0;
    while (true)
    {
        if (pb->m_min.m_comp.m_xxxhy < pa->m_min.m_comp.m_xxxhy)
        {
            pairs = scanListPadding2<1, T, AABB>(*pb, pa, pairs, end, numPairsSkipped);
            pb++;
            if (--numB <= 0) { break; }
        }
        else
        {
            pairs = scanListPadding2<0, T, AABB>(*pa, pb, pairs, end, numPairsSkipped);
            pa++;
            if (--numA <= 0) { break; }
        }
    }
    return int(pairs - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collidePadding2_hk1AxisSweep16
