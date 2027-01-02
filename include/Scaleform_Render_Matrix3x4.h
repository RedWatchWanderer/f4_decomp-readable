// Scaleform::Render::Matrix3x4: a transformation in space, three rows of four (Render_Matrix3x4.h).
// src: PDB 1.10.155 (the members and those methods that the source calls)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render {
template <class T> struct Matrix3x4Data
{
    T M[3][4];
};

template <class T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    static Matrix3x4 Identity;

    Matrix3x4() { SetIdentity(); }

    void SetIdentity()
    {
        Clear();
        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
    }
    void Clear()
    {
        for (unsigned int i = 0; i < 3; ++i)
            for (unsigned int j = 0; j < 4; ++j)
                this->M[i][j] = 0;
    }
};

template <class T> Matrix3x4<T> Matrix3x4<T>::Identity;
} }
