// Functions of Umbra/PortalRayTracer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <float.h>

// @f4 0x142906250
namespace ns_Umbra_PortalRayTracer_ctor {
namespace Umbra {
class Vector3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float elements[3];
  };
  float &operator[](int i) { return elements[i]; }
  Vector3() : x(0), y(0), z(0) {}
  Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector3(const Vector3 &p) : x(p.x), y(p.y), z(p.z) {}
  Vector3 operator-(const Vector3 &p) const {
    return Vector3(x - p.x, y - p.y, z - p.z);
  }
  Vector3 operator*(float k) const { return Vector3(x * k, y * k, z * k); }
};
struct Bounds {
  Vector3 minimum, maximum;
  __forceinline Vector3 corner(int i) const {
    return Vector3(i & 1 ? maximum.x : minimum.x, i & 2 ? maximum.y : minimum.y,
                   i & 4 ? maximum.z : minimum.z);
  }
};
class StackAlloc {
public:
  char storage[40];
};
struct DataPtr {
  unsigned offset;
  const void *getAddr(const void *base) const {
    if (!offset)
      return 0;
    return static_cast<const char *>(base) + offset;
  }
};
class DataArray {
public:
  const void *base;
  DataPtr ptr;
  int stride, count;
  DataArray(const void *b, DataPtr o, int s, int n)
      : base(b), ptr(o), stride(s), count(n) {}
  const void *pointer() const { return ptr.getAddr(base); }
};

class Block {
public:
  char header[0x14];
  Bounds bounds;
  char metadata[0x14];
  int objectCount;
  DataPtr boundsOffset, distancesOffset;
  char arrays[0x3c];
  unsigned cellStarts;
  int portalCount, tileCount;
  DataArray objectBounds() const {
    return DataArray(this, boundsOffset, 24, objectCount);
  }
  DataArray objectDistances() const {
    return DataArray(this, distancesOffset, 32, objectCount);
  }
  int cellCount() const {
    if (!cellStarts)
      return 0;
    const int *starts = reinterpret_cast<const int *>(
        reinterpret_cast<const char *>(this) + cellStarts);
    return starts[tileCount];
  }
};
class QueryState {
public:
  Block *root;
};
struct TagManager {
  int first, next;
};
struct Tag {
  TagManager *manager;
  int id;
  Tag(TagManager *mgr) : manager(mgr) {
    int v = mgr->next;
    mgr->next = v + 1;
    id = v;
  }
  ~Tag() {
    if (manager)
      manager->next = id;
  }
};
class QueryContext {
public:
  QueryState *state;
  StackAlloc allocator;
  int flags, error;
  char queryState[24];
  TagManager tags;
};
class ArrayMapper;
extern void Umbra_ArrayMapper_init(ArrayMapper *, size_t, size_t);
class ArrayMapper {
public:
  StackAlloc *allocator;
  const void *data, *cache;
  Tag tag;
  char readerState[12];
  int count;
  __forceinline ArrayMapper(QueryContext *ctx, const DataArray &array,
                            size_t pageSize)
      : allocator(&ctx->allocator), tag(&ctx->tags) {
    Umbra_ArrayMapper_init(this, array.stride, pageSize);
    const int elementCount = array.count;
    const void *start = array.pointer();
    count = elementCount;
    data = start;
  }
};
extern void *Umbra_QueryContext_allocWorkMem(QueryContext *, size_t, bool);

struct Clip {
  float z, w;
  __forceinline Clip(float z, float w) : z(z), w(w) {}
};
class Matrix4x4;
extern void Umbra_Matrix4x4_ident(Matrix4x4 *);
extern Matrix4x4 &Umbra_Matrix4x4_invert_Umbra_Matrix4x4(Matrix4x4 *, const Matrix4x4 &);
class Matrix4x4 {
public:
  float m[16];
  __forceinline Matrix4x4 &invert() { return Umbra_Matrix4x4_invert_Umbra_Matrix4x4(this, *this); }
  Matrix4x4() { Umbra_Matrix4x4_ident(this); }
  __forceinline Matrix4x4 &operator=(const Matrix4x4 &other) {
    for (int i = 0; i < 16; ++i)
      m[i] = other.m[i];
    return *this;
  }
  __forceinline float dot(int i, const Vector3 &p) const {
    return m[4 * i + 0] * p.x + m[4 * i + 1] * p.y + m[4 * i + 2] * p.z +
           m[4 * i + 3];
  }
  __forceinline Vector3 project(const Vector3 &p) const {
    float w = dot(3, p);
    Vector3 v(dot(0, p), dot(1, p), dot(2, p));
    v.x /= w;
    v.y /= w;
    v.z /= w;
    return v;
  }
};
class Transformer {
public:
  Matrix4x4 worldToClip;
  char frustum[0x520];
  bool hasFarPlane;
};
class ImpObjectDistanceParams {
public:
  Vector3 reference;
  float distanceScale;
  bool useReference;
  float minContribution;
};
struct CacheEntry {
  int key;
  int index;
  const void *data;
};
struct RaySteps {
  Vector3 right, left;
};
struct RayData {

  Vector3 extent;
  float limit;
  RayData() : limit(0) {}
};
static __forceinline const float &larger(const float &a, const float &b) {
  return a >= b ? a : b;
}

class PortalRayTracer {
public:
  QueryContext *context;
  Vector3 position;
  Transformer *transformer;
  Matrix4x4 clipToWorld;
  unsigned *visited;
  __declspec(align(16)) RaySteps steps;
  struct __declspec(align(16)) Plane {
    float x, y, z, w;
    Plane() : x(0), y(0), z(0), w(0) {}
  } nearPlane, farPlane, leftPlane, rightPlane;
  RayData ray;
  RaySteps slope;
  __declspec(align(16)) float farDepth;
  __m128 distanceScaleSq;
  struct VisibilityCache {
    float minContribution;
    CacheEntry cache[256];
    __forceinline VisibilityCache() {
      int remaining = 255;
      CacheEntry *entry = cache;
      while (remaining >= 0) {
        entry++->key = -1;
        --remaining;
      }
    }
  } visibility;
  ArrayMapper objectBounds, objectDistances;
  PortalRayTracer(QueryContext *, const Vector3 &,
                  const ImpObjectDistanceParams *, Transformer *);
};
// src: PDB 1.10.155 0x142906250
PortalRayTracer::PortalRayTracer(QueryContext *ctx, const Vector3 &camera,
                                 const ImpObjectDistanceParams *params,
                                 Transformer *transform)
    : context(ctx), position(camera), transformer(transform), steps(),
      nearPlane(), farPlane(), leftPlane(), rightPlane(), ray(), slope(),
      objectBounds(ctx, ctx->state->root->objectBounds(), 512),
      objectDistances(ctx, ctx->state->root->objectDistances(), 512) {
  int cells = ctx->state->root->cellCount();
  visited = static_cast<unsigned *>(
      Umbra_QueryContext_allocWorkMem(context, sizeof(unsigned) * ((cells + 31) >> 5), false));
  float scale =
      (!params || params->distanceScale <= 0.f) ? 1.f : params->distanceScale;
  distanceScaleSq = _mm_set1_ps(scale * scale);
  visibility.minContribution = !params ? 0.f : params->minContribution;
  farDepth = 1.f;
  if (transformer) {
    clipToWorld = transformer->worldToClip;
    clipToWorld.invert();
    if (!transformer->hasFarPlane) {
      const Bounds bounds = ctx->state->root->bounds;
      farDepth = 0.f;
      for (int i = 0; i < 8; ++i) {
        Vector3 p = bounds.corner(i);
        Clip clip(transformer->worldToClip.dot(2, p),
                  transformer->worldToClip.dot(3, p));
        if (clip.z >= 0.f)
          farDepth = larger(farDepth, clip.z / clip.w);
      }
      if (farDepth == 0.f)
        farDepth = 0.99f;
    }
    Vector3 center = clipToWorld.project(Vector3(0.f, 0.f, farDepth));
    Vector3 right = clipToWorld.project(Vector3(1.f, 1.f, farDepth));
    Vector3 left = clipToWorld.project(Vector3(-1.f, 1.f, farDepth));
    const Vector3 rightDelta = right - center;
    const Vector3 leftDelta = left - center;
    steps.right = rightDelta * (1.f / 64.f);
    steps.left = leftDelta * (1.f / 64.f);
    for (int i = 0; i < 3; ++i)
      ray.extent[i] = larger(fabsf(steps.right[i]), fabsf(steps.left[i]));
  }
}
} // namespace Umbra
}   // namespace ns_Umbra_PortalRayTracer_ctor

// @f4 0x142906b90
namespace ns_Umbra_PortalRayTracer_dtor {
namespace Umbra
{
class StackAlloc
{
public:
    void deallocate(void* memory);

private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
public:
    ~ArrayMapper();

private:
    unsigned char m_data[0x38];
};

class QueryContext
{
public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

private:
    void* m_state;
    StackAlloc m_allocator;
};

class PortalRayTracer
{
public:
    ~PortalRayTracer();

private:
    QueryContext* m_query;
    unsigned char m_pad8[0x58];
    void* m_buffer;
    unsigned char m_pad68[0x1128 - 0x68];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
};

// src: PDB 1.10.155 0x142906b90 (Umbra::PortalRayTracer::~PortalRayTracer)
PortalRayTracer::~PortalRayTracer()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace ns_Umbra_PortalRayTracer_dtor

// @f4 0x142908100
namespace ns_Umbra_PortalRayTracer_intersectAABB {
struct RayPoint {
    float x, y, z;

    RayPoint() {}
    RayPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    RayPoint operator-(const RayPoint &p) const { return RayPoint(x - p.x, y - p.y, z - p.z); }
    RayPoint operator*(const RayPoint &p) const {
        RayPoint v(x, y, z);
        v.z *= p.z;
        v.y *= p.y;
        v.x *= p.x;
        return v;
    }
    RayPoint operator*(float f) const {
        RayPoint v;
        v.y = y * f;
        v.x = x * f;
        v.z = z * f;
        return v;
    }
    float dot(const RayPoint &p) const { return x * p.x + y * p.y + z * p.z; }
    void operator-=(const RayPoint &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
    }
    void operator+=(const RayPoint &p) {
        x += p.x;
        y += p.y;
        z += p.z;
    }
};
struct RayView {
    unsigned char cameraState[0x4a0];
    RayPoint origin;
};
struct RayQuery {
    unsigned char queryState[0x18];
    const RayView *view;
    unsigned char traversalState[0xb0];
    RayPoint expansion;
    unsigned char projectionState[0x10];
    RayPoint inverseDirection;
    float expansionScale;
};
static const float &lesser(const float &a, const float &b) { return a <= b ? a : b; }
static const float &greater(const float &a, const float &b) { return a >= b ? a : b; }

bool Umbra_PortalRayTracer_intersectAABB(const RayQuery *query, RayPoint &lower, RayPoint &upper, float &entry,
                   float &exitDistance, const RayPoint &direction) {
    RayPoint corner;
    corner.x = direction.x < 0 ? lower.x : upper.x;
    corner.y = direction.y < 0 ? lower.y : upper.y;
    corner.z = direction.z < 0 ? lower.z : upper.z;
    RayPoint origin = query->view->origin;
    float distance = direction.dot(corner - origin) * query->expansionScale;
    RayPoint padding = query->expansion * greater(distance, 0.0f);
    lower -= padding;
    upper += padding;
    const RayPoint inv = query->inverseDirection;
    RayPoint t0 = lower - origin;
    t0.x *= inv.x;
    t0.y *= inv.y;
    t0.z *= inv.z;
    RayPoint t1 = (upper - origin) * inv;
    RayPoint nearBound(lesser(t0.x, t1.x), lesser(t0.y, t1.y), lesser(t0.z, t1.z));
    RayPoint farBound(greater(t0.x, t1.x), greater(t0.y, t1.y), greater(t0.z, t1.z));
    float first = entry;
    float last = FLT_MAX;
    first = greater(first, nearBound.x);
    last = lesser(last, farBound.x);
    first = greater(first, nearBound.y);
    last = lesser(last, farBound.y);
    first = greater(first, nearBound.z);
    last = lesser(last, farBound.z);
    entry = first;
    exitDistance = last;
    return first <= last;
}
}   // namespace ns_Umbra_PortalRayTracer_intersectAABB
