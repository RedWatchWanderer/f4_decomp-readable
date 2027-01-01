// Functions of gamebryo/corelibs/nicollision/NiBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>

// @f4 0x141bfb4f0  gamebryo/corelibs/nicollision/NiBox.cpp:38
namespace ns_NiBox_operator_eq {
struct NiBox  // src: PDB 1.10.155
{
    NiPoint3 m_kCenter;      // 0x00
    NiPoint3 m_akAxis[3];    // 0x0c
    float m_afExtent[3];     // 0x30

    bool operator==(const NiBox* other) const;  // src: PDB 1.10.155
};

bool NiBox::operator==(const NiBox* kBox) const
{
    if (m_kCenter.x != kBox->m_kCenter.x ||
        m_kCenter.y != kBox->m_kCenter.y ||
        m_kCenter.z != kBox->m_kCenter.z)
        return false;

    __int64 index = 0;
    const float* extent = kBox->m_afExtent;
    const float* axisY = &kBox->m_akAxis[0].y;
    __int64 delta = reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(kBox);

    do
    {
        if (*reinterpret_cast<const float*>(reinterpret_cast<const char*>(axisY) + delta - 4) != axisY[-1] ||
            *reinterpret_cast<const float*>(reinterpret_cast<const char*>(axisY) + delta) != axisY[0] ||
            *reinterpret_cast<const float*>(reinterpret_cast<const char*>(axisY) + delta + 4) != axisY[1] ||
            *reinterpret_cast<const float*>(reinterpret_cast<const char*>(extent) + delta) != extent[0])
            return false;
        ++index;
        ++extent;
        axisY += 3;
    } while (index < 3);

    return true;
}
}   // namespace ns_NiBox_operator_eq

// @f4 0x141bfb590  gamebryo/corelibs/nicollision/NiBox.cpp:59
namespace ns_NiBox_CreateFromData {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& point)
    {
        x = point.x + x;
        y = point.y + y;
        z = point.z + z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float Dot(const NiPoint3& point) const
    {
        return x * point.x + y * point.y + z * point.z;
    }
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    return NiPoint3(scale * point.x, scale * point.y, scale * point.z);
}

class NiMatrix3
{
public:
    __declspec(align(16)) float m_pEntry[3][4];

    NiMatrix3(const NiMatrix3& matrix)
    {
        _mm_store_ps(m_pEntry[0], _mm_load_ps(matrix.m_pEntry[0]));
        _mm_store_ps(m_pEntry[1], _mm_load_ps(matrix.m_pEntry[1]));
        _mm_store_ps(m_pEntry[2], _mm_load_ps(matrix.m_pEntry[2]));
    }

    void EigenSolveSymmetric(float eigenvalues[3], NiPoint3 eigenvectors[3]);
};

extern "C" const NiMatrix3 NiMatrix3_ZERO;

class NiBox
{
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];

    void CreateFromData(unsigned short pointCount, const NiPoint3* points);
};

// src: assigned symbol
void NiBox::CreateFromData(unsigned short usQuantity, const NiPoint3* pkVertex)
{
    NiPoint3 maximum = pkVertex[0];
    NiPoint3 minimum = maximum;
    m_kCenter = pkVertex[0];

    for (unsigned short i = 1; i < usQuantity; ++i) {
        m_kCenter += pkVertex[i];
        if (pkVertex[i].x < minimum.x)
            minimum.x = pkVertex[i].x;
        else if (pkVertex[i].x > maximum.x)
            maximum.x = pkVertex[i].x;
        if (pkVertex[i].y < minimum.y)
            minimum.y = pkVertex[i].y;
        else if (pkVertex[i].y > maximum.y)
            maximum.y = pkVertex[i].y;
        if (pkVertex[i].z < minimum.z)
            minimum.z = pkVertex[i].z;
        else if (pkVertex[i].z > maximum.z)
            maximum.z = pkVertex[i].z;
    }
    m_kCenter *= 1.0f / usQuantity;

    if (minimum.x != maximum.x && minimum.y != maximum.y && minimum.z != maximum.z) {
        float afEigenvalue[3];
        NiMatrix3 kCovar = NiMatrix3_ZERO;
        // Accumulate the center's outer product once per point.
        for (unsigned short i = 0; i < usQuantity; ++i) {
            const NiPoint3 sample = m_kCenter;
            kCovar.m_pEntry[0][0] += sample.x * sample.x;
            kCovar.m_pEntry[1][0] += sample.x * sample.y;
            kCovar.m_pEntry[2][0] += sample.x * sample.z;
            kCovar.m_pEntry[1][1] += sample.y * sample.y;
            kCovar.m_pEntry[2][1] += sample.y * sample.z;
            kCovar.m_pEntry[2][2] += sample.z * sample.z;
        }
        kCovar.m_pEntry[0][1] = kCovar.m_pEntry[1][0];
        kCovar.m_pEntry[0][2] = kCovar.m_pEntry[2][0];
        kCovar.m_pEntry[1][2] = kCovar.m_pEntry[2][1];

        kCovar.EigenSolveSymmetric(afEigenvalue, m_akAxis);

        // Seed the ranges with the first offset before projecting the remaining points.
        NiPoint3 minimumProjection = pkVertex[0] - m_kCenter;
        NiPoint3 maximumProjection = minimumProjection;
        for (unsigned short i = 1; i < usQuantity; ++i) {
            const NiPoint3 offset = pkVertex[i] - m_kCenter;
            const float projectionX = offset.Dot(m_akAxis[0]);
            if (projectionX < minimumProjection.x)
                minimumProjection.x = projectionX;
            else if (projectionX > maximumProjection.x)
                maximumProjection.x = projectionX;
            const float projectionY = offset.Dot(m_akAxis[1]);
            if (projectionY < minimumProjection.y)
                minimumProjection.y = projectionY;
            else if (projectionY > maximumProjection.y)
                maximumProjection.y = projectionY;
            const float projectionZ = offset.Dot(m_akAxis[2]);
            if (projectionZ < minimumProjection.z)
                minimumProjection.z = projectionZ;
            else if (projectionZ > maximumProjection.z)
                maximumProjection.z = projectionZ;
        }

        m_kCenter += (0.5f * (maximumProjection.x + minimumProjection.x)) * m_akAxis[0];
        m_kCenter += (0.5f * (maximumProjection.y + minimumProjection.y)) * m_akAxis[1];
        m_kCenter += (0.5f * (maximumProjection.z + minimumProjection.z)) * m_akAxis[2];
        m_afExtent[0] = (maximumProjection.x - minimumProjection.x) * 0.5f;
        m_afExtent[1] = (maximumProjection.y - minimumProjection.y) * 0.5f;
        m_afExtent[2] = (maximumProjection.z - minimumProjection.z) * 0.5f;
    } else {
        m_akAxis[0] = NiPoint3(1.0f, 0.0f, 0.0f);
        m_akAxis[1] = NiPoint3(0.0f, 1.0f, 0.0f);
        m_akAxis[2] = NiPoint3(0.0f, 0.0f, 1.0f);
        float extentX = (maximum.x - minimum.x) * 0.5f;
        float extentY = (maximum.y - minimum.y) * 0.5f;
        float extentZ = (maximum.z - minimum.z) * 0.5f;
        if (!(extentX > 0.0f))
            extentX = 0.1f;
        if (!(extentY > 0.0f))
            extentY = 0.1f;
        if (!(extentZ > 0.0f))
            extentZ = 0.1f;
        m_afExtent[0] = extentX;
        m_afExtent[1] = extentY;
        m_afExtent[2] = extentZ;
    }
}
}   // namespace ns_NiBox_CreateFromData
