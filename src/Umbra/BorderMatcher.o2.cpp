// Functions of Umbra/BorderMatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428eeb10
namespace ns_Umbra_BorderMatcher_matchBorder {
static inline const float &lowerLimit(const float &v, const float &limit) {
  return limit >= v ? limit : v;
}
static inline const float &upperLimit(const float &v, const float &limit) {
  return v >= limit ? limit : v;
}
template <class T> static inline const T &lesser(const T &a, const T &b) {
  return a > b ? b : a;
}
template <class T> static inline const T &greater(const T &a, const T &b) {
  return a < b ? b : a;
}

struct Int2 {
  int coord[2];
  static Int2 minOf(const Int2 &a, const Int2 &b) {
    return Int2(lesser(a.coord[0], b.coord[0]), lesser(a.coord[1], b.coord[1]));
  }
  static Int2 maxOf(const Int2 &a, const Int2 &b) {
    return Int2(greater(a.coord[0], b.coord[0]),
                greater(a.coord[1], b.coord[1]));
  }
  Int2() {}
  Int2(const Int2 &other) {
    coord[0] = other.coord[0];
    coord[1] = other.coord[1];
  }
  Int2(int x, int y) {
    coord[0] = x;
    coord[1] = y;
  }
};
struct Rect {
  Int2 min, max;
  Rect &operator=(const Rect &other) {
    min = other.min;
    max = other.max;
    return *this;
  }
  void include(const Rect &other) {
    min = Int2::minOf(min, other.min);
    max = Int2::maxOf(max, other.max);
  }
};
struct Vec3 {
  float coord[3];
  Vec3 operator-(const Vec3 &other) const {
    Vec3 result = {{coord[0] - other.coord[0], coord[1] - other.coord[1],
                    coord[2] - other.coord[2]}};
    return result;
  }
};
struct Bounds {
  Vec3 min, max;
};
struct Portal {
  unsigned face, depth;
  Rect rect;
  int next;
};
template <class T> struct Buffer {
  void *allocator;
  T *entries;
  int capacity, size;
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  unsigned type(int index) const {
    return static_cast<unsigned>(
        (nodes[(static_cast<ptrdiff_t>(index * 2)) >> 5] >>
         ((index & 15) * 2)) &
        3);
  }
  float split(int index) const {
    return reinterpret_cast<const float *>(splitBase + splitOffset)[index];
  }
};
int Umbra_KDTree_rank(const SplitTree *, int);
bool Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack(Buffer<Portal> *, const Portal &);

struct PortalBuilder {
  Buffer<Portal> *portals;
  Buffer<int> *heads;
  int face;
  Bounds bounds;
  const SplitTree *tree;
  const unsigned *leafBits;
  int bitWidth, empty;
  int planeAxis;
  int projection[3];
  int leafIndex(int leaf) const {
    int offset = leaf * bitWidth;
    const unsigned *data = leafBits;
    unsigned word = static_cast<unsigned>(offset >> 5);
    int shift = offset & 31;
    // The variable shift uses the low five count bits on x64. At a word
    // boundary the field mask discards the entire high contribution.
    unsigned high = data[word + 1] << (32 - shift);
    high &= ~((1u << (31 - shift)) - 1);
    return ((data[word] >> shift) | high) & ((1u << bitWidth) - 1);
  }
};
void Umbra_BorderMatcher_matchBorder(PortalBuilder *builder, int index, const Rect &rect) {
  int type = builder->tree->type(index);

  Rect lower, upper;
  if (type == 3) {
    int leaf = builder->leafIndex(index - Umbra_KDTree_rank(builder->tree, index));
    if (leaf == builder->empty)
      return;
    Rect rectangle = rect;
    Vec3 extent = builder->bounds.max - builder->bounds.min;
    int axis = (builder->face >> 1) & 3;
    float value = (builder->face & 1)
                      ? builder->bounds.max.coord[builder->face >> 1]
                      : builder->bounds.min.coord[builder->face >> 1];
    float t = (value - builder->bounds.min.coord[axis]) / extent.coord[axis];
    unsigned depth =
        static_cast<int>(upperLimit(lowerLimit(t, 0.0f), 1.0f) * 65535.0f) |
        0xffff0000u;
    unsigned key = (static_cast<unsigned>(builder->face) << 29) | 0x13ffffffu;
    const int head = builder->heads->entries[leaf];
    int found = head;
    while (found) {
      Portal &p = builder->portals->entries[static_cast<ptrdiff_t>(found) - 1];
      if (p.depth == depth && p.face == key) {
        rectangle.include(builder->portals->entries[found - 1].rect);
        break;
      }
      found = p.next;
    }
    if (found) {
      builder->portals->entries[found - 1].rect = rectangle;
    } else {
      Portal proposal;
      proposal.face = key;
      proposal.depth = depth;
      proposal.rect = rectangle;
      proposal.next = head;
      Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack(builder->portals, proposal);
      builder->heads->entries[leaf] = builder->portals->size;
    }
  } else {
    const int right = 2 * Umbra_KDTree_rank(builder->tree, index);
    const int left = right - 1;
    int axis = builder->projection[type];
    int split;
    if (index < builder->tree->splitCount) {
      Vec3 extent = builder->bounds.max - builder->bounds.min;
      float fraction =
          (builder->tree->split(index) - builder->bounds.min.coord[type]) /
          extent.coord[type];
      split = static_cast<int>(fraction * 65535.0f);
    } else {
      split = (rect.min.coord[axis] + rect.max.coord[axis]) / 2;
    }
    lower = rect;
    lower.max.coord[axis] = split;
    upper = rect;
    upper.min.coord[axis] = split;
    Umbra_BorderMatcher_matchBorder(builder, left, lower);
    Umbra_BorderMatcher_matchBorder(builder, right, upper);
  }
}
}   // namespace ns_Umbra_BorderMatcher_matchBorder
