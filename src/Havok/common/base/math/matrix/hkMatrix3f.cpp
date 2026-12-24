// Functions of Havok/common/base/math/matrix/hkMatrix3f in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14169c440
namespace ns_hkMatrix3f_isApproximatelyEqual {
struct Matrix3
{
    __m128 columns[3];

    bool hkMatrix3f_isApproximatelyEqual(const Matrix3& other, float tolerance) const;
};

static inline bool ColumnMatches(__m128 left, __m128 right, __m128 tolerance)
{
    const __m128 difference = _mm_sub_ps(left, right);
    const __m128i bits = _mm_castps_si128(difference);
    const __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, tolerance)) & 7) == 7;
}

bool Matrix3::hkMatrix3f_isApproximatelyEqual(const Matrix3& other, float tolerance) const
{
    const __m128 scalar = _mm_load_ss(&tolerance);
    const __m128 threshold = _mm_shuffle_ps(scalar, scalar, _MM_SHUFFLE(0, 0, 0, 0));
    if (ColumnMatches(columns[0], other.columns[0], threshold)
        && ColumnMatches(columns[1], other.columns[1], threshold)
        && ColumnMatches(columns[2], other.columns[2], threshold))
        return true;
    return false;
}
}   // namespace ns_hkMatrix3f_isApproximatelyEqual

// @f4 0x14169c4c0
namespace ns_hkMatrix3f_isApproximatelyEqualSimd {
extern "C" uint8_t hkMatrix3f_isApproximatelyEqualSimd(const void* a, const void* b, const void* c)
{
    const __m128* pa = static_cast<const __m128*>(a);
    const __m128* pb = static_cast<const __m128*>(b);
    const __m128* pc = static_cast<const __m128*>(c);
    __m128i d0 = _mm_castps_si128(_mm_sub_ps(pb[1], pa[1]));
    __m128i d1 = _mm_castps_si128(_mm_sub_ps(pb[0], pa[0]));
    d0 = _mm_srli_epi32(_mm_slli_epi32(d0, 1), 1);
    d1 = _mm_srli_epi32(_mm_slli_epi32(d1, 1), 1);
    __m128 m = _mm_max_ps(_mm_castsi128_ps(d1), _mm_castsi128_ps(d0));
    __m128i d2 = _mm_castps_si128(_mm_sub_ps(pb[2], pa[2]));
    d2 = _mm_srli_epi32(_mm_slli_epi32(d2, 1), 1);
    m = _mm_max_ps(m, _mm_castsi128_ps(d2));
    __m128 cmp = _mm_cmple_ps(m, pc[0]);
    int mask = _mm_movemask_ps(cmp) & 7;
    return mask == 7;
}
}   // namespace ns_hkMatrix3f_isApproximatelyEqualSimd

// @f4 0x14169c520
namespace ns_hkMatrix3f_isSymmetric {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    bool isApproximatelyEqual(const hkMatrix3f& other, float epsilon) const;
    bool isSymmetric(float epsilon) const;
    void transpose()
    {
        __m128 low = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        __m128 high = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        __m128 col0 = _mm_movelh_ps(low, m_col2.m_quad);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(col0, low), m_col2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        m_col2.m_quad = _mm_shuffle_ps(high, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        m_col0.m_quad = col0;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 0x14169c520
bool hkMatrix3f::isSymmetric(float epsilon) const
{
    // Build the transpose and compare it with this matrix.
    hkMatrix3f transposed = *this;
    transposed.transpose();
    return isApproximatelyEqual(transposed, epsilon);
}
}   // namespace ns_hkMatrix3f_isSymmetric

// @f4 0x14169c9f0
namespace ns_hkMatrix3f_transpose {
struct Matrix { __m128 a,b,c; void hkMatrix3f_transpose(); };
void Matrix::hkMatrix3f_transpose() { __m128 tmp=_mm_unpacklo_ps(a,b); __m128 last=_mm_shuffle_ps(_mm_unpackhi_ps(a,b),c,0xe4); a=_mm_movelh_ps(tmp,c); tmp=_mm_movehl_ps(a,tmp); b=_mm_shuffle_ps(tmp,c,0xd4); c=last; }
}   // namespace ns_hkMatrix3f_transpose

// @f4 0x14169ca30
namespace ns_hkMatrix3f_setTranspose {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3f.h and hkMatrix3f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(hkVector4fParameter v) { m_quad = v.m_quad; }

    hkQuadFloat32 m_quad;
};

class hkMatrix3f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x14169ca30
    void setTranspose(const hkMatrix3f& s);
    void _setTranspose(const hkMatrix3f& s);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

template <int N>
inline const hkVector4f& hkMatrix3f::getColumn() const
{
    return (&m_col0)[N];
}

inline void hkMatrix3f::_setTranspose(const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c2.m_quad = ctmp;
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

// src: PC_PDB_2019 0x14169ca30 (function name)
void hkMatrix3f::setTranspose(const hkMatrix3f& s)
{
    _setTranspose(s);
}
}   // namespace ns_hkMatrix3f_setTranspose

// @f4 0x14169ca70
namespace ns_hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f {
struct Vector {
 __m128 packed;
 Vector() {}
 Vector(const Vector& other):packed(other.packed) {}
 template<int lane> void splat(const Vector& v) { packed=_mm_shuffle_ps(v.packed,v.packed,lane); }
 void multiply(const Vector& a,const Vector& b) { packed=_mm_mul_ps(a.packed,b.packed); }
 void addProduct(const Vector& a,const Vector& b) { packed=_mm_add_ps(packed,_mm_mul_ps(a.packed,b.packed)); }
 void operator=(const Vector& other) { packed=other.packed; }
};
struct Matrix {
 Vector columns[3];
 void hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f(const Matrix& left, const Matrix& right);
};
// Computes three column combinations, preserving the left input for aliasing.
void Matrix::hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f(const Matrix& left, const Matrix& right) {
 Matrix saved=left;
 for(int i=2;i>=0;--i) {
  const Vector& v=right.columns[i];
  Vector x,y,z,result;
  x.splat<0>(v); y.splat<85>(v); z.splat<170>(v);
  result.multiply(x,saved.columns[0]);
  result.addProduct(y,saved.columns[1]);
  result.addProduct(z,saved.columns[2]);
  columns[i]=result;
 }
}
}   // namespace ns_hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f

// @f4 0x14169cb80
namespace ns_hkMatrix3f_setMulInverseMul {
struct SimdMatrix3
{
    __m128 columns[3];
    void hkMatrix3f_setMulInverseMul(const SimdMatrix3& left, const SimdMatrix3& right);
};

void SimdMatrix3::hkMatrix3f_setMulInverseMul(const SimdMatrix3& left, const SimdMatrix3& right)
{
    const __m128 third = left.columns[2];
    const __m128 low = _mm_unpacklo_ps(left.columns[0], left.columns[1]);
    const __m128 high = _mm_unpackhi_ps(left.columns[0], left.columns[1]);
    const __m128 row2 = _mm_shuffle_ps(high, third, 0xe4);
    const __m128 row0 = _mm_movelh_ps(low, third);
    const __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, low), third, 0xd4);
    for (int i = 0; i < 3; ++i)
    {
        const __m128 column = right.columns[i];
        const __m128 x = _mm_mul_ps(row0, _mm_shuffle_ps(column, column, 0x00));
        const __m128 y = _mm_mul_ps(row1, _mm_shuffle_ps(column, column, 0x55));
        const __m128 z = _mm_mul_ps(row2, _mm_shuffle_ps(column, column, 0xaa));
        columns[i] = _mm_add_ps(_mm_add_ps(x, y), z);
    }
}
}   // namespace ns_hkMatrix3f_setMulInverseMul

// @f4 0x14169cbf0
namespace ns_hkMatrix3f_setMul_hkSimdFloat32_hkMatrix3f {
// src: reasoned; three SSE columns
struct Matrix {
    __m128 c0;  // 00
    __m128 c1;  // 10
    __m128 c2;  // 20
};

// src: reasoned; scales each column of the matrix by the vector into the result. Name unknown.
void hkMatrix3f_setMul_hkSimdFloat32_hkMatrix3f(Matrix* result, const __m128* scale, const Matrix* m)
{
    result->c0 = _mm_mul_ps(*scale, m->c0);
    result->c1 = _mm_mul_ps(m->c1, *scale);
    result->c2 = _mm_mul_ps(m->c2, *scale);
}
}   // namespace ns_hkMatrix3f_setMul_hkSimdFloat32_hkMatrix3f

// @f4 0x14169cd60
namespace ns_hkMatrix3f_addMul_hkMatrix3f {
struct PackedVector3 {
    __m128 x;
    __m128 y;
    __m128 z;
};

// src: reasoned name from accumulating three packed components after scaling them lane by lane.
void AccumulateScaledPackedVector3(PackedVector3* sum, const __m128* scale, const PackedVector3* increment)
{
    sum->x = _mm_add_ps(_mm_mul_ps(*scale, increment->x), sum->x);
    sum->y = _mm_add_ps(_mm_mul_ps(*scale, increment->y), sum->y);
    sum->z = _mm_add_ps(_mm_mul_ps(*scale, increment->z), sum->z);
}
}   // namespace ns_hkMatrix3f_addMul_hkMatrix3f

// @f4 0x14169cda0
namespace ns_hkMatrix3f_changeBasis {
extern "C" void hkMatrix3f_setMulInverse(void* self, void* a, void* b);
extern "C" void hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f(void* self, void* a, void* b);

extern "C" void hkMatrix3f_changeBasis(void* self, void* a)
{
    uint8_t buf[0x30];
    hkMatrix3f_setMulInverse(buf, self, a);
    hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f(self, a, buf);
}
}   // namespace ns_hkMatrix3f_changeBasis

// @f4 0x14169cdf0
namespace ns_hkMatrix3f_add {
struct Matrix { __m128 a,b,c; void hkMatrix3f_add(const Matrix& other); };
void Matrix::hkMatrix3f_add(const Matrix& other) { a=_mm_add_ps(a,other.a);b=_mm_add_ps(b,other.b);c=_mm_add_ps(c,other.c); }
}   // namespace ns_hkMatrix3f_add

// @f4 0x14169ce20
namespace ns_hkMatrix3f_sub {
struct Vector
{
    __m128 value;
    void subtract(const Vector& other) { value = _mm_sub_ps(value, other.value); }
};
struct Matrix
{
    Vector a,b,c;
    Vector& column(int i) { return (&a)[i]; }
    const Vector& column(int i) const { return (&a)[i]; }
    void hkMatrix3f_sub(const Matrix& other);
};
void Matrix::hkMatrix3f_sub(const Matrix& other)
{
    column(0).subtract(other.column(0));
    column(1).subtract(other.column(1));
    column(2).subtract(other.column(2));
}
}   // namespace ns_hkMatrix3f_sub

// @f4 0x14169ce50
namespace ns_hkMatrix3f_mul_hkMatrix3f {
extern "C" void hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f(void* out, void* a, void* b);

struct Result {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

extern "C" void hkMatrix3f_mul_hkMatrix3f(Result* self, void* a, void* b)
{
    Result tmp;
    hkMatrix3f_setMul_hkMatrix3f_hkMatrix3f(&tmp, self, a);
    self->unk00 = tmp.unk00;
    self->unk10 = tmp.unk10;
    self->unk20 = tmp.unk20;
}
}   // namespace ns_hkMatrix3f_mul_hkMatrix3f

// @f4 0x14169ce90
namespace ns_hkMatrix3f_mul_hkSimdFloat32 {
struct Basis
{
    __m128 col[3];

    void hkMatrix3f_mul_hkSimdFloat32(const __m128& scale);
};

static void ScaleColumn(__m128& column, const __m128& scale)
{
    column = _mm_mul_ps(column, scale);
}

void Basis::hkMatrix3f_mul_hkSimdFloat32(const __m128& scale)
{
    col[0] = _mm_mul_ps(scale, col[0]);
    ScaleColumn(col[1], scale);
    ScaleColumn(col[2], scale);
}
}   // namespace ns_hkMatrix3f_mul_hkSimdFloat32

// @f4 0x14169cec0
namespace ns_hkMatrix3f_isOk {
// Three rows of a 3x4 matrix.
struct Matrix
{
    __m128 rows[3];
};

// True when no x, y or z lane of any row is NaN.
inline bool IsValid3(__m128 v)
{
    return (_mm_movemask_ps(_mm_cmpord_ps(v, v)) & 7) == 7;
}

bool hkMatrix3f_isOk(const Matrix* m)
{
    return IsValid3(m->rows[0]) && IsValid3(m->rows[1]) && IsValid3(m->rows[2]);
}
}   // namespace ns_hkMatrix3f_isOk

// @f4 0x14169cf10
namespace ns_hkMatrix3f_getDeterminant {
__m128* hkMatrix3f_getDeterminant(const __m128* input, __m128* output)
{
    __m128* result = output;
    __m128 xmm2 = input[2];
    __m128 xmm4 = input[0];
    __m128 xmm1 = xmm4;
    xmm4 = _mm_unpackhi_ps(xmm4, input[1]);
    xmm1 = _mm_unpacklo_ps(xmm1, input[1]);
    xmm4 = _mm_shuffle_ps(xmm4, xmm2, 0xe4);
    __m128 xmm3 = xmm1;
    xmm3 = _mm_movelh_ps(xmm3, xmm2);
    __m128 xmm0 = xmm3;
    xmm0 = _mm_movehl_ps(xmm0, xmm1);
    xmm0 = _mm_shuffle_ps(xmm0, xmm2, 0xd4);
    xmm2 = xmm4;
    xmm2 = _mm_shuffle_ps(xmm2, xmm4, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm0);
    xmm0 = _mm_shuffle_ps(xmm0, xmm0, 0xc9);
    xmm0 = _mm_mul_ps(xmm0, xmm4);
    xmm2 = _mm_sub_ps(xmm2, xmm0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    xmm2 = _mm_mul_ps(xmm2, xmm3);
    xmm1 = xmm2;
    xmm0 = xmm2;
    xmm1 = _mm_shuffle_ps(xmm1, xmm2, 0x55);
    xmm0 = _mm_shuffle_ps(xmm0, xmm2, 0);
    xmm2 = _mm_shuffle_ps(xmm2, xmm2, 0xaa);
    xmm1 = _mm_add_ps(xmm1, xmm0);
    xmm1 = _mm_add_ps(xmm1, xmm2);
    *result = xmm1;
    return result;
}
}   // namespace ns_hkMatrix3f_getDeterminant
