// Functions of bsmain/BSBestFitPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141cd4150  bsmain/BSBestFitPlane.cpp:120
struct Eigen {
    float vectors[3][3];
    float diagonal[3];
    float subdiagonal[3];
    bool QLAlgorithm();
};

bool Eigen::QLAlgorithm()
{
    for (int i0 = 0; i0 < 3; ++i0) {
        int i1;
        for (i1 = 0; i1 < 32; ++i1) {
            int split;
            for (split = i0; split <= 1; ++split) {
                float fTmp = fabsf(diagonal[split]) + fabsf(diagonal[split + 1]);
                if (fabsf(subdiagonal[split]) + fTmp == fTmp)
                    break;
            }
            if (split == i0)
                break;

            float fG = (diagonal[i0 + 1] - diagonal[i0]) /
                          (2.0f * subdiagonal[i0]);
            float radius = sqrtf(fG * fG + 1.0f);
            if (fG < 0.0f)
                fG = diagonal[split] - diagonal[i0] +
                        subdiagonal[i0] / (fG - radius);
            else
                fG = diagonal[split] - diagonal[i0] +
                        subdiagonal[i0] / (fG + radius);

            float sine = 1.0f, cosine = 1.0f, correction = 0.0f;
            for (int col = split - 1; col >= i0; --col) {
                float rotated = sine * subdiagonal[col];
                float fB = cosine * subdiagonal[col];
                if (fabsf(rotated) >= fabsf(fG)) {
                    cosine = fG / rotated;
                    radius = sqrtf(cosine * cosine + 1.0f);
                    subdiagonal[col + 1] = rotated * radius;
                    sine = 1.0f / radius;
                    cosine *= sine;
                } else {
                    sine = rotated / fG;
                    radius = sqrtf(sine * sine + 1.0f);
                    subdiagonal[col + 1] = fG * radius;
                    cosine = 1.0f / radius;
                    sine *= cosine;
                }
                fG = diagonal[col + 1] - correction;
                radius = (diagonal[col] - fG) * sine + 2.0f * fB * cosine;
                correction = sine * radius;
                diagonal[col + 1] = fG + correction;
                fG = cosine * radius - fB;
                for (int row = 0; row < 3; ++row) {
                    float next = vectors[row][col + 1];
                    vectors[row][col + 1] = sine * vectors[row][col] + cosine * next;
                    vectors[row][col] = cosine * vectors[row][col] - sine * next;
                }
            }
            diagonal[i0] -= correction;
            subdiagonal[i0] = fG;
            subdiagonal[split] = 0.0f;
        }
        if (i1 == 32)
            return false;
    }
    return true;
}

// @f4 0x141cd4530  bsmain/BSBestFitPlane.cpp:68
namespace SinglePrecision {

typedef struct  // src: PDB 1.10.155
{
    float mElement[3][3];
    float m_afDiag[3];
    float m_afSubd[3];
    bool m_bIsRotation;

    void Tridiagonal();  // src: PC_PDB_2019 0x141cd4530
} Eigen;

void Eigen::Tridiagonal()
{
    float fM00 = mElement[0][0];
    float fM01 = mElement[0][1];
    float fM02 = mElement[0][2];
    float fM12 = mElement[1][2];
    float fM22 = mElement[2][2];
    float fM11 = mElement[1][1];

    m_afDiag[0] = fM00;
    m_afSubd[2] = (float)0.0;

    if (fM02 != (float)0.0)
    {
        float fLength = sqrtf(fM01 * fM01 + fM02 * fM02);
        float fInvLength = (float)1.0 / fLength;
        fM01 *= fInvLength;
        fM02 *= fInvLength;
        float fQ = (float)2.0 * fM01 * fM12 + fM02 * (fM22 - fM11);

        m_afDiag[1] = fM11 + fM02 * fQ;
        m_afDiag[2] = fM22 - fM02 * fQ;
        m_afSubd[0] = fLength;
        m_afSubd[1] = fM12 - fM01 * fQ;

        mElement[1][1] = fM01;
        mElement[1][2] = fM02;
        mElement[2][0] = (float)0.0;
        m_bIsRotation = false;
        mElement[2][1] = fM02;
        mElement[2][2] = -fM01;
    }
    else
    {
        m_afDiag[1] = fM11;
        m_afDiag[2] = fM22;
        m_afSubd[0] = fM01;
        m_afSubd[1] = fM12;
        mElement[1][1] = (float)1.0;
        mElement[1][2] = (float)0.0;
        mElement[2][0] = (float)0.0;
        mElement[2][1] = (float)0.0;
        mElement[2][2] = (float)1.0;
        m_bIsRotation = true;
    }

    mElement[0][2] = (float)0.0;
    mElement[1][0] = (float)0.0;
    mElement[0][0] = (float)1.0;
    mElement[0][1] = (float)0.0;
}

}  // namespace SinglePrecision
