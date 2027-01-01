// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14029a810  shared/tempeffects/BSDismemberUtils.cpp:91
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];

inline NiPoint2 operator+(const NiPoint2 &a, const NiPoint2 &b) {
  NiPoint2 r = a;
  r.x += b.x;
  r.y += b.y;
  return r;
}
inline NiPoint2 operator-(const NiPoint2 &a, const NiPoint2 &b) {
  NiPoint2 r = a;
  r.x -= b.x;
  r.y -= b.y;
  return r;
}
inline NiPoint2 operator*(const NiPoint2 &a, float f) {
  NiPoint2 r = a;
  r.x *= f;
  r.y *= f;
  return r;
}

struct Packed {
  __m128 value;
  Packed(__m128 a) { _mm_store_ps(value.m128_f32, a); }
  operator __m128() const { return value; }
};
template <int order> static __m128 PermuteP(Packed p) { return _mm_shuffle_ps(p, p, order); }
class NiPoint3A {
public:
  union {
    struct {
      float x, y, z, pad;
    };
    __m128 v;
  };
  NiPoint3A() {}
  NiPoint3A(__m128 av) : v(av) {}
  NiPoint3A(const NiPoint3A &p) : v(p.v) {}
  NiPoint3A &operator=(const NiPoint3A &p) {
    v = p.v;
    return *this;
  }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  operator const NiPoint3 &() const { return *reinterpret_cast<const NiPoint3 *>(this); }
  NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(v, p.v); }
  NiPoint3A operator+(const NiPoint3A &p) const { return _mm_add_ps(v, p.v); }
  NiPoint3A operator*(const __m128 &f) const { return _mm_mul_ps(v, f); }
  void Unitize() {
    Packed dir = v;
    __m128 sq = _mm_mul_ps(dir, dir);
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    Packed sum = _mm_add_ss(sq, yz);
    sum = _mm_add_ss(sum, PermuteP<0x55>(yz));
    Packed length = _mm_sqrt_ps(PermuteP<0>(sum));
    __m128 unit = _mm_div_ps(dir, length);
    Packed nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    v = _mm_and_ps(unit, finite);
  }
  void UnitizeB() {
    Packed dir = v;
    __m128 sq = _mm_mul_ps(dir, dir);
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    Packed sum = _mm_add_ss(sq, yz);
    sum = _mm_add_ss(sum, PermuteP<0x55>(yz));
    Packed length = _mm_sqrt_ps(PermuteP<0>(sum));
    __m128 unit = _mm_div_ps(dir, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    v = _mm_and_ps(unit, finite);
  }
};

static inline __m128 Splat(float f) { return _mm_load_ps1(&f); }
class NiPlane {
public:
  NiPoint3 m_kNormal;
  float m_fConstant;
};

class NiColorA {
public:
  float r, g, b, a;
  NiColorA() {}
  NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}
  NiColorA operator-(const NiColorA &c) const {
    NiColorA res = *this;
    res.r -= c.r;
    res.g -= c.g;
    res.b -= c.b;
    res.a -= c.a;
    return res;
  }
  NiColorA operator*(float f) const {
    NiColorA res = *this;
    res.r *= f;
    res.g *= f;
    res.b *= f;
    res.a *= f;
    return res;
  }
  NiColorA operator+(const NiColorA &c) const {
    NiColorA res = *this;
    res.r += c.r;
    res.g += c.g;
    res.b += c.b;
    (&res.a)[0] += c.a;
    return res;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };
  BSScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&elements);
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
  }
  unsigned size() const { return elements.size; }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  void Add(const T &value) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned index = elements.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};

namespace BSDismember {
struct VertexData {
  NiColorA Color;
  float BoneWeights[4];
  NiPoint3A Position;
  NiPoint3A Normal;
  NiPoint3A Binormal;
  NiPoint3A Tangent;
  NiPoint2 TexCoord0;
  NiPoint2 pad68;
  NiPoint2 TexCoord1;
  NiPoint2 pad78;
  unsigned char uiBoneIndex[4];
  char pad84[0x2c];
  float fEyeData;
};
struct SortedBoneData {
  unsigned char bone;
  float weight;
};
struct SortPred {};
float EdgePlaneIntersect(const NiPlane &arPlane, const VertexData &arEdgeStart, const VertexData &arEdgeEnd, VertexData &arIntersection);
}

extern unsigned ArrayPartitionRecursive_BSDismember(BSScrapArray<BSDismember::SortedBoneData> &, const BSDismember::SortPred &, unsigned, unsigned);
extern void ArrayQuickSortRecursive_BSDismember(BSScrapArray<BSDismember::SortedBoneData> &, const BSDismember::SortPred &, unsigned, unsigned);

template <class T, class P> inline void ArrayQuickSortRecursive(BSScrapArray<T> &arr, const P &pred, unsigned lo, unsigned hi) {
  if (lo < hi) {
    unsigned pivot = ArrayPartitionRecursive_BSDismember(arr, pred, lo, hi);
    if (pivot != 0)
      ArrayQuickSortRecursive_BSDismember(arr, pred, lo, pivot - 1);
    if (pivot < arr.size() - 1)
      ArrayQuickSortRecursive_BSDismember(arr, pred, pivot + 1, hi);
  }
}
template <class T, class P> inline void ArrayQuickSort(BSScrapArray<T> &arr, const P &pred) {
  if (arr.size() > 1)
    ArrayQuickSortRecursive(arr, pred, 0, arr.size() - 1);
}

static __forceinline void AddBoneWeight(BSScrapArray<BSDismember::SortedBoneData> &bonedataA, const BSDismember::VertexData &vert, unsigned i, float weight) {
  const BSDismember::VertexData *pv = &vert;
  unsigned found = ~0u;
  for (unsigned j = 0; j < bonedataA.size() && found == ~0u; ++j) {
    if (pv->uiBoneIndex[i] == bonedataA[j].bone)
      found = j;
  }
  if (found != ~0u) {
    bonedataA[found].weight += weight;
  } else {
    BSDismember::SortedBoneData entry;
    entry.bone = pv->uiBoneIndex[i];
    entry.weight = weight;
    bonedataA.Add(entry);
  }
}

// src: PC_PDB_2019 0x14029a810
float BSDismember::EdgePlaneIntersect(const NiPlane &arPlane, const VertexData &arEdgeStart, const VertexData &arEdgeEnd, VertexData &arIntersection) {
  float fnormalize;
  float boneWeightsEnd[4];
  fnormalize = 0.0f;
  float result = 3.402823466e38F;
  const NiPoint3 normal = arPlane.m_kNormal;
  NiPoint3 k = normal * arPlane.m_fConstant;
  NiPoint3A dir = arEdgeEnd.Position - arEdgeStart.Position;
  float D = dir.Dot(normal);
  float t;
  if (fabsf(D) <= 0.000001f) {
    t = 0.5f;
  } else {
    t = (k - arEdgeStart.Position).Dot(normal) / D;
    result = t;
    if (t < 0.0f || t > 1.0f) {
      t = 0.5f;
      arIntersection.fEyeData = (arEdgeEnd.fEyeData - arEdgeStart.fEyeData) * t + arEdgeStart.fEyeData;
    }
  }
  const __m128 tv = Splat(t);
  arIntersection.Position = (arEdgeEnd.Position - arEdgeStart.Position) * tv + arEdgeStart.Position;
  arIntersection.Normal = (arEdgeEnd.Normal - arEdgeStart.Normal) * tv + arEdgeStart.Normal;
  arIntersection.Binormal = (arEdgeEnd.Binormal - arEdgeStart.Binormal) * tv + arEdgeStart.Binormal;
  arIntersection.Tangent = (arEdgeEnd.Tangent - arEdgeStart.Tangent) * tv + arEdgeStart.Tangent;
  arIntersection.TexCoord0 = arEdgeStart.TexCoord0 + (arEdgeEnd.TexCoord0 - arEdgeStart.TexCoord0) * t;
  arIntersection.TexCoord1 = arEdgeStart.TexCoord1 + (arEdgeEnd.TexCoord1 - arEdgeStart.TexCoord1) * t;
  auto t2 = arEdgeStart.Color;
  arIntersection.Color = t2 + (arEdgeEnd.Color - t2) * t;
  arIntersection.Normal.Unitize();
  arIntersection.Binormal.UnitizeB();
  arIntersection.Tangent.Unitize();
  BSScrapArray<SortedBoneData> bonedataA;
  float boneWeightsStart[4];

  boneWeightsStart[0] = arEdgeStart.BoneWeights[0];
  boneWeightsStart[1] = arEdgeStart.BoneWeights[1];
  boneWeightsStart[2] = arEdgeStart.BoneWeights[2];
  boneWeightsStart[3] = arEdgeStart.BoneWeights[3];
  boneWeightsEnd[0] = arEdgeEnd.BoneWeights[0];
  boneWeightsEnd[1] = arEdgeEnd.BoneWeights[1];
  boneWeightsEnd[2] = arEdgeEnd.BoneWeights[2];
  boneWeightsEnd[3] = arEdgeEnd.BoneWeights[3];
  for (unsigned i = 0; i < 4; ++i) {
    if (boneWeightsStart[i] > 0.0f)
      AddBoneWeight(bonedataA, arEdgeStart, i, boneWeightsStart[i] * t);
    if (boneWeightsEnd[i] > 0.0f)
      AddBoneWeight(bonedataA, arEdgeEnd, i, (1.0f - t) * boneWeightsEnd[i]);
  }
  ArrayQuickSort(bonedataA, SortPred());
  for (unsigned i = 0; i < bonedataA.size(); ++i) {
    switch (i) {
    case 0:
      arIntersection.uiBoneIndex[0] = bonedataA[0].bone;
      if (i == bonedataA.size() - 1)
        arIntersection.BoneWeights[0] = 1.0f - fnormalize;
      else
        arIntersection.BoneWeights[0] = bonedataA[0].weight;
      break;
    case 1:
      arIntersection.uiBoneIndex[1] = bonedataA[1].bone;
      if (i == bonedataA.size() - 1)
        arIntersection.BoneWeights[1] = 1.0f - fnormalize;
      else
        arIntersection.BoneWeights[1] = bonedataA[1].weight;
      break;
    case 2:
      arIntersection.uiBoneIndex[2] = bonedataA[2].bone;
      if (i == bonedataA.size() - 1)
        arIntersection.BoneWeights[2] = 1.0f - fnormalize;
      else
        arIntersection.BoneWeights[2] = bonedataA[2].weight;
      break;
    case 3:
      arIntersection.uiBoneIndex[3] = bonedataA[3].bone;
      if (i == bonedataA.size() - 1)
        arIntersection.BoneWeights[3] = 1.0f - fnormalize;
      else
        arIntersection.BoneWeights[3] = bonedataA[3].weight;
      break;
    }
    fnormalize += bonedataA[i].weight;
  }
  return result;
}
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
