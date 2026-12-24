// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include <float.h>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <emmintrin.h>
#include <math.h>

// @f4 0x14249e9d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_ComputeApproxLocationForDistance_float_float_float_NiPoint3 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14249e9d0

extern const NiPoint3 NiPoint3_ZERO_2;   // all-zero point

// 0x48 bytes; the location at +0 (base) and the tangent at +0x38.
class BSPathingNode : public BSPathingLocation
{
public:
    void* pActionAtNode;   // 0x30  src: reasoned
    NiPoint3 Tangent;      // 0x38  src: reasoned
    float fUnknown44;      // 0x44  meaning unknown
};

// 0x40 bytes: four spline keys and the cached length.  src: reasoned (layout from the constructor 0x1400d23e0)
class BSPathingSpline
{
public:
    BSPathingSpline() : kStart(NiPoint3_ZERO_2), kStartTangent(NiPoint3_ZERO_2), kEnd(NiPoint3_ZERO_2), kEndTangent(NiPoint3_ZERO_2), kCoefficient(NiPoint3_ZERO_2), fLength(FLT_MAX)
    {
    }
    void SetKeys(const NiPoint3& arStart, const NiPoint3& arStartTangent, const NiPoint3& arEnd, const NiPoint3& arEndTangent, bool abNormalize);
    bool FindPointOnSpline(float afParameter, float afDistance, bool abForward, float& arfParameter, NiPoint3& arPoint, float afTolerance);
    float ApproxLength(float afStart, float afEnd, unsigned int auiSteps);

    NiPoint3 kStart;          // 0x00
    NiPoint3 kStartTangent;   // 0x0c
    NiPoint3 kEnd;            // 0x18
    NiPoint3 kEndTangent;     // 0x24
    NiPoint3 kCoefficient;    // 0x30
    float fLength;            // 0x3c
};

class BSPathingNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSPathingNode& operator[](unsigned int auiIndex) const { return static_cast<BSPathingNode*>(data)[auiIndex]; }
    BSPathingNode& Last() const { return (*this)[size - 1]; }   // src: reasoned (the kept GetLastNode rereads the size here)
};

class BSPathingSolution
{
public:
    unsigned char kRefCountAndVirtualNodes[0x90];
    BSPathingNodeArray CurrentPathingNodes;   // 0x90

    // @f4-second-body 0x1424a3740
    const BSPathingNode* GetLastNode() const
    {
        if (CurrentPathingNodes.size == 0)
            return 0;
        return &CurrentPathingNodes.Last();
    }
    void ComputeApproxLocationForDistance(float afCurrentParameter, float afDistanceTraveled, float& arfNewParameter, NiPoint3& arRetPoint) const;
};

void BSPathingSolution::ComputeApproxLocationForDistance(float afCurrentParameter, float afDistanceTraveled, float& arfNewParameter, NiPoint3& arRetPoint) const
{
    if (afCurrentParameter >= (float)(CurrentPathingNodes.size - 1)) {
        arRetPoint = GetLastNode()->Location;
        arfNewParameter = (float)(CurrentPathingNodes.size - 1);
        return;
    }

    int iNode = (int)afCurrentParameter;
    unsigned int uiNextNode = iNode + 1;
    const BSPathingNode* pStartNode = &CurrentPathingNodes[iNode];
    const BSPathingNode* pEndNode = &CurrentPathingNodes[uiNextNode];
    afCurrentParameter -= (float)iNode;
    BSPathingSpline spline;
    spline.SetKeys(pStartNode->Location, pStartNode->Tangent, pEndNode->Location, pEndNode->Tangent, false);
    float fLength = spline.ApproxLength(afCurrentParameter, 1.0f, 2);
    while (iNode < (int)(CurrentPathingNodes.size - 2) && fLength < afDistanceTraveled) {
        afDistanceTraveled -= fLength;
        ++iNode;
        ++uiNextNode;
        pStartNode = pEndNode;
        pEndNode = &CurrentPathingNodes[uiNextNode];
        spline.SetKeys(pStartNode->Location, pStartNode->Tangent, pEndNode->Location, pEndNode->Tangent, false);
        afCurrentParameter = 0.0f;
        fLength = spline.ApproxLength(afCurrentParameter, 1.0f, 2);
    }

    if (fLength > afDistanceTraveled) {
        if (spline.FindPointOnSpline(afCurrentParameter, afDistanceTraveled, true, arfNewParameter, arRetPoint, 10.0f)) {
            arfNewParameter = (float)iNode + arfNewParameter;
        } else {
            arRetPoint = pEndNode->Location;
            arfNewParameter = (float)(iNode + 1);
        }
    } else {
        arRetPoint = GetLastNode()->Location;
        arfNewParameter = (float)(CurrentPathingNodes.size - 1);
    }
}
}   // namespace ns_BSPathingSolution_ComputeApproxLocationForDistance_float_float_float_NiPoint3
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1424a2490
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_IterateOverPathTangentAndAcceleration {
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct __declspec(align(16)) PathVector : NiPoint3 {
  float w;
  PathVector() {}
  PathVector(const NiPoint3 &point) : NiPoint3(point) {}

  operator __m128() const { return _mm_load_ps(&x); }
  PathVector &operator=(__m128 v) {
    _mm_store_ps(&x, v);
    return *this;
  }
};
// Data members of the PDB's BSPathingSolution and BSPathingNode (BSPathingNode's
// members after its BSPathingLocation base are not named in the facts).
class BSPathingNode : public BSPathingLocation {
public:
  uint64_t uiUnknown30;  // meaning unknown
  NiPoint3 kUnknown38;   // meaning unknown
};
class BSVirtualPathingNode;
template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > {};

extern const __m128 DirectX_g_XMInfinity;
extern unsigned iFindMaxSpeedMinIterationCountSC_uValue_str; // iFindMaxSpeedMinIterationCount
extern float fFindMaxSpeedMinParamIncrementPercentSC_uValue_str;    // fFindMaxSpeedMinParamIncrementPercent

extern const float real_3dcccccd;
namespace {
struct FindMinimumTurnRadiusFunctor {
  float fMinimumRadius;
};
}

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  template <class T>
  void IterateOverPathTangentAndAcceleration(T &arFunctor, float afParameter,
                                             float afMaxLookAheadDistance);
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;

  unsigned length() const { return CurrentPathingNodes.size; }
  NiPoint3 positionAt(unsigned index) const {
    const BSPathingNode *p = &static_cast<const BSPathingNode *>(CurrentPathingNodes.data)[index];
    return p->Location;
  }
  bool ComputeLocationFromParameter(float parameter, PathVector &point) const;
  bool FindTangentAndAccelerationOnPath(float parameter, PathVector &first,
                     PathVector &second) const;
  bool FindPointOnPathImpl(const PathVector *const &origin, float start,
                     float distance, bool forward, float &end,
                     PathVector &point, float scale) const;
};
static inline float distanceBetween(const PathVector &a, const PathVector &b) {
  __m128 v = _mm_sub_ps(a, b);
  __m128 square = _mm_mul_ps(v, v);
  __m128 other = _mm_shuffle_ps(square, square, 0x66);
  square = _mm_add_ss(square, other);
  other = _mm_shuffle_ps(other, other, 0x55);
  square = _mm_add_ss(square, other);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}
static inline float curvatureRadius(const PathVector &first, const PathVector &second) {
  float speed = sqrtf(first.x * first.x + first.y * first.y);
  float radius = FLT_MAX;
  float cross = fabsf(first.y * second.x - first.x * second.y);
  if (cross > real_3dcccccd)
    radius = speed * speed * speed / cross;
  return radius;
}
// src: PC_PDB_2019 0x1424a2490
template <>
void BSPathingSolution::IterateOverPathTangentAndAcceleration<FindMinimumTurnRadiusFunctor>(
    FindMinimumTurnRadiusFunctor &arFunctor, float parameter, float distance) {
  const BSPathingSolution &path = *this;
  float &minimumRadius = arFunctor.fMinimumRadius;
  float maxStep = 1.0f / iFindMaxSpeedMinIterationCountSC_uValue_str;
  float minStep = fFindMaxSpeedMinParamIncrementPercentSC_uValue_str * maxStep;
  float step = 1.0f / iFindMaxSpeedMinIterationCountSC_uValue_str;
  float sampled = step;
  PathVector end;
  const bool hasPoints = path.length() > 0;
  bool found = hasPoints;
  if (hasPoints) {
    PathVector origin;
    path.ComputeLocationFromParameter(parameter, origin);
    found = path.FindPointOnPathImpl(&origin, parameter, distance, true, sampled, end,
                               1.0f);
  }
  if (found) {
    float value = (sampled - parameter) * maxStep;
    step = value < maxStep ? value : maxStep;
  } else if (hasPoints) {
    step = sampled;
  }
  if (hasPoints && step > maxStep)
    step = maxStep;
  else if (step < minStep)
    step = minStep;
  float current = parameter;
  PathVector position;
  path.ComputeLocationFromParameter(current, position);
  bool finished = false;
  float travelled = 0;
  while (travelled <= distance && !finished) {
    PathVector first(NiPoint3::ZERO), second(NiPoint3::ZERO);
    path.FindTangentAndAccelerationOnPath(current, first, second);
    float radius = curvatureRadius(first, second);
    if (radius < minimumRadius)
      minimumRadius = radius;

    float next = current + step;
    unsigned index = static_cast<unsigned>(next);
    unsigned oldIndex = static_cast<unsigned>(current);
    if (oldIndex + 1 == index) {
      NiPoint3 point = path.positionAt(index);
      PathVector knot(point);
      travelled += distanceBetween(position, knot);
      position.x = point.x;
      position.y = point.y;
      position.z = point.z;
      current = static_cast<float>(index);
      path.FindTangentAndAccelerationOnPath(current, first, second);
      radius = curvatureRadius(first, second);
      if (radius < minimumRadius)
        minimumRadius = radius;
    }
    finished = next > static_cast<float>(path.length() - 1);
    if (!finished) {
      path.ComputeLocationFromParameter(next, end);
      travelled += distanceBetween(position, end);
      position = static_cast<__m128>(end);
      current = next;
    }
  }
}
}   // namespace ns_BSPathingSolution_IterateOverPathTangentAndAcceleration
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
