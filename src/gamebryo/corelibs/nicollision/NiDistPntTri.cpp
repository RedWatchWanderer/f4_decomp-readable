// Functions of gamebryo/corelibs/nicollision/NiDistPntTri in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/NiSqrDistance.h"

// @f4 0x141c02b40  gamebryo/corelibs/nicollision/NiDistPntTri.cpp:24
struct NiPoint3
{
    float x, y, z;
    float squaredLength() const { return x * x + y * y + z * z; }
    float dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
};

struct NiTrigon
{
    NiPoint3 origin, edge0, edge1;
};

float NiSqrDistance::Compute(const NiPoint3& kPnt, const NiTrigon& kTri, float& fTriParam0, float& fTriParam1)
{
    NiPoint3 offset(kTri.origin);
    offset.x -= kPnt.x;
    offset.y -= kPnt.y;
    offset.z -= kPnt.z;
    const float fA = kTri.edge0.squaredLength();
    const float fB = kTri.edge0.dot(kTri.edge1);
    const float fC = kTri.edge1.squaredLength();
    const float fD = kTri.edge0.dot(offset);
    const float fE = kTri.edge1.dot(offset);
    const float fF = offset.squaredLength();
    const float det = fabsf(fA * fC - fB * fB);
    fTriParam0 = fB * fE - fC * fD;
    fTriParam1 = fB * fD - fA * fE;
    if (fTriParam0 + fTriParam1 <= det) {
        if (fTriParam0 < 0.0f) {
            if (fTriParam1 < 0.0f) {
                if (fD < 0.0f) {
                    fTriParam1 = 0.0f;
                    if (-fD >= fA) {
                        fTriParam0 = 1.0f;
                        return fabsf(fA + 2.0f * fD + fF);
                    } else {
                        fTriParam0 = -fD / fA;
                        return fabsf(fD * fTriParam0 + fF);
                    }
                } else {
                    fTriParam0 = 0.0f;
                    if (fE >= 0.0f) {
                        fTriParam1 = 0.0f;
                        return fabsf(fF);
                    } else if (-fE >= fC) {
                        fTriParam1 = 1.0f;
                        return fabsf(fC + 2.0f * fE + fF);
                    } else {
                        fTriParam1 = -fE / fC;
                        return fabsf(fE * fTriParam1 + fF);
                    }
                }
            } else {
                fTriParam0 = 0.0f;
                if (fE >= 0.0f) {
                    fTriParam1 = 0.0f;
                    return fabsf(fF);
                } else if (-fE >= fC) {
                    fTriParam1 = 1.0f;
                    return fabsf(fC + 2.0f * fE + fF);
                } else {
                    fTriParam1 = -fE / fC;
                    return fabsf(fE * fTriParam1 + fF);
                }
            }
        } else if (fTriParam1 < 0.0f) {
            fTriParam1 = 0.0f;
            if (fD >= 0.0f) {
                fTriParam0 = 0.0f;
                return fabsf(fF);
            } else if (-fD >= fA) {
                fTriParam0 = 1.0f;
                return fabsf(fA + 2.0f * fD + fF);
            } else {
                fTriParam0 = -fD / fA;
                return fabsf(fD * fTriParam0 + fF);
            }
        } else {
            const float fInvDet = 1.0f / det;
            fTriParam0 *= fInvDet;
            fTriParam1 *= fInvDet;
            return fabsf(fTriParam0 * (fA * fTriParam0 + fB * fTriParam1 + 2.0f * fD) + fTriParam1 * (fB * fTriParam0 + fC * fTriParam1 + 2.0f * fE) + fF);
        }
    } else if (fTriParam0 < 0.0f) {
        const float start = fB + fD;
        const float end = fC + fE;
        if (end > start) {
            const float num = end - start;
            const float denom = fA - 2.0f * fB + fC;
            if (num >= denom) {
                fTriParam0 = 1.0f;
                fTriParam1 = 0.0f;
                return fabsf(fA + 2.0f * fD + fF);
            } else {
                fTriParam0 = num / denom;
                fTriParam1 = 1.0f - fTriParam0;
                return fabsf(fC + 2.0f * fE + fF - num * fTriParam0);
            }
        } else {
            fTriParam0 = 0.0f;
            if (end <= 0.0f) {
                fTriParam1 = 1.0f;
                return fabsf(fC + 2.0f * fE + fF);
            } else if (fE >= 0.0f) {
                fTriParam1 = 0.0f;
                return fabsf(fF);
            } else {
                fTriParam1 = -fE / fC;
                return fabsf(fTriParam1 * fE + fF);
            }
        }
    } else if (fTriParam1 < 0.0f) {
        const float start = fB + fE;
        const float end = fA + fD;
        if (end > start) {
            const float num = end - start;
            const float denom = fA - 2.0f * fB + fC;
            if (num >= denom) {
                fTriParam1 = 1.0f;
                fTriParam0 = 0.0f;
                return fabsf(fC + 2.0f * fE + fF);
            } else {
                fTriParam1 = num / denom;
                fTriParam0 = 1.0f - fTriParam1;
                return fabsf(fA + 2.0f * fD + fF - num * fTriParam1);
            }
        } else {
            fTriParam1 = 0.0f;
            if (end <= 0.0f) {
                fTriParam0 = 1.0f;
                return fabsf(fA + 2.0f * fD + fF);
            } else if (fD >= 0.0f) {
                fTriParam0 = 0.0f;
                return fabsf(fF);
            } else {
                fTriParam0 = -fD / fA;
                return fabsf(fTriParam0 * fD + fF);
            }
        }
    } else {
        const float num = (fC + fE) - (fB + fD);
        if (num <= 0.0f) {
            fTriParam0 = 0.0f;
            fTriParam1 = 1.0f;
            return fabsf(fC + 2.0f * fE + fF);
        } else {
            const float denom = fA - 2.0f * fB + fC;
            if (num >= denom) {
                fTriParam0 = 1.0f;
                fTriParam1 = 0.0f;
                return fabsf(fA + 2.0f * fD + fF);
            } else {
                fTriParam0 = num / denom;
                fTriParam1 = 1.0f - fTriParam0;
                return fabsf(fC + 2.0f * fE + fF - num * fTriParam0);
            }
        }
    }
}
