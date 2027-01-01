// Functions of gamebryo/corelibs/nicollision/NiDistSegSeg in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bff550  gamebryo/corelibs/nicollision/NiDistSegSeg.cpp:24
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    float dot(const NiPoint3 &rhs) const {
        const float xProduct = x * rhs.x;
        return xProduct + y * rhs.y + z * rhs.z;
    }

    NiPoint3 cross(const NiPoint3 &rhs) const {
        return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }

    float squared() const {
        const float xSquared = x * x;
        const float ySquared = y * y;
        return xSquared + ySquared + z * z;
    }
};

struct Segment {
    NiPoint3 m_kOrigin, m_kDirection;
};

float NiSqrDistance_Compute_NiSegment(const Segment &kSeg0, const Segment &kSeg1, float &fSeg0Param, float &fSeg1Param) {
    NiPoint3 offset = kSeg0.m_kOrigin;
    offset.x -= kSeg1.m_kOrigin.x;
    offset.y -= kSeg1.m_kOrigin.y;
    offset.z -= kSeg1.m_kOrigin.z;

    // Coefficients of the squared distance between points at parameters s and t.
    const float fA = kSeg0.m_kDirection.squared();
    const float a01 = -kSeg0.m_kDirection.dot(kSeg1.m_kDirection);
    const float fC = kSeg1.m_kDirection.squared();
    const float b0 = offset.dot(kSeg0.m_kDirection);
    const float b1 = -offset.dot(kSeg1.m_kDirection);
    const float fF = offset.squared();
    const float fDet = fabsf(fA * fC - a01 * a01);

    // Nonparallel segments have a unique minimum before clamping to the endpoints.
    if (kSeg0.m_kDirection.cross(kSeg1.m_kDirection).squared() > 1e-6f) {
        fSeg0Param = a01 * b1 - fC * b0;
        fSeg1Param = a01 * b0 - fA * b1;
        if (fSeg0Param >= 0.0f) {
            if (fSeg0Param <= fDet) {
                if (fSeg1Param >= 0.0f) {
                    if (fSeg1Param <= fDet) {
                        const float fInvDet = 1.0f / fDet;
                        fSeg0Param *= fInvDet;
                        fSeg1Param *= fInvDet;
                        return fabsf(fSeg0Param * (fA * fSeg0Param + a01 * fSeg1Param + 2.0f * b0) +
                                     fSeg1Param * (a01 * fSeg0Param + fC * fSeg1Param + 2.0f * b1) + fF);
                    }
                    fSeg1Param = 1.0f;
                    const float tmp = a01 + b0;
                    if (tmp >= 0.0f) {
                        fSeg0Param = 0.0f;
                        return fabsf(fC + 2.0f * b1 + fF);
                    } else if (-tmp >= fA) {
                        fSeg0Param = 1.0f;
                        return fabsf(fA + fC + fF + 2.0f * (tmp + b1));
                    }
                    fSeg0Param = -tmp / fA;
                    return fabsf(fSeg0Param * tmp + fC + 2.0f * b1 + fF);
                } else {
                    fSeg1Param = 0.0f;
                    if (b0 >= 0.0f) {
                        fSeg0Param = 0.0f;
                        return fabsf(fF);
                    } else if (-b0 >= fA) {
                        fSeg0Param = 1.0f;
                        return fabsf(fA + 2.0f * b0 + fF);
                    }
                    fSeg0Param = -b0 / fA;
                    return fabsf(b0 * fSeg0Param + fF);
                }
            } else if (fSeg1Param >= 0.0f) {
                if (fSeg1Param <= fDet) {
                    fSeg0Param = 1.0f;
                    const float tmp = a01 + b1;
                    if (tmp >= 0.0f) {
                        fSeg1Param = 0.0f;
                        return fabsf(fA + 2.0f * b0 + fF);
                    } else if (-tmp >= fC) {
                        fSeg1Param = 1.0f;
                        return fabsf(fA + fC + fF + 2.0f * (tmp + b0));
                    }
                    fSeg1Param = -tmp / fC;
                    return fabsf(fSeg1Param * tmp + fA + 2.0f * b0 + fF);
                } else {
                    float tmp = a01 + b0;
                    if (-tmp <= fA) {
                        fSeg1Param = 1.0f;
                        if (tmp >= 0.0f) {
                            fSeg0Param = 0.0f;
                            return fabsf(fC + 2.0f * b1 + fF);
                        }
                        fSeg0Param = -tmp / fA;
                        return fabsf(fSeg0Param * tmp + fC + 2.0f * b1 + fF);
                    } else {
                        fSeg0Param = 1.0f;
                        tmp = a01 + b1;
                        if (-tmp >= fC) {
                            fSeg1Param = 1.0f;
                            return fabsf(fA + fC + fF + 2.0f * (tmp + b0));
                        } else if (tmp > 0.0f) {
                            fSeg1Param = 0.0f;
                            return fabsf(fA + 2.0f * b0 + fF);
                        }
                        fSeg1Param = -tmp / fC;
                        return fabsf(fSeg1Param * tmp + fA + 2.0f * b0 + fF);
                    }
                }
            } else if (-b0 < fA) {
                fSeg1Param = 0.0f;
                if (b0 >= 0.0f) {
                    fSeg0Param = 0.0f;
                    return fabsf(fF);
                }
                fSeg0Param = -b0 / fA;
                return fabsf(b0 * fSeg0Param + fF);
            } else {
                fSeg0Param = 1.0f;
                const float tmp = a01 + b1;
                if (tmp >= 0.0f) {
                    fSeg1Param = 0.0f;
                    return fabsf(fA + 2.0f * b0 + fF);
                } else if (-tmp >= fC) {
                    fSeg1Param = 1.0f;
                    return fabsf(fA + fC + fF + 2.0f * (tmp + b0));
                }
                fSeg1Param = -tmp / fC;
                return fabsf(fSeg1Param * tmp + fA + 2.0f * b0 + fF);
            }
        } else if (fSeg1Param >= 0.0f) {
            if (fSeg1Param <= fDet) {
                fSeg0Param = 0.0f;
                if (b1 >= 0.0f) {
                    fSeg1Param = 0.0f;
                    return fabsf(fF);
                } else if (-b1 >= fC) {
                    fSeg1Param = 1.0f;
                    return fabsf(fC + 2.0f * b1 + fF);
                }
                fSeg1Param = -b1 / fC;
                return fabsf(b1 * fSeg1Param + fF);
            } else {
                const float tmp = a01 + b0;
                if (tmp < 0.0f) {
                    fSeg1Param = 1.0f;
                    if (-tmp >= fA) {
                        fSeg0Param = 1.0f;
                        return fabsf(fA + fC + fF + 2.0f * (tmp + b1));
                    }
                    fSeg0Param = -tmp / fA;
                    return fabsf(fSeg0Param * tmp + fC + 2.0f * b1 + fF);
                } else {
                    fSeg0Param = 0.0f;
                    if (fC + b1 <= 0.0f) {
                        fSeg1Param = 1.0f;
                        return fabsf(fC + 2.0f * b1 + fF);
                    } else if (b1 >= 0.0f) {
                        fSeg1Param = 0.0f;
                        return fabsf(fF);
                    }
                    fSeg1Param = -b1 / fC;
                    return fabsf(b1 * fSeg1Param + fF);
                }
            }
        } else if (b0 < 0.0f) {
            fSeg1Param = 0.0f;
            if (-b0 >= fA) {
                fSeg0Param = 1.0f;
                return fabsf(fA + 2.0f * b0 + fF);
            }
            fSeg0Param = -b0 / fA;
            return fabsf(b0 * fSeg0Param + fF);
        } else {
            fSeg0Param = 0.0f;
            if (b1 >= 0.0f) {
                fSeg1Param = 0.0f;
                return fabsf(fF);
            } else if (-b1 >= fC) {
                fSeg1Param = 1.0f;
                return fabsf(fC + 2.0f * b1 + fF);
            }
            fSeg1Param = -b1 / fC;
            return fabsf(b1 * fSeg1Param + fF);
        }
    } else if (a01 > 0.0f) {
        if (b0 >= 0.0f) {
            fSeg0Param = 0.0f;
            fSeg1Param = 0.0f;
            return fabsf(fF);
        } else if (-b0 <= fA) {
            fSeg0Param = -b0 / fA;
            fSeg1Param = 0.0f;
            return fabsf(b0 * fSeg0Param + fF);
        }
        fSeg0Param = 1.0f;
        const float tmp = fA + b0;
        if (-tmp >= a01) {
            fSeg1Param = 1.0f;
            return fabsf(fA + fC + fF + 2.0f * (a01 + b0 + b1));
        }
        fSeg1Param = -tmp / a01;
        return fabsf(fA + 2.0f * b0 + fF + fSeg1Param * (fC * fSeg1Param + 2.0f * (a01 + b1)));
    } else if (-b0 >= fA) {
        fSeg0Param = 1.0f;
        fSeg1Param = 0.0f;
        return fabsf(fA + 2.0f * b0 + fF);
    } else if (b0 <= 0.0f) {
        fSeg0Param = -b0 / fA;
        fSeg1Param = 0.0f;
        return fabsf(b0 * fSeg0Param + fF);
    }
    fSeg0Param = 0.0f;
    if (b0 >= -a01) {
        fSeg1Param = 1.0f;
        return fabsf(fC + 2.0f * b1 + fF);
    }
    fSeg1Param = -b0 / a01;
    return fabsf(fSeg1Param * (fC * fSeg1Param + 2.0f * b1) + fF);
}
