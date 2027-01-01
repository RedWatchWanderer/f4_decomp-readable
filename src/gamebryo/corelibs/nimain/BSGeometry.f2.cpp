// Functions of gamebryo/corelibs/nimain/BSGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141bb0f40  gamebryo/corelibs/nimain/BSGeometry.cpp:190
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
};
struct NiTransform {
  __m128 m_Rotate[3];
  NiPoint3 m_Translate;
  float m_fScale;
  AlignedPoint rotate(const NiPoint3 &v) const {
    AlignedPoint r;
    r.x = v.x * m_Rotate[0].m128_f32[0] + v.y * m_Rotate[1].m128_f32[0] +
          v.z * m_Rotate[2].m128_f32[0];
    r.y = v.x * m_Rotate[0].m128_f32[1] + v.y * m_Rotate[1].m128_f32[1] +
          v.z * m_Rotate[2].m128_f32[1];
    r.z = v.x * m_Rotate[0].m128_f32[2] + v.y * m_Rotate[1].m128_f32[2] +
          v.z * m_Rotate[2].m128_f32[2];
    return r;
  }
};
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : m_kCenter(NiPoint3_ZERO), radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    m_kCenter = b.m_kCenter;
    radius = b.radius;
    return *this;
  }
  void Update(const NiBound &, const NiTransform &);
  bool operator==(const NiBound &b) const {
    return m_kCenter == b.m_kCenter && radius == b.radius;
  }
};
struct Instance {
  void BSSkin_Instance_UpdateModelBound(NiBound &bound);
};
struct BSGeometry {
  char sceneState[0x70];
  NiTransform m_kWorld;
  NiBound m_kWorldBound;
  char previousWorld[0x48];
  unsigned __int64 m_uFlags;
  char geometryState[0x10];
  NiBound kModelBound;
  void *spProperties[2];
  Instance *spSkinInstance;
  bool fixedBound() const { return ((m_uFlags >> 13) & 1) != 0; }
  bool boundUnchanged() const { return ((m_uFlags >> 30) & 1) != 0; }
  void setBoundUnchanged(bool b) {
    unsigned __int64 next = m_uFlags;
    if (b)
      next |= 1ull << 30;
    else
      next &= ~(1ull << 30);
    m_uFlags = next;
  }
  void UpdateWorldBound();
};
void BSGeometry::UpdateWorldBound() {
  NiBound &out = m_kWorldBound;
  NiBound previous = out;
  if (fixedBound() && previous.radius != 0)
    return;
  if (spSkinInstance) {
    NiBound bound;
    spSkinInstance->BSSkin_Instance_UpdateModelBound(bound);
    if (_isnan(bound.radius) || !_finite(bound.radius))
      bound = previous;
    AlignedPoint rotated = m_kWorld.rotate(bound.m_kCenter);
    __m128 p = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_set1_ps(m_kWorld.m_fScale));
    out.m_kCenter.x = p.m128_f32[0];
    out.m_kCenter.y = p.m128_f32[1];
    out.m_kCenter.z = p.m128_f32[2];
    out.m_kCenter += m_kWorld.m_Translate;
    out.radius = m_kWorld.m_fScale * bound.radius;
  } else
    out.Update(kModelBound, m_kWorld);
  if (boundUnchanged())
    setBoundUnchanged(previous == out);
}

// @f4 0x142aef0f0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_BSGeometry;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_BSGeometry()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_BSGeometry = factor / sqrtf(divisor);
}

// @f4 0x142aef110  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSGeometry;

void init_ISQRT_FACTOR_BSGeometry()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSGeometry = result;
}
