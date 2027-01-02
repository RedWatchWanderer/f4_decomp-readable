// Functions of gamebryo/corelibs/nimain/NiMatrix3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141b90110  gamebryo/corelibs/nimain/NiMatrix3.cpp:300
struct BasisMatrix {
    float m_pEntry[3][4];
};

BasisMatrix* NiMatrix3_Congruence(const BasisMatrix* matrix, BasisMatrix* result, const BasisMatrix* basis)
{
    BasisMatrix product;
    for (unsigned column = 0; column < 3; ++column) {
        for (unsigned row = 0; row < 3; ++row) {
            product.m_pEntry[row][column] = 0.0f;
            for (unsigned k = 0; k < 3; ++k)
                product.m_pEntry[row][column] += matrix->m_pEntry[row][k] * basis->m_pEntry[k][column];
        }
    }

    for (unsigned column = 0; column < 3; ++column) {
        for (unsigned row = 0; row < 3; ++row) {
            result->m_pEntry[row][column] = 0.0f;
            for (unsigned k = 0; k < 3; ++k)
                result->m_pEntry[row][column] += product.m_pEntry[k][column] * basis->m_pEntry[k][row];
        }
    }
    return result;
}

// @f4 0x141b906a0  gamebryo/corelibs/nimain/NiMatrix3.cpp:828
namespace ns_NiMatrix3_ToEulerAnglesXYZ {
// src: PC_PDB_2019 (NiMath)
float NiFastATan2(float fY, float fX);

// NI_HALF_PI (Gamebryo NiMath constant)
extern const float NI_HALF_PI_NiMatrix3;

// src: Gamebryo NiMath (NiASin: clamps the argument to [-1, 1])
inline float NiASin(float fValue, float fHalfPi)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return asinf(fValue);
        else
            return fHalfPi;
    }
    else
    {
        return -fHalfPi;
    }
}

// src: PC_PDB_2019 (NiMatrix3)
class NiMatrix3
{
public:
    bool ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle, float& rfZAngle) const;

    float m_pEntry[3][4];   // rows padded to 16 bytes
};

// src: PC_PDB_2019 0x141b906a0
// Splits the rotation into X, Y and Z Euler angles; false when the solution is not unique (gimbal lock).
bool NiMatrix3::ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle, float& rfZAngle) const
{
    const float fHalfPi = NI_HALF_PI_NiMatrix3;
    rfYAngle = -NiASin(m_pEntry[2][0], fHalfPi);
    if (rfYAngle < fHalfPi)
    {
        if (rfYAngle > -fHalfPi)
        {
            rfXAngle = -NiFastATan2(-m_pEntry[2][1], m_pEntry[2][2]);
            rfZAngle = -NiFastATan2(-m_pEntry[1][0], m_pEntry[0][0]);
            return true;
        }
        else
        {
            // Not a unique solution.
            float fRmY = NiFastATan2(m_pEntry[0][1], m_pEntry[1][1]);
            rfZAngle = 0.0f;
            rfXAngle = fRmY - rfZAngle;
            return false;
        }
    }
    else
    {
        float fRpY = NiFastATan2(m_pEntry[0][1], m_pEntry[1][1]);
        rfZAngle = 0.0f;
        rfXAngle = rfZAngle - fRpY;
        return false;
    }
}
}   // namespace ns_NiMatrix3_ToEulerAnglesXYZ

// @f4 0x141b907b0  gamebryo/corelibs/nimain/NiMatrix3.cpp:859
namespace ns_NiMatrix3_ToEulerAnglesXZY {
// src: PC_PDB_2019 0x141b907b0

extern const float NI_HALF_PI_NiMatrix3;

float NiFastATan2(float fA, float fB);

class NiMatrix3 {
public:
    float m_pEntry[3][4];

    bool ToEulerAnglesXZY(float& rfXAngle, float& rfZAngle,
        float& rfYAngle) const;
};

bool NiMatrix3::ToEulerAnglesXZY(float& rfXAngle, float& rfZAngle,
    float& rfYAngle) const
{
    float fHalfPi = NI_HALF_PI_NiMatrix3;

    float fSinZ = m_pEntry[1][0];
    float fZ;
    if (fSinZ > -1.0f) {
        if (fSinZ < 1.0f) {
            fZ = asinf(fSinZ);
        } else {
            fZ = fHalfPi;
        }
    } else {
        fZ = -fHalfPi;
    }

    rfZAngle = fZ;
    float fX;
    if (fZ < fHalfPi) {
        if (fZ > -fHalfPi) {
            rfXAngle = -NiFastATan2(m_pEntry[1][2], m_pEntry[1][1]);
            rfYAngle = -NiFastATan2(m_pEntry[2][0], m_pEntry[0][0]);
            return true;
        }
        float fB = m_pEntry[2][2];
        float fA = -m_pEntry[0][2];
        fX = NiFastATan2(fA, fB);
    } else {
        float fB = m_pEntry[2][2];
        float fA = -m_pEntry[0][2];
        fX = -NiFastATan2(fA, fB);
    }
    rfYAngle = 0.0f;
    rfXAngle = fX;
    return false;
}
}   // namespace ns_NiMatrix3_ToEulerAnglesXZY

// @f4 0x141b908b0  gamebryo/corelibs/nimain/NiMatrix3.cpp:890
namespace ns_NiMatrix3_ToEulerAnglesYXZ {
// src: PC_PDB_2019 0x141b908b0

// NI_HALF_PI
extern float NI_HALF_PI_NiMatrix3;

float NiFastATan2(float fY, float fX);

inline float NiASin(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return asinf(fValue);
        else
            return NI_HALF_PI_NiMatrix3;
    }
    else
    {
        return -NI_HALF_PI_NiMatrix3;
    }
}

class NiMatrix3
{
public:
    bool ToEulerAnglesYXZ(float& rfYAngle, float& rfXAngle, float& rfZAngle) const;

    float m_pEntry[3][4];
};

bool NiMatrix3::ToEulerAnglesYXZ(float& rfYAngle, float& rfXAngle, float& rfZAngle) const
{
    float fHalfPi = NI_HALF_PI_NiMatrix3;
    rfXAngle = NiASin(m_pEntry[2][1]);
    if (rfXAngle < fHalfPi)
    {
        if (rfXAngle > -fHalfPi)
        {
            rfYAngle = -NiFastATan2(m_pEntry[2][0], m_pEntry[2][2]);
            rfZAngle = -NiFastATan2(m_pEntry[0][1], m_pEntry[1][1]);
            return true;
        }
        else
        {
            float fRmY = NiFastATan2(-m_pEntry[1][0], m_pEntry[0][0]);
            rfZAngle = 0.0f;
            rfYAngle = fRmY;
            return false;
        }
    }
    else
    {
        float fRpY = NiFastATan2(-m_pEntry[1][0], m_pEntry[0][0]);
        rfZAngle = 0.0f;
        rfYAngle = -fRpY;
        return false;
    }
}
}   // namespace ns_NiMatrix3_ToEulerAnglesYXZ

// @f4 0x141b909b0  gamebryo/corelibs/nimain/NiMatrix3.cpp:921
namespace ns_NiMatrix3_ToEulerAnglesYZX {
struct NiMatrix3
{
	float m00, m01, m02, pad03;
	float m10, m11, m12, pad13;
	float m20, m21, m22, pad23;
    bool ToEulerAnglesYZX(float* a, float* b, float* c) const;
};

extern float NI_HALF_PI_NiMatrix3;		// half pi

float NiFastATan2_float(float y, float x);

static inline float ClampedASin(float value, float halfPi)
{
	if (value > -1.0f)
	{
		if (value < 1.0f)
			return asinf(value);
		return halfPi;
	}
	return -halfPi;
}

bool NiMatrix3::ToEulerAnglesYZX(float* rfYAngle, float* rfZAngle, float* rfXAngle) const
{
	float halfPi = NI_HALF_PI_NiMatrix3;
	float y = -ClampedASin(m01, halfPi);
	*rfZAngle = y;
	if (!(y >= halfPi))
	{
		if (y > -halfPi)
		{
			*rfYAngle = -NiFastATan2_float(-m02, m00);
			*rfXAngle = -NiFastATan2_float(-m21, m11);
			return true;
		}
		float r = NiFastATan2_float(m12, m22);
		*rfXAngle = 0;
		*rfYAngle = r;
		return false;
	}
	float r = -NiFastATan2_float(m12, m22);
	*rfXAngle = 0;
	*rfYAngle = r;
	return false;
}
}   // namespace ns_NiMatrix3_ToEulerAnglesYZX

// @f4 0x141b90ac0  gamebryo/corelibs/nimain/NiMatrix3.cpp:992
namespace ns_NiMatrix3_ToEulerAnglesZYX {
extern float NI_HALF_PI_NiMatrix3;
float NiFastATan2(float y, float x);

struct NiPoint4
{
    float x, y, z, w;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float& rfZAngle, float& rfYAngle, float& rfXAngle) const;

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b90ac0
bool NiMatrix3::ToEulerAnglesZYX(float& rfZAngle, float& rfYAngle, float& rfXAngle) const
{
    const float halfPi = NI_HALF_PI_NiMatrix3;
    float s = m_pEntry[0].z;
    float y;
    if (s > -1.0f) {
        if (s < 1.0f)
            y = asinf(s);
        else
            y = halfPi;
    } else {
        y = -halfPi;
    }
    rfYAngle = y;

    float z;
    if (y < halfPi) {
        if (y > -halfPi) {
            rfZAngle = -NiFastATan2(m_pEntry[0].y, m_pEntry[0].x);
            rfXAngle = -NiFastATan2(m_pEntry[1].z, m_pEntry[2].z);
            return true;
        }
        z = NiFastATan2(-m_pEntry[1].x, m_pEntry[2].x);
    } else {
        z = -NiFastATan2(-m_pEntry[1].x, m_pEntry[2].x);
    }
    rfXAngle = 0.0f;
    rfZAngle = z;
    return false;
}
}   // namespace ns_NiMatrix3_ToEulerAnglesZYX

// @f4 0x141b90cb0  gamebryo/corelibs/nimain/NiMatrix3.cpp:1212
extern const float NI_HALF_PI_NiMatrix3;  // pi/2
extern const float xmm_80000000800000008000000080000000;  // sign bit

class NiMatrix3
{
public:
    bool SlowToEulerAngleZXY(NiPoint3& aOutAngle) const;

    float m00;  // 00
    float m01;  // 04
    float m02;  // 08
    float pad0c;
    float m10;  // 10
    float m11;  // 14
    float m12;  // 18
    float pad1c;
    float m20;  // 20
    float m21;  // 24
    float m22;  // 28
    float pad2c;
};

// src: PC_PDB_2019 0x141b90cb0
bool NiMatrix3::SlowToEulerAngleZXY(NiPoint3& aOutAngle) const
{
    __m128 halfPi = _mm_load_ss(&NI_HALF_PI_NiMatrix3);
    __m128 sign = _mm_load_ss(&xmm_80000000800000008000000080000000);

    float v = m12;
    float x;
    if (v > -1.0f)
    {
        if (v < 1.0f)
            x = asinf(v);
        else
            x = _mm_cvtss_f32(halfPi);
    }
    else
        x = -_mm_cvtss_f32(halfPi);
    x = -x;
    aOutAngle.x = x;

    if (x < _mm_cvtss_f32(halfPi))
    {
        float negHalfPi = -_mm_cvtss_f32(halfPi);
        if (x > negHalfPi)
        {
            aOutAngle.z = -atan2f(-m10, m11);
            aOutAngle.y = -atan2f(-m02, m22);
            return true;
        }
        float a0 = m00;
        float b0 = m20;
        aOutAngle.y = 0.0f;
        aOutAngle.z = atan2f(b0, a0);
        return false;
    }
    float a1 = m00;
    float b1 = m20;
    aOutAngle.y = 0.0f;
    aOutAngle.z = -atan2f(b1, a1);
    return false;
}

// @f4 0x141b92d80  gamebryo/corelibs/nimain/NiMatrix3.cpp:550
namespace ns_NiMatrix3_Tridiagonal {
class __declspec(align(16)) NiPoint4
{
public:
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

extern "C" const __m128 DirectX_g_XMIdentityR0;
extern "C" const __m128 DirectX_g_XMIdentityR1;
extern "C" const __m128 DirectX_g_XMIdentityR2;

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

protected:
    bool Tridiagonal(float* const afDiag, float* const afSubd);
};

// src: PC_PDB_2019 0x141b92d80
bool NiMatrix3::Tridiagonal(float* const afDiag, float* const afSubd)
{
    // Householder reduction T = Q^t M Q
    float fM00 = m_pEntry[0].x;
    float fM01 = m_pEntry[1].x;
    float fM02 = m_pEntry[2].x;
    float fM11 = m_pEntry[1].y;
    float fM12 = m_pEntry[2].y;
    float fM22 = m_pEntry[2].z;

    afDiag[0] = fM00;
    if (fabsf(fM02) >= 1e-8f)
    {
        afSubd[0] = sqrtf(fM01 * fM01 + fM02 * fM02);
        float fInvLength = 1.0f / afSubd[0];
        fM01 *= fInvLength;
        fM02 *= fInvLength;
        float fTmp = 2.0f * fM01 * fM12 + fM02 * (fM22 - fM11);
        afDiag[1] = fM11 + fM02 * fTmp;
        afDiag[2] = fM22 - fM02 * fTmp;
        afSubd[1] = fM12 - fM01 * fTmp;

        m_pEntry[0].Set(1.0f, 0.0f, 0.0f, 0.0f);
        m_pEntry[1].Set(0.0f, fM01, fM02, 0.0f);
        m_pEntry[2].Set(0.0f, fM02, -fM01, 0.0f);
        return true;
    }

    afDiag[1] = fM11;
    afDiag[2] = fM22;
    afSubd[0] = fM01;
    afSubd[1] = fM12;
    // identity rows, loaded together as in the SIMD identity setter
    __m128 row0 = DirectX_g_XMIdentityR0;
    __m128 row1 = DirectX_g_XMIdentityR1;
    __m128 row2 = DirectX_g_XMIdentityR2;
    _mm_store_ps(&m_pEntry[0].x, row0);
    _mm_store_ps(&m_pEntry[1].x, row1);
    _mm_store_ps(&m_pEntry[2].x, row2);
    return false;
}
}   // namespace ns_NiMatrix3_Tridiagonal

// @f4 0x141b92ed0  gamebryo/corelibs/nimain/NiMatrix3.cpp:596
bool NiMatrix3_QLAlgorithm(float basis[][4], float afDiag[3], float afSubd[2]) {
    for (int i = 0; i < 32; ++i) {
        float fCos, fSin, previous, fSum;
        // A negligible subdiagonal leaves at most one two-dimensional block.
        fSum = fabsf(afDiag[0]) + fabsf(afDiag[1]);
        if (fabsf(afSubd[0]) + fSum == fSum) {
            afSubd[0] = 0.0f;
            fSum = fabsf(afDiag[1]) + fabsf(afDiag[2]);
            if (fabsf(afSubd[1]) + fSum != fSum) {
                float delta = afDiag[1] - afDiag[2];
                fSum = afDiag[1] + afDiag[2];
                float root = sqrtf(delta * delta + 4.0f * afSubd[1] * afSubd[1]);
                float lower = 0.5f * (fSum - root);
                float upper = 0.5f * (fSum + root);

                if (delta >= 0.0f) {
                    fCos = afSubd[1];
                    fSin = afDiag[1] - lower;
                } else {
                    fCos = afDiag[2] - lower;
                    fSin = afSubd[1];
                }
                float inverseLength = 1.0f / sqrtf(fCos * fCos + fSin * fSin);
                fCos *= inverseLength;
                fSin *= inverseLength;

                for (int axis = 0; axis < 3; ++axis) {
                    previous = basis[2][axis];
                    basis[2][axis] = fSin * basis[1][axis] + fCos * previous;
                    basis[1][axis] = fCos * basis[1][axis] - fSin * previous;
                }

                afDiag[1] = lower;
                afDiag[2] = upper;
            }
            afSubd[1] = 0.0f;
            return true;
        }
        fSum = fabsf(afDiag[1]) + fabsf(afDiag[2]);
        if (fabsf(afSubd[1]) + fSum == fSum) {
            afSubd[1] = 0.0f;
            fSum = fabsf(afDiag[0]) + fabsf(afDiag[1]);
            if (fabsf(afSubd[0]) + fSum != fSum) {
                float delta = afDiag[0] - afDiag[1];
                fSum = afDiag[0] + afDiag[1];
                float root = sqrtf(delta * delta + 4.0f * afSubd[0] * afSubd[0]);
                float lower = 0.5f * (fSum - root);
                float upper = 0.5f * (fSum + root);

                if (delta >= 0.0f) {
                    fCos = afSubd[0];
                    fSin = afDiag[0] - lower;
                } else {
                    fCos = afDiag[1] - lower;
                    fSin = afSubd[0];
                }
                float inverseLength = 1.0f / sqrtf(fCos * fCos + fSin * fSin);
                fCos *= inverseLength;
                fSin *= inverseLength;

                for (int axis = 0; axis < 3; ++axis) {
                    previous = basis[1][axis];
                    basis[1][axis] = fSin * basis[0][axis] + fCos * previous;
                    basis[0][axis] = fCos * basis[0][axis] - fSin * previous;
                }

                afDiag[0] = lower;
                afDiag[1] = upper;
            }
            afSubd[0] = 0.0f;
            return true;
        }
        // Apply the implicit shift, then accumulate both rotations in the basis.
        float ratio = (afDiag[1] - afDiag[0]) / (2.0f * afSubd[0]);
        float rootLength = sqrtf(1.0f + ratio * ratio);
        float fB = afSubd[1];
        float fA = afDiag[2] - afDiag[0];
        if (ratio >= 0.0f)
            fA += afSubd[0] / (ratio + rootLength);
        else
            fA += afSubd[0] / (ratio - rootLength);

        if (fabsf(fB) >= fabsf(fA)) {
            fCos = fA / fB;
            fSin = 1.0f / sqrtf(1.0f + fCos * fCos);
            fCos *= fSin;
        } else {
            fSin = fB / fA;
            fCos = 1.0f / sqrtf(1.0f + fSin * fSin);
            fSin *= fCos;
        }

        for (int axis = 0; axis < 3; ++axis) {
            previous = basis[2][axis];
            basis[2][axis] = fSin * basis[1][axis] + fCos * previous;
            basis[1][axis] = fCos * basis[1][axis] - fSin * previous;
        }

        float fTmp0 = (afDiag[1] - afDiag[2]) * fSin + 2.0f * afSubd[1] * fCos;
        float fTmp1 = fCos * afSubd[0];
        fB = fSin * afSubd[0];
        fA = fCos * fTmp0 - afSubd[1];
        fTmp0 *= fSin;
        if (fabsf(fB) >= fabsf(fA)) {
            ratio = fA / fB;
            rootLength = sqrtf(1.0f + ratio * ratio);
            afSubd[1] = fB * rootLength;
            fSin = 1.0f / rootLength;
            fCos = ratio * fSin;
        } else {
            ratio = fB / fA;
            rootLength = sqrtf(1.0f + ratio * ratio);
            afSubd[1] = fA * rootLength;
            fCos = 1.0f / rootLength;
            fSin = ratio * fCos;
        }

        for (int axis = 0; axis < 3; ++axis) {
            previous = basis[1][axis];
            basis[1][axis] = fSin * basis[0][axis] + fCos * previous;
            basis[0][axis] = fCos * basis[0][axis] - fSin * previous;
        }

        float fTmp2 = afDiag[1] - fTmp0;
        afDiag[2] += fTmp0;
        fTmp0 = (afDiag[0] - fTmp2) * fSin + 2.0f * fTmp1 * fCos;
        afSubd[0] = fCos * fTmp0 - fTmp1;
        fTmp0 *= fSin;
        afDiag[1] = fTmp2 + fTmp0;
        afDiag[0] -= fTmp0;
    }
    return false;
}
