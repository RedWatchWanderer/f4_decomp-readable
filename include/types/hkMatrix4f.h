// hkMatrix4f: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#ifndef HK_MASKTOCMP_F   // hkPlanarPrelude.h already provides the class

namespace hkTrait { template<int V0> class TraitBool; }
class hkQTransformf;
class hkQsTransformf;
struct hkResult;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;

class hkMatrix4f
{
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkMatrix4f();
    hkVector4f & getColumn(int);
    const hkVector4f & getColumn(int) const;
    void setColumn(int, const hkVector4f &);
    void getRow(int, hkVector4f &) const;
    void setRow(int, const hkVector4f &);
    const float & operator()(int, int) const;
    float & operator()(int, int);
    void setRows(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void getRows(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    void setCols(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void getCols(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &) const;
    void setZero();
    void setDiagonal(const hkVector4f &);
    void setDiagonal(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setDiagonal(float, float, float, float);
    void getDiagonal(hkVector4f &) const;
    void setIdentity();
    static const hkMatrix4f & getIdentity();
    void set(const hkQsTransformf &);
    void set(const hkQTransformf &);
    void set(const hkTransformf &);
    void get(hkTransformf &) const;
    void get4x4ColumnMajor(double *) const;
    void get4x4ColumnMajor(float *) const;
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void get4x4RowMajor(double *) const;
    void get4x4RowMajor(float *) const;
    void set4x4RowMajor(const double *);
    void set4x4RowMajor(const float *);
    bool isApproximatelyEqual(const hkMatrix4f &, const hkSimdFloat32 &) const;
    unsigned int isApproximatelyIdentity(const hkSimdFloat32 &) const;
    hkResult setInverse(const hkMatrix4f &, const hkSimdFloat32 &);
    void transpose();
    void setTranspose(const hkMatrix4f &);
    void setMulAffine(const hkMatrix4f &, const hkMatrix4f &);
    void setMul(const hkSimdFloat32 &, const hkMatrix4f &);
    void setMul(const hkMatrix4f &, const hkMatrix4f &);
    void add(const hkMatrix4f &);
    void _add(const hkMatrix4f &);
    void sub(const hkMatrix4f &);
    void mulAffine(const hkMatrix4f &);
    void mul(const hkSimdFloat32 &);
    void mul(const hkMatrix4f &);
    void operator=(const hkMatrix4f &);
    bool isOk() const;
    unsigned int isAffineTransformation() const;
    void resetFourthRow();
    void transformPosition(const hkVector4f &, hkVector4f &) const;
    void transformDirection(const hkVector4f &, hkVector4f &) const;
    void transformInverseDirection(const hkVector4f &, hkVector4f &) const;
    void multiplyVector(const hkVector4f &, hkVector4f &) const;
    hkVector4f m_col0;   // 0x0
    hkVector4f m_col1;   // 0x10
    hkVector4f m_col2;   // 0x20
    hkVector4f m_col3;   // 0x30
};   // size 0x40

static_assert(sizeof(hkMatrix4f) == 0x40, "sizeof(hkMatrix4f)");
static_assert(offsetof(hkMatrix4f, m_col0) == 0x0, "offsetof(hkMatrix4f, m_col0)");
static_assert(offsetof(hkMatrix4f, m_col1) == 0x10, "offsetof(hkMatrix4f, m_col1)");
static_assert(offsetof(hkMatrix4f, m_col2) == 0x20, "offsetof(hkMatrix4f, m_col2)");
static_assert(offsetof(hkMatrix4f, m_col3) == 0x30, "offsetof(hkMatrix4f, m_col3)");
#endif
