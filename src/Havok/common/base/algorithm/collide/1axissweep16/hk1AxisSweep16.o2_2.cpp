// Functions of Havok/common/base/algorithm/collide/1axissweep16/hk1AxisSweep16 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419e7360
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_hk1AxisSweep16_2 {
struct __declspec(align(16)) hkAabb24_16_24 {
  union Coords {
    unsigned __int64 m_u64;
    unsigned m_words[2];
  };
  Coords m_min, m_max;
};
struct hkAabb24_16_24_WithKey : hkAabb24_16_24 {
  unsigned m_key;
};
extern const __m128i hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_maxU16;
extern const __m128i hk1AxisSweepT_andBitsCst;

template <typename T, typename AABB> class hk1AxisSweepT {
public:
  struct KeyPair {
    T m_keyA, m_keyB;
  };
  static int collideSIMD(const AABB *pa, int numA, void *buffer,
                         int bufferSizeInBytes, KeyPair *__restrict pairsOut,
                         int maxNumPairs, hkPadSpu<int> &numPairsSkippedOut);
};
template <class Pair>
static inline Pair *emit(const hkAabb24_16_24_WithKey &a,
                         const hkAabb24_16_24_WithKey &b, Pair *__restrict out,
                         const Pair *end, hkPadSpu<int> &skipped) {
  if (out < end) {
    out->m_keyA = a.m_key;
    out->m_keyB = b.m_key;
    ++out;
  } else {
    skipped = int(skipped) + 1;
  }
  return out;
}
template <class AABB, class KeyPair>
static __forceinline KeyPair *
scan(const AABB *pa, const AABB *__restrict boxes, const unsigned short *lo,
     const unsigned short *hi, KeyPair *__restrict out, const KeyPair *end,
     hkPadSpu<int> &numPairsSkippedOut) {
  unsigned maxX = pa->m_max.m_words[1];
  hkIntVector yz, minA, maxA;
  yz.load<4>(reinterpret_cast<const hkUint32 *>(pa));
  yz.setShiftLeft128<2>(yz);
  maxA.setBroadcast<2>(yz);
  minA.setBroadcast<0>(yz);
  hkIntVector signMask;
  signMask.m_quad = hk1AxisSweepT_andBitsCst;
  while (boxes[0].m_min.m_words[1] <= maxX) {
    hkIntVector minB, maxB, overlap, zero;
    minB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(lo));
    maxB.loadNotAligned<4>(reinterpret_cast<const hkUint32 *>(hi));
    minB.setSubU32(maxA, minB);
    maxB.setSubU32(maxB, minA);
    overlap.setOr(minB, maxB);
    overlap.setAnd(overlap, signMask);
    zero.setZero();
    int hit = overlap.compareEqualS32(zero).getMask();
    if (hit) {
      if (hit & 1)
        out = emit(*pa, boxes[0], out, end, numPairsSkippedOut);
      if ((hit & 2) && boxes[1].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[1], out, end, numPairsSkippedOut);
      if ((hit & 4) && boxes[2].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[2], out, end, numPairsSkippedOut);
      if ((hit & 8) && boxes[3].m_min.m_words[1] <= maxX)
        out = emit(*pa, boxes[3], out, end, numPairsSkippedOut);
    }
    boxes += 4;
    lo += 8;
    hi += 8;
  }
  return out;
}
// src: PC_PDB_2019 0x1419e7360
template <typename T, typename AABB>
int hk1AxisSweepT<T, AABB>::collideSIMD(const AABB *pa, int numA, void *buffer,
                                        int bufferSizeInBytes,
                                        KeyPair *__restrict pairsOut,
                                        int maxNumPairs,
                                        hkPadSpu<int> &numPairsSkippedOut) {
  unsigned short *minYZ = static_cast<unsigned short *>(buffer);
  unsigned short *maxYZ = minYZ + 2 * ((numA + 3) & ~3) + 16;
  int i = 0;
  for (; i < numA; i += 4) {
    hkIntVector a;
    a.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i]));
    hkIntVector b;
    b.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 1]));
    hkIntVector c;
    c.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 2]));
    hkIntVector d;
    d.load<4>(reinterpret_cast<const hkUint32 *>(&pa[i + 3]));
    a.setShiftLeft128<2>(a);
    b.setShiftLeft128<2>(b);
    c.setShiftLeft128<2>(c);
    d.setShiftLeft128<2>(d);
    a.setPermutation<hkVectorPermutation::XZYW>(a);
    b.setPermutation<hkVectorPermutation::XZYW>(b);
    c.setPermutation<hkVectorPermutation::XZYW>(c);
    d.setPermutation<hkVectorPermutation::XZYW>(d);
    hkIntVector ac, bd, min4, max4;
    ac.setMergeHead32(a, c);
    bd.setMergeHead32(b, d);
    min4.setMergeHead32(ac, bd);
    max4.setMergeTail32(ac, bd);
    min4.store<4>(reinterpret_cast<hkUint32 *>(minYZ + 2 * i));
    max4.store<4>(reinterpret_cast<hkUint32 *>(maxYZ + 2 * i));
  }
  const __m128i sentinel = hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_maxU16;
  _mm_store_si128(reinterpret_cast<__m128i *>(maxYZ + 2 * i),
                  _mm_setzero_si128());
  _mm_store_si128(reinterpret_cast<__m128i *>(minYZ + 2 * i), sentinel);
  KeyPair *end = pairsOut + maxNumPairs;
  KeyPair *out = pairsOut;
  numPairsSkippedOut = 0;
  for (--numA; numA > 0; --numA, ++pa) {
    minYZ += 2;
    maxYZ += 2;
    out = scan(pa, pa + 1, minYZ, maxYZ, out, end, numPairsSkippedOut);
  }
  return int(out - pairsOut);
}
template class hk1AxisSweepT<unsigned, hkAabb24_16_24_WithKey>;
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_collideSIMD_hk1AxisSweep16_2

// @f4 0x1419e7650
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkAabb16_int {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkAabb16_int(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkAabb16_int(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        sortData = (SortData16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 16;
        aabbData = (hkAabb16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        aabbCap = reqBytes / 16;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    tempAabbs.m_size = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 16);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hkAabb16_int

// @f4 0x1419e7790
namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16 {
__declspec(align(16)) struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hkString
{
    static void memCpy16(void* dst, const void* src, int numQuads)
    {
        const __m128* srcQuad = reinterpret_cast<const __m128*>(src);
        __m128* dstQuad = reinterpret_cast<__m128*>(dst);
        for (int i = numQuads; i != 0; i--)
            *(dstQuad++) = *(srcQuad++);
    }
};

class hkContainerHeapAllocator;

template <class T, class A>
struct hkArray
{
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkRadixSort
{
    struct SortData16
    {
        unsigned short m_key;
        unsigned short m_userData;
    };
    static void sort16(SortData16* data, int numPoints, SortData16* buffer);
};

template <class K, class A>
class hk1AxisSweepT
{
public:
    static void sortAabbs(A* aabbs, int size, hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>& sortBuffer,
                          hkArray<A, hkContainerHeapAllocator>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e7790
template <>
void hk1AxisSweepT<unsigned short, hkAabb16>::sortAabbs(hkAabb16* aabbs, int size,
    hkArray<hkRadixSort::SortData16, hkContainerHeapAllocator>& sortArray,
    hkArray<hkAabb16, hkContainerHeapAllocator>& sortedAabbs)
{
    hkRadixSort::SortData16* sortData = sortArray.begin();
    int size4 = (size + 3) & ~3;
    {
        for (int i = 0; i < size4; i++)
        {
            hkRadixSort::SortData16& sd = sortData[i];
            sd.m_key = aabbs[i].m_min[0];
            sd.m_userData = (unsigned short)(i);
        }
        for (int i = size; i < size4; i++)
        {
            sortData[i].m_key = 0xffff;
        }
    }
    hkRadixSort::sort16(sortData, size4, sortArray.begin() + size4);
    for (int i = 0; i < size; i++)
        sortedAabbs[i] = aabbs[sortData[i].m_userData];
    hkString::memCpy16(aabbs, sortedAabbs.begin(), size);
}
}   // namespace ns_hk1AxisSweepT_unsigned_short_hkAabb16_sortAabbs_hk1AxisSweep16

// @f4 0x1419e7890
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkAabb16_int {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkAabb16_int(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkAabb16_int(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        sortData = (SortData16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 16;
        aabbData = (hkAabb16*)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        aabbCap = reqBytes / 16;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    tempAabbs.m_size = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 16);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hkAabb16_int

// @f4 0x1419e79d0
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16 {
/// A 16 bit integer AABB.
struct hkAabb16
{
	public:

		__declspec(align(16)) hkUint16 m_min[3];
		hkUint16 m_key;
		hkUint16 m_max[3];
		hkUint16 m_key1;
};

class hkRadixSort
{
	public:

		__declspec(align(4)) struct SortData16
		{
			union
			{
				hkUint16 m_key;
				hkUint8 m_keys[2];
			};
			hkUint16 m_userData;
		};

			/// sort data according to m_key
		static void __cdecl sort16( SortData16* data, int numData, SortData16* buffer );
};

/// Fast 1-axis sweep implementation
template <typename T, typename AABB>
class hk1AxisSweepT
{
	public:

		static void __cdecl sortAabbs(AABB* aabbs, int size);

		static void __cdecl sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e79d0
template <typename T, typename AABB>
void __cdecl hk1AxisSweepT<T, AABB>::sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs)
{
	int numPadded = (size + 3) & ~3;
	hkRadixSort::SortData16* sortData = sortBuffer.begin();
	for (int i = 0; i < numPadded; i++)
	{
		hkRadixSort::SortData16& entry = sortData[i];
		entry.m_key = aabbs[i].m_min[0];
		entry.m_userData = hkUint16(i);
	}
	for (int i = size; i < numPadded; i++)
	{
		sortData[i].m_key = 0xffff;
	}

	hkRadixSort::sort16(sortData, numPadded, sortBuffer.begin() + numPadded);

	for (int i = 0; i < size; i++)
	{
		tempAabbs[i] = aabbs[sortData[i].m_userData];
	}
	hkString::memCpy16(aabbs, tempAabbs.begin(), size);
}

template void __cdecl hk1AxisSweepT<hkUint32, hkAabb16>::sortAabbs(hkAabb16* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<hkAabb16>& tempAabbs);
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb16_sortAabbs_hk1AxisSweep16

// @f4 0x1419e7ad0
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkAabb24_16_24_WithKey_int {
struct hkAabb16
{
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_pad;
    void hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkAabb24_16_24_WithKey_int(int size);
};

struct SortData16
{
    uint16_t m_key;
    uint16_t m_index;
};

struct ArraySortData16
{
    SortData16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayAabb16
{
    hkAabb16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16(hkAabb16* aabbs, int size, ArraySortData16& sortBuffer, ArrayAabb16& tempAabbs);

void hkAabb16::hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkAabb24_16_24_WithKey_int(int size)
{
    ArraySortData16 sortBuffer;
    ArrayAabb16 tempAabbs;

    hkAabb16* aabbData = 0;
    int reqBytes;
    unsigned int sortCap = (size * 2 + 6) & ~7;
    int sortSize = sortCap;
    SortData16* sortData;
    if (sortSize != 0)
    {
        reqBytes = sortCap * 4;
        (&sortBuffer.m_data)[0] = (SortData16*)((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        sortData = sortBuffer.m_data;
        sortCap = reqBytes / 4;
    }
    else
    {
        sortData = 0;
    }
    sortBuffer.m_size = sortSize;
    sortCap = sortCap != 0 ? sortCap : (int)0x80000000;
    sortBuffer.m_data = sortData;
    sortBuffer.m_capacityAndFlags = sortCap;

    int aabbCap = size;
    if (size != 0)
    {
        reqBytes = size * 32;
        (&tempAabbs.m_data)[0] = (hkAabb16*)((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
        aabbData = tempAabbs.m_data;
        aabbCap = reqBytes / 32;
    }
    aabbCap = aabbCap != 0 ? aabbCap : (int)0x80000000;
    tempAabbs.m_data = aabbData;
    (&tempAabbs.m_size)[0] = size;
    tempAabbs.m_capacityAndFlags = aabbCap;

    hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16(this, size, sortBuffer, tempAabbs);

    if (aabbCap >= 0)
    {
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufFree(aabbData, (aabbCap & 0x3fffffff) * 32);
    }
    if ((int)sortCap >= 0)
    {
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufFree(sortData, (sortCap & 0x3fffffff) * 4);
    }
}
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hkAabb24_16_24_WithKey_int

// @f4 0x1419e7c10
namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16 {
// hkAabb20.h
struct hkAabb24_16_24
{
	union Coords
	{
		hkUint64 m_u64;
		struct
		{
			hkUint32 m_lyzzz;
			hkUint32 m_xxxhy;
		} m_comp;
	};

	__declspec(align(16)) Coords m_min;
	Coords m_max;
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
	__forceinline hkUint32 getMinXSortKey() const { return m_min.m_comp.m_xxxhy; }

	hkUint32 m_key;
};

// hkRadixSort.h
class hkRadixSort
{
	public:

		__declspec(align(4)) struct SortData16
		{
			union
			{
				hkUint16 m_key;
				hkUint8 m_keys[2];
			};
			hkUint16 m_userData;
		};

		static void __cdecl sort16( SortData16* data, int numData, SortData16* buffer );
};

// hk1AxisSweep16.h
template <typename T, typename AABB>
class hk1AxisSweepT
{
	public:

		static void __cdecl sortAabbs(AABB* aabbs, int size);

		static void __cdecl sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs);
};

// src: PC_PDB_2019 0x1419e7c10
template <typename T, typename AABB>
void __cdecl hk1AxisSweepT<T, AABB>::sortAabbs(AABB* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<AABB>& tempAabbs)
{
	int numPadded = (size + 3) & ~3;
	hkRadixSort::SortData16* sortData = sortBuffer.begin();
	for (int i = 0; i < numPadded; i++)
	{
		hkRadixSort::SortData16& entry = sortData[i];
		entry.m_key = hkUint16(aabbs[i].getMinXSortKey());
		entry.m_userData = hkUint16(i);
	}
	for (int i = size; i < numPadded; i++)
	{
		sortData[i].m_key = 0xffff;
	}

	hkRadixSort::sort16(sortData, numPadded, sortBuffer.begin() + numPadded);

	for (int i = 0; i < size; i++)
	{
		tempAabbs[i] = aabbs[sortData[i].m_userData];
	}
	hkString::memCpy16(aabbs, tempAabbs.begin(), size * (sizeof(AABB) / 16));
}

template void __cdecl hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::sortAabbs(hkAabb24_16_24_WithKey* aabbs, int size, hkArray<hkRadixSort::SortData16>& sortBuffer, hkArray<hkAabb24_16_24_WithKey>& tempAabbs);
}   // namespace ns_hk1AxisSweepT_unsigned_int_hkAabb24_16_24_WithKey_sortAabbs_hk1AxisSweep16
