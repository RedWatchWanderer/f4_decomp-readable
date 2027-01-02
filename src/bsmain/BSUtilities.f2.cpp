// Functions of bsmain/BSUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <math.h>
#include "shared/BSTPointDefaultOps.h"
#include "shared/NiFrustum.h"
#include "types/NiPlane.h"
#include "types/NiCamera.h"
#include "types/ScrapHeap.h"

// @f4 0x141c94140  bsmain/BSUtilities.cpp:344
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS




class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData()
      : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

extern void NiCamera_SetViewFrustum(NiCamera *self, const NiFrustum &kFrustum);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern const __m128 DirectX_g_XMInfinity;

static inline NiPoint3 axis(const NiPoint4 &row) {
  return NiPoint3(row.v.x, row.v.y, row.v.z);
}

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static inline __m128 swizzle(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

static inline __m128 dot3(__m128 left, __m128 right) {
  PackedFloat4 product = _mm_mul_ps(left, right);
  __m128 yz = _mm_shuffle_ps(product, product, 0x99);
  __m128 sum = _mm_add_ss(_mm_add_ss(product, yz), _mm_shuffle_ps(yz, yz, 0x55));
  return _mm_shuffle_ps(sum, sum, 0);
}

static inline PackedFloat4 normalize(__m128 v) {
  __m128 squared = dot3(v, v);
  __m128 length = _mm_sqrt_ps(squared);
  __m128 unit = _mm_div_ps(v, length);
  return _mm_and_ps(_mm_and_ps(unit, _mm_cmpneq_ps(length, _mm_setzero_ps())),
                    _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}

static inline PackedFloat4 reflectAxis(__m128 v, __m128 normal, __m128 two) {
  PackedFloat4 unit = normalize(v);
  __m128 projection = _mm_mul_ss(dot3(unit, normal), two);
  return _mm_sub_ps(_mm_mul_ps(swizzle<0>(_mm_load_ss(projection.m128_f32)), normal), unit);
}

template <class T> static inline void putXYZ(T &point, __m128 v) {
  point.x = _mm_cvtss_f32(v);
  point.y = _mm_cvtss_f32(swizzle<0x55>(v));
  point.z = _mm_cvtss_f32(swizzle<0xaa>(v));
}

static inline void setRow(NiPoint4::NiPoint4Struct &point, __m128 v) {
  float x = _mm_cvtss_f32(v);
  float y = _mm_cvtss_f32(swizzle<0x55>(v));
  point.x = x;
  point.y = y;
  point.z = _mm_cvtss_f32(swizzle<0xaa>(v));
  point.w = 0.0f;
}

void BSUtilities_ReflectCameraAboutArbitraryPlane(const NiCamera &apCamera, const NiPlane &apPlane,
                   NiCamera &apReflectedCamera) {
  __declspec(align(16)) NiPoint3A normal(apPlane.m_kNormal);
  __declspec(align(16)) NiPoint3A position(apCamera.m_kWorld.m_Translate);
  __declspec(align(16)) NiPoint3A forward(axis(apCamera.m_kWorld.m_Rotate.m_pEntry[0]));
  __declspec(align(16)) NiPoint3A up(axis(apCamera.m_kWorld.m_Rotate.m_pEntry[2]));
  __declspec(align(16)) NiPoint3A right(axis(apCamera.m_kWorld.m_Rotate.m_pEntry[1]));

  const __m128 two = _mm_set_ss(2.0f);
  __m128 planeNormal = _mm_load_ps(&normal.x);
  float distance = apPlane.m_kNormal.x * position.x + apPlane.m_kNormal.y * position.y +
                   apPlane.m_kNormal.z * position.z - apPlane.m_fConstant;
  PackedFloat4 reflectedPosition = _mm_add_ps(
      _mm_load_ps(&position.x),
      _mm_mul_ps(_mm_set1_ps(distance * two.m128_f32[0]),
                 _mm_sub_ps(_mm_setzero_ps(), planeNormal)));

  // Reverse the lateral axis to preserve the handedness of the reflected frame.
  __m128 reflectedForward = reflectAxis(
      _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&forward.x)), planeNormal, two);
  __m128 reflectedUp = reflectAxis(
      _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&up.x)), planeNormal, two);
  __m128 reflectedRight = reflectAxis(_mm_load_ps(&right.x), planeNormal, two);

  putXYZ(apReflectedCamera.m_kLocal.m_Translate, reflectedPosition);
  // The first row stages X and Y before writing either component.
  setRow(apReflectedCamera.m_kLocal.m_Rotate.m_pEntry[0].v, reflectedForward);
  putXYZ(apReflectedCamera.m_kLocal.m_Rotate.m_pEntry[1].v, reflectedRight);
  apReflectedCamera.m_kLocal.m_Rotate.m_pEntry[1].v.w = 0;
  putXYZ(apReflectedCamera.m_kLocal.m_Rotate.m_pEntry[2].v, reflectedUp);
  apReflectedCamera.m_kLocal.m_Rotate.m_pEntry[2].v.w = 0;
  apReflectedCamera.m_kLocal.m_fScale = fabsf(apCamera.m_kWorld.m_fScale);

  NiCamera_SetViewFrustum(&apReflectedCamera, apCamera.m_kViewFrustum);
  NiUpdateData update;
  NiAVObject_Update(&apReflectedCamera, update);
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c946d0  bsmain/BSUtilities.cpp:829
namespace ns_BSUtilities_GenerateConvexHull2D {

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint2 {
public:
  T x;
  T y;
};

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint3 {
public:
  T x;
  T y;
  T z;
};

namespace {
struct QuickHullList {
  unsigned int uiIndex;
  unsigned int uiNext;
};

static inline float SignedDistance(const BSTPoint3<float> &line,
                                   const BSTPoint2<int> &point) {
  return line.x * float(point.x) + line.y * float(point.y) - line.z;
}

// @f4-second-body 0x141c953e0
void QuickHull2D(ScrapHeap *apScrapHeap, unsigned auiInCount,
                 const BSTPoint2<int> *apIn, unsigned &auiFreeHull,
                 QuickHullList *apHull, unsigned auiPt0, unsigned auiPt1,
                 const BSTPoint3<float> &aLine, unsigned &auiSetCount,
                 unsigned *apuiSet) {
  unsigned farthest = 0;
  if (auiSetCount) {
    float maxDistance = fabsf(SignedDistance(aLine, apIn[apuiSet[0]]));
    for (unsigned i = 1; i < auiSetCount; ++i) {
      float distance = fabsf(SignedDistance(aLine, apIn[apuiSet[i]]));
      if (distance > maxDistance) {
        farthest = i;
        maxDistance = distance;
      }
    }
  }
  const QuickHullList &lastHull = apHull[auiPt1];
  const unsigned newHull = auiFreeHull++;
  apHull[newHull].uiIndex = apuiSet[farthest];
  apHull[newHull].uiNext = auiPt1;
  QuickHullList &firstHull = apHull[auiPt0];
  firstHull.uiNext = newHull;
  if (auiSetCount > 1) {
    const unsigned lastIndex = lastHull.uiIndex;
    const BSTPoint2<int> &first = apIn[firstHull.uiIndex];
    const BSTPoint2<int> &point = apIn[apuiSet[farthest]];
    BSTPoint3<float> klineA, klineB;

    {
      const int firstY = first.y;
      const float normalX = float(firstY) - float(point.y);
      const float firstX = float(first.x);
      klineA.x = normalX;
      const float normalY = float(point.x) - firstX;
      klineA.y = normalY;
      klineA.z = firstX * normalX + float(firstY) * normalY;
    }

    {
      const int lastY = apIn[lastIndex].y;
      const float normalX = float(point.y) - float(lastY);
      const float lastX = float(apIn[lastIndex].x);
      klineB.x = normalX;
      const float normalY = lastX - float(point.x);
      klineB.y = normalY;
      klineB.z = lastX * normalX + float(lastY) * normalY;
    }

    unsigned *setA = static_cast<unsigned *>(
        apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
    unsigned *setB = static_cast<unsigned *>(
        apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
    unsigned uisetCountA = 0, uisetCountB = 0;
    for (unsigned i = 0; i < auiSetCount; ++i) {
      if (i != farthest) {
        const unsigned index = apuiSet[i];
        if (SignedDistance(klineA, apIn[index]) > 0.f)
          setA[uisetCountA++] = index;
        else if (SignedDistance(klineB, apIn[index]) > 0.f)
          setB[uisetCountB++] = index;
      }
    }
    if (uisetCountA)
      QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, auiPt0,
                  newHull, klineA, uisetCountA, setA);
    if (uisetCountB)
      QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, newHull,
                  auiPt1, klineB, uisetCountB, setB);
    apScrapHeap->Deallocate(setA);
    apScrapHeap->Deallocate(setB);
  }
}
} // namespace

class BSUtilities {
public:
  static void GenerateConvexHull2D(ScrapHeap *apScrapHeap,
                                   unsigned int auiInCount,
                                   const BSTPoint2<int> *apIn,
                                   unsigned int &auiOutCount,
                                   unsigned int *apOut);
};

// src: PC_PDB_2019 0x141c946d0
void BSUtilities::GenerateConvexHull2D(ScrapHeap *apScrapHeap,
                                       unsigned int auiInCount,
                                       const BSTPoint2<int> *apIn,
                                       unsigned int &auiOutCount,
                                       unsigned int *apOut) {
  auiOutCount = 0;
  if (auiInCount <= 3) {
    for (unsigned int uiindex = 0; uiindex < auiInCount; ++uiindex)
      apOut[uiindex] = uiindex;
    return;
  }
  QuickHullList *phull = static_cast<QuickHullList *>(
      apScrapHeap->Allocate(auiInCount * sizeof(QuickHullList), 8));
  phull[0].uiIndex = 0;
  phull[1].uiIndex = 0;
  for (unsigned int uiindex = 1; uiindex < auiInCount; ++uiindex) {
    if (apIn[uiindex].x < apIn[phull[0].uiIndex].x)
      phull[0].uiIndex = uiindex;
    if (apIn[uiindex].x > apIn[phull[1].uiIndex].x)
      phull[1].uiIndex = uiindex;
    if (uiindex > 1)
      phull[uiindex].uiIndex = 0xffff;
  }
  phull[0].uiNext = 1;
  phull[1].uiNext = 0;
  const BSTPoint2<int> &p0 = apIn[phull[0].uiIndex];
  const BSTPoint2<int> &p1 = apIn[phull[1].uiIndex];
  BSTPoint3<float> kline;
  kline.x = float(p0.y) - float(p1.y);
  kline.y = float(p1.x) - float(p0.x);
  kline.z = float(p0.x) * kline.x + float(p0.y) * kline.y;
  unsigned int *pset0 = static_cast<unsigned int *>(
      apScrapHeap->Allocate(auiInCount * sizeof(unsigned int), 8));
  unsigned int *pset1 = static_cast<unsigned int *>(
      apScrapHeap->Allocate(auiInCount * sizeof(unsigned int), 8));
  unsigned int uisetCount0 = 0;
  unsigned int uisetCount1 = 0;
  for (unsigned int uiindex = 0; uiindex < auiInCount; ++uiindex) {
    if (uiindex == phull[0].uiIndex || uiindex == phull[1].uiIndex)
      continue;
    float fdist = float(apIn[uiindex].y) * kline.y + float(apIn[uiindex].x) * kline.x - kline.z;
    if (fdist > 0.0f)
      pset0[uisetCount0++] = uiindex;
    else if (fdist < 0.0f)
      pset1[uisetCount1++] = uiindex;
  }
  unsigned int uifreehull = 2;
  if (uisetCount0)
    QuickHull2D(apScrapHeap, auiInCount, apIn, uifreehull, phull, 0, 1,
                kline, uisetCount0, pset0);
  if (uisetCount1)
    QuickHull2D(apScrapHeap, auiInCount, apIn, uifreehull, phull, 1, 0,
                kline, uisetCount1, pset1);
  apOut[auiOutCount] = phull[0].uiIndex;
  ++auiOutCount;
  for (unsigned int uiiter = phull[0].uiNext; uiiter; uiiter = phull[uiiter].uiNext) {
    apOut[auiOutCount] = phull[uiiter].uiIndex;
    ++auiOutCount;
  }
  apScrapHeap->Deallocate(pset0);
  apScrapHeap->Deallocate(pset1);
  apScrapHeap->Deallocate(phull);
}
}   // namespace ns_BSUtilities_GenerateConvexHull2D

// @f4 0x141c953e0  bsmain/BSUtilities.cpp:731
namespace ns_QuickHull2D {

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint2 {
public:
  T x;
  T y;
};

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint3 {
public:
  T x;
  T y;
  T z;
};

namespace {
struct QuickHullList {
  unsigned int uiPoint;
  unsigned int uiNext;
};

static inline float SignedDistance(const BSTPoint3<float>& line, const BSTPoint2<int>& point) {
    return line.x * float(point.x) + line.y * float(point.y) - line.z;
}

// src: PC_PDB_2019 0x141c953e0
void QuickHull2D(ScrapHeap* apScrapHeap, unsigned auiInCount, const BSTPoint2<int>* apIn,
                 unsigned& auiFreeHull, QuickHullList* apHull, unsigned auiPt0, unsigned auiPt1,
                 const BSTPoint3<float>& aLine, unsigned& auiSetCount, unsigned* apuiSet) {
    unsigned uipt2 = 0;
    if (auiSetCount) {
        float fmaxdist = fabsf(SignedDistance(aLine, apIn[apuiSet[0]]));
        for (unsigned i = 1; i < auiSetCount; ++i) {
            float distance = fabsf(SignedDistance(aLine, apIn[apuiSet[i]]));
            if (distance > fmaxdist) {
                uipt2 = i;
                fmaxdist = distance;
            }
        }
    }
    const QuickHullList& lastHull = apHull[auiPt1];
    const unsigned uipt2hull = auiFreeHull++;
    apHull[uipt2hull].uiPoint = apuiSet[uipt2];
    apHull[uipt2hull].uiNext = auiPt1;
    QuickHullList& firstHull = apHull[auiPt0];
    firstHull.uiNext = uipt2hull;
    if (auiSetCount > 1) {
        const unsigned kpt1 = lastHull.uiPoint;
        const BSTPoint2<int>& first = apIn[firstHull.uiPoint];
        const BSTPoint2<int>& point = apIn[apuiSet[uipt2]];
        BSTPoint3<float> klineA, klineB;

        {
            const int firstY = first.y;
            const float normalX = float(firstY) - float(point.y);
            const float firstX = float(first.x);
            klineA.x = normalX;
            const float normalY = float(point.x) - firstX;
            klineA.y = normalY;
            klineA.z = firstX * normalX + float(firstY) * normalY;
        }

        {
            const int lastY = apIn[kpt1].y;
            const float normalX = float(point.y) - float(lastY);
            const float lastX = float(apIn[kpt1].x);
            klineB.x = normalX;
            const float normalY = lastX - float(point.x);
            klineB.y = normalY;
            klineB.z = lastX * normalX + float(lastY) * normalY;
        }

        unsigned* psetA = static_cast<unsigned*>(apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
        unsigned* psetB = static_cast<unsigned*>(apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
        unsigned uisetCountA = 0, uisetCountB = 0;
        for (unsigned i = 0; i < auiSetCount; ++i) {
            if (i != uipt2) {
                const unsigned index = apuiSet[i];
                if (SignedDistance(klineA, apIn[index]) > 0.f)
                    psetA[uisetCountA++] = index;
                else if (SignedDistance(klineB, apIn[index]) > 0.f)
                    psetB[uisetCountB++] = index;
            }
        }
        if (uisetCountA)
            QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, auiPt0, uipt2hull, klineA, uisetCountA, psetA);
        if (uisetCountB)
            QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, uipt2hull, auiPt1, klineB, uisetCountB, psetB);
        apScrapHeap->Deallocate(psetA);
        apScrapHeap->Deallocate(psetB);
    }
}
}
}   // namespace ns_QuickHull2D
