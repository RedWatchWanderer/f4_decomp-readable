#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

namespace CombatMathUtilities {
// src: PC_PDB_2019 (class, members)
class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Vector(arEnd - arStart), fSquaredLength(Vector.Dot(Vector)) {}
  NiPoint3 Start;
  NiPoint3 Vector;
  float fSquaredLength;
};
// src: PC_PDB_2019 (class, members)
class Parallelogram {
public:
  LineSegment Segment;
  NiPoint3 Vector;
};

inline float Clamp(float x, float lo, float hi) {
  if (x > hi)
    return hi;
  if (x < lo)
    return lo;
  return x;
}
// src: PC_PDB_2019 0x1408c5f50
// @f4-second-body 0x1408c5f50
float CalculateDistanceSquared(const LineSegment &arSegment1, const LineSegment &arSegment2) {
  float fDirectionsDot = arSegment1.Vector.Dot(arSegment2.Vector);
  NiPoint3 kOffset = arSegment1.Start - arSegment2.Start;
  float fDenominator =
      arSegment1.fSquaredLength * arSegment2.fSquaredLength - fDirectionsDot * fDirectionsDot;
  float fOffset1 = arSegment1.Vector.Dot(kOffset);
  float fOffset2 = arSegment2.Vector.Dot(kOffset);
  float fS = 0.0f;
  if (fDenominator > 0.0001f) {
    fS = Clamp((fDirectionsDot * fOffset2 - fOffset1 * arSegment2.fSquaredLength) / fDenominator, 0.0f, 1.0f);
  }
  float fT = fDirectionsDot * fS + fOffset2;
  if (fT < 0.0f) {
    fT = 0.0f;
    fS = Clamp(-(fOffset1 / arSegment1.fSquaredLength), 0.0f, 1.0f);
  } else if (fT > arSegment2.fSquaredLength) {
    fT = 1.0f;
    fS = Clamp((fDirectionsDot - fOffset1) / arSegment1.fSquaredLength, 0.0f, 1.0f);
  } else
    fT = fT / arSegment2.fSquaredLength;
  NiPoint3 kFirst = (arSegment1.Start + arSegment1.Vector * fS);
  NiPoint3 kSecond = (arSegment2.Start + arSegment2.Vector * fT);
  NiPoint3 kDifference = kFirst - kSecond;
  return kDifference.Dot(kDifference);
}

// src: PC_PDB_2019 0x1408c61b0
float CalculateDistanceSquared(const Parallelogram &arParallelogram, const LineSegment &arSegment) {
  float fdistanceSquared = FLT_MAX;
  if (arParallelogram.Vector.Dot(arParallelogram.Vector) < 0.0001f)
    fdistanceSquared = CalculateDistanceSquared(arParallelogram.Segment, arSegment);
  else {
    NiPoint3 baseVector = arSegment.Start - arParallelogram.Segment.Start;
    NiPoint3 sweptNormal = arParallelogram.Segment.Vector.UnitCross(arParallelogram.Vector);
    NiPoint3 kDirection = sweptNormal; // Q14: copy the plane normal for the first edge projection.
    NiPoint3 edgeNormal0 = kDirection.UnitCross(arParallelogram.Segment.Vector);
    NiPoint3 edgeNormal1 = arParallelogram.Vector.UnitCross(sweptNormal);
    float fedgeNormal0Edge1Dot = arParallelogram.Vector.Dot(edgeNormal0);
    float fedgeNormal1Edge0Dot = arParallelogram.Segment.Vector.Dot(edgeNormal1);
    float fnormalVectorDot = arSegment.Vector.Dot(sweptNormal);
    float fStartNormal = baseVector.Dot(sweptNormal);

    if (fabsf(fnormalVectorDot) > 0.0001f) {
      float fT = -(fStartNormal / fnormalVectorDot);
      if (fT >= 0.0f && fT <= 1.0f) {
        NiPoint3 baseVectorOffset = baseVector + arSegment.Vector * fT;
        float fedgeNormal0Dot = baseVectorOffset.Dot(edgeNormal0);
        if (fedgeNormal0Dot >= 0.0f && fedgeNormal0Dot <= fedgeNormal0Edge1Dot) {
          float fV = baseVectorOffset.Dot(edgeNormal1);
          if (fV >= 0.0f && fV <= fedgeNormal1Edge0Dot)
            return 0.0f;
        }
      }
    }

    NiPoint3 baseVectorVector = baseVector + arSegment.Vector;
    float fedgeNormal0Dot0 = baseVector.Dot(edgeNormal0);
    float fU1 = baseVectorVector.Dot(edgeNormal0);
    float fedgeNormal1Dot0 = baseVector.Dot(edgeNormal1);
    float fedgeNormal1Dot1 = baseVectorVector.Dot(edgeNormal1);
    // Q14: the upper bounds are spelled extent >= value, to keep the upper bound as the left operand
    bool bpoint1Inside = fedgeNormal0Dot0 >= 0.0f && fedgeNormal1Dot0 >= 0.0f && fedgeNormal0Edge1Dot >= fedgeNormal0Dot0 && fedgeNormal1Edge0Dot >= fedgeNormal1Dot0;
    bool bpoint2Inside = fU1 >= 0.0f && fedgeNormal1Dot1 >= 0.0f && fedgeNormal0Edge1Dot >= fU1 && fedgeNormal1Edge0Dot >= fedgeNormal1Dot1;
    float fEndNormal = baseVectorVector.Dot(sweptNormal);

    if (bpoint1Inside && bpoint2Inside)
      fdistanceSquared =
          fabsf(fStartNormal) < fabsf(fEndNormal) ? fStartNormal * fStartNormal : fEndNormal * fEndNormal;
    else {
      if (bpoint1Inside)
        fdistanceSquared = fStartNormal * fStartNormal;
      else if (bpoint2Inside)
        fdistanceSquared = fEndNormal * fEndNormal;

      if (fedgeNormal0Dot0 < 0.0001f || fU1 < 0.0001f) {
        float ftemp = CalculateDistanceSquared(arParallelogram.Segment, arSegment);
        if (ftemp < fdistanceSquared)
          fdistanceSquared = ftemp;
      }
      if (fedgeNormal1Dot0 < 0.0001f || fedgeNormal1Dot1 < 0.0001f) {
        LineSegment tempSegment(arParallelogram.Segment.Start,
                                arParallelogram.Segment.Start + arParallelogram.Vector);
        float ftemp = CalculateDistanceSquared(tempSegment, arSegment);
        if (ftemp < fdistanceSquared)
          fdistanceSquared = ftemp;
      }
      if (fedgeNormal0Edge1Dot - fedgeNormal0Dot0 < 0.0001f || fedgeNormal0Edge1Dot - fU1 < 0.0001f) {
        LineSegment tempSegment(arParallelogram.Segment.Start + arParallelogram.Vector,
                                arParallelogram.Segment.Start + arParallelogram.Segment.Vector +
                                    arParallelogram.Vector);
        float ftemp = CalculateDistanceSquared(tempSegment, arSegment);
        if (ftemp < fdistanceSquared)
          fdistanceSquared = ftemp;
      }
      if (fedgeNormal1Edge0Dot - fedgeNormal1Dot0 < 0.0001f || fedgeNormal1Edge0Dot - fedgeNormal1Dot1 < 0.0001f) {
        LineSegment tempSegment(arParallelogram.Segment.Start + arParallelogram.Segment.Vector,
                                arParallelogram.Segment.Start + arParallelogram.Segment.Vector +
                                    arParallelogram.Vector);
        float ftemp = CalculateDistanceSquared(tempSegment, arSegment);
        if (ftemp < fdistanceSquared)
          fdistanceSquared = ftemp;
      }
    }
  }
  return fdistanceSquared;
}
} // namespace CombatMathUtilities
