// Functions of gamebryo/corelibs/nimain/NiFrustumPlanes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bab570  gamebryo/corelibs/nimain/NiFrustumPlanes.cpp:25
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3() {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator*(float scale) const
    {
        NiPoint3 product;
        product.x = scale * x;
        product.y = scale * y;
        product.z = scale * z;
        return product;
    }
    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 sum;
        sum.y = y + other.y;
        sum.z = z + other.z;
        sum.x = x + other.x;
        return sum;
    }
};

inline void SetPointOnAxis(NiPoint3& point, const NiPoint3& axis, float distance, const NiPoint3& origin)
{
    point.x = axis.x * distance;
    point.y = axis.y * distance;
    point.z = axis.z * distance;
    point.x += origin.x;
    point.y += origin.y;
    point.z += origin.z;
}

class NiMatrix3 {
public:
    float m_pEntry[3][4];

    void GetCol(unsigned int col, NiPoint3& point) const
    {
        point.x = m_pEntry[col][0];
        point.y = m_pEntry[col][1];
        point.z = m_pEntry[col][2];
    }
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiFrustum {
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiPlane {
public:
    NiPlane(const NiPoint3& normal, const NiPoint3& point);

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes {
public:
    void Set(const NiFrustum& frustum, const NiTransform& world);

private:
    enum Plane { kNear, kFar, kLeft, kRight, kTop, kBottom, kPlaneCount };
    NiPlane m_akCullingPlanes[kPlaneCount];
};

// src: PC_PDB_2019 0x141bab570
void NiFrustumPlanes::Set(const NiFrustum& kFrust, const NiTransform& kXform)
{
    NiPoint3 kPoint;
    const NiPoint3 kLoc = kXform.m_Translate;
    NiPoint3 kDVector, kUVector, kRVector;
    kXform.m_Rotate.GetCol(0, kDVector);
    kXform.m_Rotate.GetCol(1, kUVector);
    kXform.m_Rotate.GetCol(2, kRVector);

    SetPointOnAxis(kPoint, kDVector, kFrust.m_fNear, kLoc);
    m_akCullingPlanes[kNear] = NiPlane(kDVector, kPoint);
    SetPointOnAxis(kPoint, kDVector, kFrust.m_fFar, kLoc);
    m_akCullingPlanes[kFar] = NiPlane(-kDVector, kPoint);
    if (kFrust.m_bOrtho) {
        SetPointOnAxis(kPoint, kRVector, kFrust.m_fLeft, kLoc);
        m_akCullingPlanes[kLeft] = NiPlane(kRVector, kPoint);
        SetPointOnAxis(kPoint, kRVector, kFrust.m_fRight, kLoc);
        m_akCullingPlanes[kRight] = NiPlane(-kRVector, kPoint);
        SetPointOnAxis(kPoint, kUVector, kFrust.m_fTop, kLoc);
        m_akCullingPlanes[kTop] = NiPlane(-kUVector, kPoint);
        SetPointOnAxis(kPoint, kUVector, kFrust.m_fBottom, kLoc);
        m_akCullingPlanes[kBottom] = NiPlane(kUVector, kPoint);
    } else {
        NiPoint3 kNormal;
        float invLength = 1.0f / sqrtf(kFrust.m_fLeft * kFrust.m_fLeft + 1.0f);
        float fC0 = kFrust.m_fLeft * invLength;
        const NiPoint3 leftSide = kRVector * invLength;
        SetPointOnAxis(kNormal, kDVector, -fC0, leftSide);
        m_akCullingPlanes[kLeft] = NiPlane(kNormal, kLoc);

        invLength = 1.0f / sqrtf(kFrust.m_fRight * kFrust.m_fRight + 1.0f);
        fC0 = kFrust.m_fRight * invLength;
        const NiPoint3 rightSide = kRVector * -invLength;
        SetPointOnAxis(kNormal, kDVector, fC0, rightSide);
        m_akCullingPlanes[kRight] = NiPlane(kNormal, kLoc);

        invLength = 1.0f / sqrtf(kFrust.m_fTop * kFrust.m_fTop + 1.0f);
        fC0 = kFrust.m_fTop * invLength;
        const NiPoint3 topSide = kUVector * -invLength;
        SetPointOnAxis(kNormal, kDVector, fC0, topSide);
        m_akCullingPlanes[kTop] = NiPlane(kNormal, kLoc);

        invLength = 1.0f / sqrtf(kFrust.m_fBottom * kFrust.m_fBottom + 1.0f);
        fC0 = kFrust.m_fBottom * invLength;
        const NiPoint3 bottomSide = kUVector * invLength;
        SetPointOnAxis(kNormal, kDVector, -fC0, bottomSide);
        m_akCullingPlanes[kBottom] = NiPlane(kNormal, kLoc);
    }
}

// @f4 0x142aeeff0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_NiFrustumPlanes;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiFrustumPlanes()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_NiFrustumPlanes = factor / sqrtf(divisor);
}

// @f4 0x142aef010  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiFrustumPlanes;

void init_ISQRT_FACTOR_NiFrustumPlanes()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiFrustumPlanes = result;
}
