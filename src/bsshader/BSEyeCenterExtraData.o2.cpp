// Functions of bsshader/BSEyeCenterExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <immintrin.h>
#include <stdint.h>

// @f4 0x1428a6340
namespace ns_Umbra_Transformer_frustumTestBoundsFully_caller {
struct PlaneList
{
    int count;
    int indices[22];
    unsigned char active;
};

struct __declspec(align(16)) ClipPlanes
{
    __m128 unk000[30];
    __m128 normals[22];
    __m128 selectMasks[22];
    int unk4A0[3];
    int planeCount;
    int unk4B0[8];
    PlaneList allPlanes;
    __m128 lowerBound;
    __m128 upperBound;
    __m128 unk550[4];
};

struct ClipWorld
{
    char unk0000[0x86C0];
    int clipCount;
    ClipPlanes clips[1];
};

struct MaskArray
{
    unsigned int* data;
    int capacity;
    int size;
};

bool BoxIntersectsClipPlanes(const ClipPlanes& clip, const PlaneList* planes, const __m128& boxMax, const __m128& boxMin);

inline __m128 PlaneDistance(const ClipPlanes& clip, int plane, __m128 boxMin, __m128 boxMax)
{
    __m128 mask = clip.selectMasks[plane];
    __m128 corner = _mm_or_ps(_mm_and_ps(mask, boxMin), _mm_andnot_ps(mask, boxMax));
    __m128 product = _mm_mul_ps(corner, clip.normals[plane]);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0x00));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(product, product, 0xAA));
    return _mm_add_ps(sum, _mm_shuffle_ps(product, product, 0xFF));
}

// Q14: forced inline; the game has this test inside the loop.
__forceinline bool BoxOverlapsPlanes(const ClipPlanes& clip, const PlaneList* planes, __m128 boxMax, __m128 boxMin)
{
    int count = clip.planeCount;
    const int* index = clip.allPlanes.indices;
    if (planes) {
        count = planes->count;
        index = planes->indices;
    }

    if (count) {
        __m128 outside = _mm_or_ps(_mm_cmpgt_ps(boxMax, clip.upperBound), _mm_cmplt_ps(boxMin, clip.lowerBound));  // Q14: cmpgt and operand order fix register choice
        __m128 zero = _mm_setzero_ps();
        __m128 nearest = zero;

        if (count >= 4) {
            // Q14: 64-bit group counter
            unsigned __int64 groups = static_cast<unsigned int>(count) >> 2;
            count -= static_cast<int>(groups) * 4;
            do {
                int p0 = index[0];  // Q14: all four indices are read before any plane
                int p1 = index[1];
                int p2 = index[2];
                int p3 = index[3];
                index += 4;
                __m128 d0 = PlaneDistance(clip, p0, boxMin, boxMax);
                __m128 d1 = PlaneDistance(clip, p1, boxMin, boxMax);
                __m128 d2 = PlaneDistance(clip, p2, boxMin, boxMax);
                __m128 d3 = PlaneDistance(clip, p3, boxMin, boxMax);
                nearest = _mm_min_ps(nearest, _mm_min_ps(_mm_min_ps(d0, d1), _mm_min_ps(d2, d3)));
            } while (--groups);
        }

        switch (count) {
        case 3: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        case 2: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        case 1: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        }

        if (_mm_movemask_ps(_mm_or_ps(_mm_cmplt_ps(nearest, zero), outside)))
            return false;
    }
    return true;
}

// Q14: by-value forwarder; the game copies both corners to the stack at the call.
inline bool TestClip(const ClipPlanes& clip, const PlaneList* planes, __m128 boxMax, __m128 boxMin)
{
    return BoxIntersectsClipPlanes(clip, planes, boxMax, boxMin);
}

// Records which clip volumes the box passes; stops at the first one that BoxIntersectsClipPlanes accepts.
bool Umbra_Transformer_frustumTestBoundsFully_caller(const ClipWorld* world, const __m128& boxMax, const __m128& boxMin, const PlaneList* planeLists, void* resultStorage)
{
    unsigned int mask = 0;

    for (int i = 0; i < world->clipCount; ++i) {
        if (planeLists[i].active && BoxOverlapsPlanes(world->clips[i], &planeLists[i], boxMax, boxMin)) {
            mask |= 1 << i;
            if (TestClip(world->clips[i], &planeLists[i], boxMax, boxMin))
                break;
        }
    }

    if (!mask)
        return false;

    MaskArray* result = resultStorage ? reinterpret_cast<MaskArray*>((reinterpret_cast<unsigned __int64>(resultStorage) + 7) & ~7ui64) : 0;
    if (result->size < result->capacity)
        result->data[result->size] = mask;
    ++result->size;
    return true;
}
}   // namespace ns_Umbra_Transformer_frustumTestBoundsFully_caller

// @f4 0x1428a67b0
namespace ns_TestBoundsAgainstActivePlanes {
struct PlaneSelection {
  int count;
  int indices[22];
  bool enabled;
};

struct CullingVolume {
  float transforms[2][16];
  float planeCoefficients[22][4];
  __m128 equations[22];
  __m128 positiveCornerMasks[22];
  int planeData[3];
  int activeCount;
  int selectionData[9];
  int activePlanes[22];
  __m128 boundsMin, boundsMax;
  unsigned char volumeParameters[64];

  __m128 sampleProduct(int id, const __m128 &lo, const __m128 &hi) const {
    __m128 mask = positiveCornerMasks[id];
    __m128 corner = _mm_or_ps(_mm_andnot_ps(mask, lo), _mm_and_ps(mask, hi));
    return _mm_mul_ps(corner, equations[id]);
  }
  struct PlaneGroup {
    __m128 a, b, c, d;
  };
  static __m128 sum(__m128 product) {
    const __m128 x = _mm_shuffle_ps(product, product, 0);
    const __m128 y = _mm_shuffle_ps(product, product, 0x55);
    const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    const __m128 w = _mm_shuffle_ps(product, product, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
  }
};

struct ViewMaskList {
  unsigned *masks;
  int capacity, size;
  void append(unsigned mask) {
    if (size < capacity)
      masks[size] = mask;
    ++size;
  }
};
struct Views {
  unsigned char occlusionState[0x86c0];
  int count;
  CullingVolume volumes[1];
};

bool TestBoundsAgainstActivePlanes(const Views *views, const __m128 &lowArg,
                   const __m128 &highArg, const PlaneSelection *active,
                   void *listStorage) {
  unsigned mask = 0, bit = 1;
  const int n = views->count;
  if (n <= 0)
    return false;
  for (unsigned i = 0; i < static_cast<unsigned>(n);
       ++i, bit = (bit << 1) | (bit >> 31)) {
    const PlaneSelection *selection = active + i;
    if (active[i].enabled) {
      const CullingVolume &volume = views->volumes[i];
      __m128 low = _mm_setzero_ps();
      const __m128 high = highArg;
      low = lowArg;
      int count;
      const int *indices;
      count = volume.activeCount;
      indices = volume.activePlanes;
      if (selection) {
        count = selection->count;
        indices = selection->indices;
      }
      if (count) {

        const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
        const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
        const __m128 outside = _mm_or_ps(hi, lo);
        __m128 minimum = _mm_setzero_ps();
        while (count >= 4) {
          const int aIndex = indices[0];
          const int bIndex = indices[1];
          const int cIndex = indices[2];
          const int dIndex = indices[3];
          indices += 4;
          CullingVolume::PlaneGroup group;
          group.a = volume.sampleProduct(aIndex, low, high);
          group.b = volume.sampleProduct(bIndex, low, high);
          group.c = volume.sampleProduct(cIndex, low, high);
          group.d = volume.sampleProduct(dIndex, low, high);
          const __m128 a = volume.sum(group.a);
          const __m128 b = volume.sum(group.b);
          const __m128 c = volume.sum(group.c);
          const __m128 d = volume.sum(group.d);
          minimum = _mm_min_ps(minimum,
                               _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
          count -= 4;
        }
        switch (count) {
        case 3: {
          const int index = *indices;
          ++indices;
          const __m128 sign = volume.positiveCornerMasks[index];
          const __m128 corner =
              _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
          const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
          minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        case 2: {
          const int index = *indices;
          ++indices;
          const __m128 sign = volume.positiveCornerMasks[index];
          const __m128 corner =
              _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
          const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
          minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        case 1: {
          const int index = *indices;
          const __m128 sign = volume.positiveCornerMasks[index];
          const __m128 corner =
              _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
          const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
          minimum = _mm_min_ps(minimum, volume.sum(product));
        }
        }
        if (_mm_movemask_ps(
                _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)))
          continue;
      }
      mask |= bit;
    }
  }
  if (!mask)
    return false;
  ViewMaskList *output =
      listStorage
          ? reinterpret_cast<ViewMaskList *>(
                (reinterpret_cast<uintptr_t>(listStorage) + 7) & ~uintptr_t(7))
          : 0;
  output->append(mask);
  return true;
}
}   // namespace ns_TestBoundsAgainstActivePlanes

// @f4 0x1428ac030
namespace ns_MaxLanesOfTwo {
// The maximum of the x and y components of two vectors, in the low lane.
__m128 MaxLanesOfTwo(const __m128* a, const __m128* b)
{
    __m128 v = _mm_max_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_max_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace ns_MaxLanesOfTwo

// @f4 0x1428ac050
namespace ns_MinLanesOfTwo {
// The minimum of the x and y components of two vectors, in the low lane.
__m128 MinLanesOfTwo(const __m128* a, const __m128* b)
{
    __m128 v = _mm_min_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_min_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace ns_MinLanesOfTwo

// @f4 0x1428ac070
namespace f4m_1428ac070 {
__m128 CalcFourVectorPairExtrema(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_1428ac070
