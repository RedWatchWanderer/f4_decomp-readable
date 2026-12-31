// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424a1f60  bspathfinding/BSPathingSpline.h:256
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class SqrLengthFromVerticalSegmentFunctor {
public:
    NiPoint3 top;
    NiPoint3 bottom;

    float operator()(NiPoint3 point) const {
        float sqrDistance;
        if (point.z < bottom.z) {
            NiPoint3 delta = point - bottom;
            sqrDistance = delta.Dot(delta);
        } else if (point.z > top.z) {
            NiPoint3 delta = point - top;
            sqrDistance = delta.Dot(delta);
        } else {
            NiPoint3 delta = point - top;
            sqrDistance = delta.SqrXYLength();
        }
        return sqrDistance;
    }
};

extern const float BSPathingSpline_fPickFirstParameterDistanceMultiplierSC, BSPathingSpline_fCoarseParameterEpsilonMultiplierSC, BSPathingSpline_fFineParameterEpsilonMultiplierSC, BSPathingSpline_fMinParameterEpsilonSC, BSPathingSpline_fMaxParameterEpsilonSC;

class BSPathingSpline {
public:
    NiPoint3 c3, c2, c1, c0, SplineDelta;
    float fOneOverDeltaSqrXYLength;

    void Interpolate(float afParameter, NiPoint3 &arOutPoint);

    template <class Functor>
    bool FindPointOnSpline(Functor &arFunctor, float afStartParameter, float afDistance,
                           bool abForward, float &arfReturnParameter, NiPoint3 &arReturnPoint,
                           float afEpsilon);
};

template <>
// src: PC_PDB_2019 0x1424a1f60
bool BSPathingSpline::FindPointOnSpline<SqrLengthFromVerticalSegmentFunctor>(
    SqrLengthFromVerticalSegmentFunctor &arFunctor, float afStartParameter, float afDistance,
    bool abForward, float &arfReturnParameter, NiPoint3 &arReturnPoint, float afEpsilon) {
    float start = afStartParameter;
    if (start > 1.0f)
        start = 1.0f;
    else if (start < 0.0f)
        start = 0.0f;

    bool bfoundParam = afEpsilon >= afDistance;
    if (bfoundParam) {
        Interpolate(start, arReturnPoint);
        arfReturnParameter = start;
    } else {
        float fgoalDistSqr = afDistance * afDistance;
        float fgoalDistPlusEpsSqr = (afDistance + afEpsilon) * (afDistance + afEpsilon);
        float fgoalDistMinusEpsSqr = (afDistance - afEpsilon) * (afDistance - afEpsilon);
        float finvLowerBoundLength = 1.0f / sqrtf(SplineDelta.Dot(SplineDelta));

        float lo, fcurrentMaxParam, fcurrentParam;
        if (abForward) {
            lo = start;
            fcurrentMaxParam = 1.0f;
            fcurrentParam = finvLowerBoundLength * afDistance * BSPathingSpline_fPickFirstParameterDistanceMultiplierSC + start;
        } else {
            lo = 0.0f;
            fcurrentMaxParam = start;
            fcurrentParam = start - finvLowerBoundLength * afDistance * BSPathingSpline_fPickFirstParameterDistanceMultiplierSC;
        }
        if (fcurrentParam > fcurrentMaxParam)
            fcurrentParam = fcurrentMaxParam;
        else if (fcurrentParam < lo)
            fcurrentParam = lo;

        NiPoint3 minParamLocation, maxParamLocation, sampled;
        NiPoint3 currentLocation;
        Interpolate(fcurrentParam, sampled);
        float sqr = arFunctor(sampled);
        currentLocation.x = sampled.x;
        currentLocation.y = sampled.y;
        currentLocation.z = sampled.z;

        Interpolate(lo, minParamLocation);
        Interpolate(fcurrentMaxParam, maxParamLocation);
        float minSqr = arFunctor(minParamLocation);
        float maxSqr = arFunctor(maxParamLocation);
        float scale = (minSqr - fgoalDistSqr) * (maxSqr - fgoalDistSqr) < 0.0f
                          ? BSPathingSpline_fCoarseParameterEpsilonMultiplierSC : BSPathingSpline_fFineParameterEpsilonMultiplierSC;
        float fparameterEpsilon = finvLowerBoundLength * afEpsilon * scale;
        if (fparameterEpsilon > BSPathingSpline_fMaxParameterEpsilonSC)
            fparameterEpsilon = BSPathingSpline_fMaxParameterEpsilonSC;
        else if (fparameterEpsilon < BSPathingSpline_fMinParameterEpsilonSC)
            fparameterEpsilon = BSPathingSpline_fMinParameterEpsilonSC;

        bool found = false;
        for (;;) {
            if ((sqr < fgoalDistMinusEpsSqr && abForward) || (sqr > fgoalDistPlusEpsSqr && !abForward)) {
                if (fcurrentParam >= 1.0f - fparameterEpsilon)
                    break;
                lo = fcurrentParam;
            } else if ((sqr > fgoalDistPlusEpsSqr && abForward) || (sqr < fgoalDistMinusEpsSqr && !abForward)) {
                if (fcurrentParam <= fparameterEpsilon)
                    break;
                fcurrentMaxParam = fcurrentParam;
            } else {
                found = true;
                break;
            }
            float fnewparam = (fcurrentMaxParam + lo) * 0.5f;
            if (fnewparam == fcurrentParam) {
                found = true;
                break;
            }
            fcurrentParam = fnewparam;
            Interpolate(fcurrentParam, sampled);
            sqr = arFunctor(sampled);
            currentLocation.x = sampled.x;
            currentLocation.y = sampled.y;
            currentLocation.z = sampled.z;
        }

        if (!found) {
            bfoundParam = false;
            if (abForward) {
                arfReturnParameter = 1.0f;
                arReturnPoint = c0 + SplineDelta;
            } else {
                arfReturnParameter = 0.0f;
                arReturnPoint = c0;
            }
        } else {
            bfoundParam = true;
            arfReturnParameter = fcurrentParam;
            arReturnPoint = currentLocation;
        }
    }
    return bfoundParam;
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
