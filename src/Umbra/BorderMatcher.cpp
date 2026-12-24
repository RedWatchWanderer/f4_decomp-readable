// Functions of Umbra/BorderMatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x1428e5280
namespace ns_Umbra_BorderMatcher_ctor {
struct Vec3 {
  float axis[3];
  Vec3 operator-(const Vec3 &p) const {
    Vec3 d = {{axis[0] - p.axis[0], axis[1] - p.axis[1], axis[2] - p.axis[2]}};
    return d;
  }
  Vec3 &operator=(const Vec3 &p) {
    axis[0] = p.axis[0];
    axis[1] = p.axis[1];
    axis[2] = p.axis[2];
    return *this;
  }
};
struct WorldRect {
  float xmin, ymin, xmax, ymax;
};
struct Bounds {
  Vec3 min, max;
  WorldRect project(int face) const {
    const int d = face >> 1;
    WorldRect result;
    result.xmin = min.axis[(d + 1) % 3];
    result.ymin = min.axis[(d + 2) % 3];
    result.xmax = max.axis[(d + 1) % 3];
    result.ymax = max.axis[(d + 2) % 3];
    return result;
  }
};
struct Int2 {
  int x, y;
  Int2(int x, int y) : x(x), y(y) {}
};
struct Rect {
  Int2 min, max;
  Rect(const Int2 &a, const Int2 &b) : min(a), max(b) {}
};

static inline float toRaster(float value, float origin, float extent) {
  return (value - origin) / extent * 65535.0f;
}
struct PortalBuffer;
struct HeadBuffer;
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  const char *leafBase;
  unsigned leafOffset;
  unsigned rankInfo[5];
  int bitWidth;
  Bounds bounds;
};
struct PortalBuilder {
  PortalBuffer *portals;
  HeadBuffer *heads;
  int face;
  Bounds bounds;
  const SplitTree *tree;
  const unsigned *leafBits;
  int bitWidth, empty, planeAxis, projection[3];
};
extern void Umbra_BorderMatcher_matchBorder(PortalBuilder *, int, const Rect &);
PortalBuilder *Umbra_BorderMatcher_ctor(PortalBuilder *builder, PortalBuffer *portals,
                             HeadBuffer *heads, const SplitTree *tree,
                             int face) {
  builder->portals = portals;
  builder->heads = heads;
  builder->face = face;
  builder->bounds.min.axis[0] = FLT_MAX;
  builder->bounds.min.axis[1] = FLT_MAX;
  builder->bounds.min.axis[2] = FLT_MAX;
  builder->bounds.max.axis[0] = -FLT_MAX;
  builder->bounds.max.axis[1] = -FLT_MAX;
  builder->bounds.max.axis[2] = -FLT_MAX;
  builder->tree = tree;
  if (tree->count) {
    builder->leafBits = !tree->leafOffset
                            ? 0
                            : reinterpret_cast<const unsigned *>(
                                  tree->leafBase + tree->leafOffset);
    builder->bitWidth = tree->bitWidth;
    builder->bounds = tree->bounds;
    builder->empty = (1 << builder->bitWidth) - 1;
    int normal = (builder->face >> 1) & 3;
    int u = (normal + 1) % 3, v = (normal + 2) % 3;
    builder->projection[normal] = -1;
    builder->projection[u] = 0;
    builder->projection[v] = 1;
    const WorldRect box = tree->bounds.project(builder->face);
    const Vec3 size = builder->bounds.max - builder->bounds.min;
    const int xmin = static_cast<int>(
        toRaster(box.xmin, builder->bounds.min.axis[u], size.axis[u]));
    const int ymin = static_cast<int>(
        toRaster(box.ymin, builder->bounds.min.axis[v], size.axis[v]));
    const int xmax = static_cast<int>(
        toRaster(box.xmax, builder->bounds.min.axis[u], size.axis[u]));
    const int ymax = static_cast<int>(
        toRaster(box.ymax, builder->bounds.min.axis[v], size.axis[v]));
    Rect rect(Int2(xmin, ymin), Int2(xmax, ymax));
    if (builder->bitWidth)
      Umbra_BorderMatcher_matchBorder(builder, 0, rect);
  }
  return builder;
}
}   // namespace ns_Umbra_BorderMatcher_ctor
