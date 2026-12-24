// Functions of gamebryo/corelibs/nimain/NiMatrix3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <DirectXMath.h>

// @f4 0x141b90bc0
namespace ns_NiMatrix3_SlowToEulerAngleXYZ {
class NiPoint4
{
public:
    float x, y, z, w;
};
extern const float NI_HALF_PI_NiMatrix3;
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    bool SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const;
};

// src: PC_PDB_2019 0x141b90bc0
bool NiMatrix3::SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const
{
    const float halfPi = NI_HALF_PI_NiMatrix3;
    float angle;
    if (m_pEntry[2].x > -1.0f)
    {
        if (!(m_pEntry[2].x >= 1.0f))
            angle = asinf(m_pEntry[2].x);
        else
            angle = halfPi;
    }
    else
        angle = -halfPi;
    aOutAngle.y = -angle;
    if (!(aOutAngle.y > halfPi))
    {
        if (aOutAngle.y >= -halfPi)
        {
            aOutAngle.x = -atan2f(-m_pEntry[2].y, m_pEntry[2].z);
            aOutAngle.z = -atan2f(-m_pEntry[1].x, m_pEntry[0].x);
            return true;
        }
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = atan2f(x, y);
    }
    else
    {
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = -atan2f(x, y);
    }
    return false;
}
}   // namespace ns_NiMatrix3_SlowToEulerAngleXYZ

// @f4 0x141b90da0
namespace ns_NiMatrix3_FromEulerAnglesXYZ {
class NiMatrix3
{
public:
    void FromEulerAnglesXYZ(float x, float y, float z);

private:
    DirectX::XMVECTOR columns[3];
};

// src: PC_PDB_2019 0x141b90da0
void NiMatrix3::FromEulerAnglesXYZ(float x, float y, float z)
{
    using DirectX::XMMATRIX;
    using DirectX::XMVECTOR;

    const XMVECTOR basisX = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
    const XMVECTOR basisY = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
    const XMVECTOR basisZ = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    const XMVECTOR basisW = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);

    float sinX, cosX;
    DirectX::XMScalarSinCos(&sinX, &cosX, -x);
    const XMVECTOR xColY = _mm_shuffle_ps(_mm_set_ss(cosX), _mm_set_ss(sinX), _MM_SHUFFLE(3, 0, 0, 3));
    const XMVECTOR xColZ = _mm_mul_ps(_mm_shuffle_ps(xColY, xColY, _MM_SHUFFLE(3, 1, 2, 0)),
                                     _mm_setr_ps(1.0f, -1.0f, 1.0f, 1.0f));
    XMMATRIX rotationX;
    rotationX.r[0] = basisX;
    rotationX.r[1] = xColY;
    rotationX.r[2] = xColZ;
    rotationX.r[3] = basisW;

    float sinY, cosY;
    DirectX::XMScalarSinCos(&sinY, &cosY, -y);
    const XMVECTOR ySin = _mm_set_ss(sinY);
    const XMVECTOR yCos = _mm_set_ss(cosY);
    const XMVECTOR yColZ = _mm_shuffle_ps(ySin, yCos, _MM_SHUFFLE(3, 0, 3, 0));
    const XMVECTOR yColX = _mm_mul_ps(_mm_shuffle_ps(yColZ, yColZ, _MM_SHUFFLE(3, 0, 1, 2)),
                                     _mm_setr_ps(1.0f, 1.0f, -1.0f, 1.0f));
    XMMATRIX rotationY;
    rotationY.r[2] = yColZ;
    rotationY.r[1] = basisY;
    rotationY.r[0] = yColX;
    rotationY.r[3] = basisW;

    float sinZ, cosZ;
    DirectX::XMScalarSinCos(&sinZ, &cosZ, -z);
    const XMVECTOR zColX = _mm_unpacklo_ps(_mm_set_ss(cosZ), _mm_set_ss(sinZ));
    const XMVECTOR zColY = _mm_mul_ps(_mm_shuffle_ps(zColX, zColX, _MM_SHUFFLE(3, 2, 0, 1)),
                                     _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    XMMATRIX rotationZ;
    rotationZ.r[0] = zColX;
    rotationZ.r[1] = zColY;
    rotationZ.r[2] = basisZ;
    rotationZ.r[3] = basisW;

    // DirectX uses row vectors; the three result rows become this matrix's columns.
    const XMMATRIX rotationYZ = DirectX::XMMatrixMultiply(rotationZ, rotationY);
    const XMMATRIX rotationXYZ = DirectX::XMMatrixMultiply(rotationYZ, rotationX);
    columns[0] = rotationXYZ.r[0];
    columns[1] = rotationXYZ.r[1];
    columns[2] = rotationXYZ.r[2];
}
}   // namespace ns_NiMatrix3_FromEulerAnglesXYZ
