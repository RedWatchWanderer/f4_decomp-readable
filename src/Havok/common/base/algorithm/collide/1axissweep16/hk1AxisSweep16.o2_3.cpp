// Functions of Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16 in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419e59e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK
struct hkAabb16
{
    __declspec(align(16)) hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;

    hkUint32 getMinXSortKey() const { return m_min[0]; }
    hkUint32 getMaxXSortKey() const { return m_max[0]; }
    void getKey(hkUint16& key) const { key = m_key; }

    static hkUint32 yzDisjoint(const hkAabb16& a, const hkAabb16& b)
    {
        hkUint32 minA, maxA, minB, maxB;
        memcpy(&minA, &a.m_min[1], sizeof(minA));
        memcpy(&maxA, &a.m_max[1], sizeof(maxA));
        memcpy(&minB, &b.m_min[1], sizeof(minB));
        memcpy(&maxB, &b.m_max[1], sizeof(maxB));
        return ((maxA - minB) | (maxB - minA)) & 0x80008000u;
    }
};

// src: Havok 2014.1.0 SDK
template <typename T, typename AABB>
class hk1AxisSweepT
{
public:
    struct KeyPair
    {
        T m_keyA;
        T m_keyB;
    };
    template <int Flip>
    static KeyPair* appendPair(const AABB& query, const AABB& other,
        KeyPair* out, const KeyPair* end, hkPadSpu<int>& skipped)
    {
        if (out < end)
        {
            (Flip ? other : query).getKey(out->m_keyA);
            (Flip ? query : other).getKey(out->m_keyB);
            ++out;
        }
        else
            ++skipped;
        return out;
    }

    static int collidePadding2(const AABB*, int, KeyPair* __restrict, int, hkPadSpu<int>&);
};

// src: PC_PDB_2019 0x1419e3770
template <int Flip, typename T, typename AABB>
inline typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListPadding2(
    const AABB& query, const AABB* __restrict sxyz,
    typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    unsigned minX = sxyz->getMinXSortKey();
    const unsigned maxX = query.getMaxXSortKey();
    while (minX <= maxX)
    {
        const size_t first = AABB::yzDisjoint(query, sxyz[0]);
        const size_t second = AABB::yzDisjoint(query, sxyz[1]);
        if ((first & second) == 0)
        {
            if (!first)
            {
                pairsOut = hk1AxisSweepT<T, AABB>::template appendPair<Flip>(query,
                    sxyz[0], pairsOut, end, numPairsSkipped);
            }
            if (!second && sxyz[1].getMinXSortKey() <= maxX)
            {
                pairsOut = hk1AxisSweepT<T, AABB>::template appendPair<Flip>(query,
                    sxyz[1], pairsOut, end, numPairsSkipped);
            }
        }
        minX = sxyz[2].getMinXSortKey();
        sxyz += 2;
    }
    return pairsOut;
}

// src: PC_PDB_2019 0x1419e59e0
template <>
int hk1AxisSweepT<unsigned short, hkAabb16>::collidePadding2(
    const hkAabb16* pa, int numA, KeyPair* __restrict pairsOut,
    int maxNumPairs, hkPadSpu<int>& numPairsSkippedOut)
{
    KeyPair* const end = pairsOut + maxNumPairs;
    KeyPair* out = pairsOut;
    numPairsSkippedOut = 0;
    for (int remaining = numA - 1; remaining > 0; --remaining)
    {
        out = hk1AxisSweepT_scanListPadding2<0, unsigned short>(*pa, pa + 1, out, end, numPairsSkippedOut);
        ++pa;
    }
    return int(out - pairsOut);
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_collidePadding2_hk1AxisSweep16_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
