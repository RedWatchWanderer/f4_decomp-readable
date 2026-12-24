// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141fc0450
namespace ns_hkaCompression_approximateNURBSCurve {
void hkaNURBS_ApproximateCurve();

void hkaCompression_approximateNURBSCurve(void)
{
    hkaNURBS_ApproximateCurve();
    return;
}
}   // namespace ns_hkaCompression_approximateNURBSCurve

// @f4 0x141fc0830
namespace ns_hkaNURBS_Point_ctor {
struct Type { float x,y,z,w; Type(float a,float b,float c,float d); }; Type::Type(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
}   // namespace ns_hkaNURBS_Point_ctor

// @f4 0x141fc0860
namespace ns_hkaNURBS_Point_operator_assign {
struct FourDwordValue {
    FourDwordValue& operator=(const FourDwordValue& other);

    uint32_t part0;
    uint32_t part1;
    uint32_t part2;
    uint32_t part3;
};

// src: reasoned name (field-by-field assignment)
FourDwordValue& FourDwordValue::operator=(const FourDwordValue& other)
{
    part0 = other.part0;
    part1 = other.part1;
    part2 = other.part2;
    part3 = other.part3;
    return *this;
}
}   // namespace ns_hkaNURBS_Point_operator_assign

// @f4 0x141fc0880
namespace ns_hkaNURBS_Point_operator_add_assign {
struct Components
{
    float w, x, y, z;
    Components& hkaNURBS_Point_operator_add_assign(const Components& other);
};

Components& Components::hkaNURBS_Point_operator_add_assign(const Components& other)
{
    w = other.w + w;
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}
}   // namespace ns_hkaNURBS_Point_operator_add_assign

// @f4 0x141fc08d0
namespace ns_hkaNURBS_Point_operator_sub_assign {
// A 4-component float vector.
struct Vector4 {
    float x, y, z, w;

    Vector4& hkaNURBS_Point_operator_sub_assign(const Vector4& other);
};

// operator-=: component-wise subtraction.
Vector4& Vector4::hkaNURBS_Point_operator_sub_assign(const Vector4& other)
{
    x -= other.x;
    y -= other.y;
    z -= other.z;
    w -= other.w;
    return *this;
}
}   // namespace ns_hkaNURBS_Point_operator_sub_assign

// @f4 0x141fc0920
namespace ns_hkaNURBS_Point_operator_mul_assign {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4& hkaNURBS_Point_operator_mul_assign(float factor);
};

Vector4& Vector4::hkaNURBS_Point_operator_mul_assign(float factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
    w *= factor;
    return *this;
}
}   // namespace ns_hkaNURBS_Point_operator_mul_assign

// @f4 0x141fc0960
namespace ns_hkaNURBS_Point_operator_div_assign {
// src: reasoned - four-component vector divided in place by a scalar (via one reciprocal).
struct Vector4
{
	Vector4& hkaNURBS_Point_operator_div_assign(float a_scalar);

	float x;  // 00
	float y;  // 04
	float z;  // 08
	float w;  // 0C
};

Vector4& Vector4::hkaNURBS_Point_operator_div_assign(float a_scalar)
{
	float inv = 1.0f / a_scalar;
	x *= inv;
	y *= inv;
	z *= inv;
	w *= inv;
	return *this;
}
}   // namespace ns_hkaNURBS_Point_operator_div_assign

// @f4 0x141fc09b0
namespace ns_hkaNURBS_Point_operator_add {
// src: PC_PDB_2019 0x141fc09b0
class hkaNURBS {
public:
    class Point {
    public:
        Point& operator+=(const Point& a);
        Point& operator*=(float d);
        Point operator+(const Point& a) const;
        Point operator*(float d) const;
        float point[4];
    };
};
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& a) const
{
    Point r = *this;
    return r += a;
}
}   // namespace ns_hkaNURBS_Point_operator_add

// @f4 0x141fc0a10
namespace ns_hkaNURBS_Point_operator_sub {
// src: PDB 1.10.155
// hkaNURBS::Point::operator- (Point const&) const.

namespace hkaNURBS
{
    class Point
    {
    public:
        float x;
        float y;
        float z;
        float w;

        Point& operator-=(const Point& rhs);
        Point operator-(const Point& rhs) const;
    };
}

hkaNURBS::Point hkaNURBS::Point::operator-(const hkaNURBS::Point& rhs) const
{
    Point difference = *this;
    return difference -= rhs;
}
}   // namespace ns_hkaNURBS_Point_operator_sub

// @f4 0x141fc0a70
namespace ns_hkaNURBS_Point_operator_mul {
// src: PC_PDB_2019 0x141fc0a70
class hkaNURBS {
public:
    class Point {
    public:
        Point& operator+=(const Point& a);
        Point& operator*=(float d);
        Point operator+(const Point& a) const;
        Point operator*(float d) const;
        float point[4];
    };
};
hkaNURBS::Point hkaNURBS::Point::operator*(float d) const
{
    Point r = *this;
    return r *= d;
}
}   // namespace ns_hkaNURBS_Point_operator_mul

// @f4 0x141fc0ad0
namespace ns_hkaNURBS_Point_operator_div {
// Four-float value with in-place scalar division and a by-value quotient.
struct Vec4f {
    float x;
    float y;
    float z;
    float w;

    Vec4f &hkaNURBS_Point_operator_div_assign(float f);
    Vec4f hkaNURBS_Point_operator_div(float f) const;
};

Vec4f Vec4f::hkaNURBS_Point_operator_div(float f) const
{
    Vec4f result = *this;
    return result.hkaNURBS_Point_operator_div_assign(f);
}
}   // namespace ns_hkaNURBS_Point_operator_div

// @f4 0x141fc0b30
namespace ns_hkaNURBS_Point_operator_index_hkaNURBS {
// src: reasoned - reads a float using a signed array index.
float GetIndexedFloat(const float* values, int index)
{
    return values[index];
}
}   // namespace ns_hkaNURBS_Point_operator_index_hkaNURBS

// @f4 0x141fc0b40
namespace ns_hkaNURBS_Point_operator_index_hkaNURBS_2 {
// src: REASONED returns the address of a 32-bit element at a signed index.
const uint32_t* AddressOfSignedIndexDword(const uint32_t* values, int32_t index) {
    return values + index;
}
}   // namespace ns_hkaNURBS_Point_operator_index_hkaNURBS_2

// @f4 0x141fc0b50
namespace ns_hkaNURBS_Point_mag2 {
void hkaNURBS_Point_Dot(void*, void*);

void hkaNURBS_Point_mag2(void* apArg1)
{
    hkaNURBS_Point_Dot(apArg1, apArg1);
}
}   // namespace ns_hkaNURBS_Point_mag2

// @f4 0x141fc0b60
namespace ns_hkaNURBS_Point_mag {
float hkaNURBS_Point_mag2(const void* vector);

// Returns the square root of hkaNURBS_Point_mag2's result for the vector (its length from the squared length).
float hkaNURBS_Point_mag(const void* vector)
{
    float squared = hkaNURBS_Point_mag2(vector);
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&squared)));
}
}   // namespace ns_hkaNURBS_Point_mag

// @f4 0x141fc0b80
namespace ns_hkaNURBS_Point_abs {
namespace hkMath
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline float fabs(const float r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void hkaNURBS_Point_ctor(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float hkaNURBS_Point_operator_index_hkaNURBS(int i) const;
        float& hkaNURBS_Point_operator_index_hkaNURBS_2(int i);

        Point abs() const;

        float point[4];
    };
};

// src: PC_PDB_2019 0x141fc0b80
hkaNURBS::Point hkaNURBS::Point::abs() const
{
    Point R;
    R.hkaNURBS_Point_ctor(hkMath::fabs(point[0]), hkMath::fabs(point[1]), hkMath::fabs(point[2]), hkMath::fabs(point[3]));
    return R;
}
}   // namespace ns_hkaNURBS_Point_abs

// @f4 0x141fc0c20
namespace ns_hkaNURBS_Point_floor {
typedef uint32_t hkUint32;

// 2^23 in each lane (hkMath's *(const __m128*)two23_hkaNURBS constant)
extern __declspec(align(16)) const hkUint32 two23_hkaNURBS[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline __m128 quadFloor(const __m128& r)
    {
        const __m128 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(r), 1), 1));
        const __m128 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(r, *(const __m128*)two23_hkaNURBS), *(const __m128*)two23_hkaNURBS), *(const __m128*)two23_hkaNURBS), *(const __m128*)two23_hkaNURBS);
        const __m128 largeMaskE = _mm_cmpgt_ps(b, *(const __m128*)two23_hkaNURBS);
        const __m128 g = _mm_cmplt_ps(r, d);
        const __m128 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
        const __m128 t = _mm_add_ps(d, h);
        return _mm_or_ps(_mm_and_ps(largeMaskE, r), _mm_andnot_ps(largeMaskE, t));
    }

    __forceinline float floor(const float r)
    {
        const __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(quadFloor(v));
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void hkaNURBS_Point_ctor(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float hkaNURBS_Point_operator_index_hkaNURBS(int i) const;
        float& hkaNURBS_Point_operator_index_hkaNURBS_2(int i);

        Point floor() const;

        float point[4];
    };
};

// Component-wise floor.
// src: PC_PDB_2019 0x141fc0c20
hkaNURBS::Point hkaNURBS::Point::floor() const
{
    Point R;
    R.hkaNURBS_Point_ctor(hkMath::floor(point[0]), hkMath::floor(point[1]), hkMath::floor(point[2]), hkMath::floor(point[3]));
    return R;
}
}   // namespace ns_hkaNURBS_Point_floor

// @f4 0x141fc0e10
namespace ns_hkaNURBS_Point_ceil {
typedef uint32_t hkUint32;

// 2^23 in each lane (hkMath's *(const __m128*)two23_hkaNURBS constant)
extern __declspec(align(16)) const hkUint32 two23_hkaNURBS[4];

// 1.0f in each lane
extern __declspec(align(16)) const hkUint32 hkMath_hkSse_floatOne[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline __m128 quadFloor(const __m128& r)
    {
        const __m128 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(r), 1), 1));
        const __m128 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(r, *(const __m128*)two23_hkaNURBS), *(const __m128*)two23_hkaNURBS), *(const __m128*)two23_hkaNURBS), *(const __m128*)two23_hkaNURBS);
        const __m128 largeMaskE = _mm_cmpgt_ps(b, *(const __m128*)two23_hkaNURBS);
        const __m128 g = _mm_cmplt_ps(r, d);
        const __m128 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
        const __m128 t = _mm_add_ps(d, h);
        return _mm_or_ps(_mm_and_ps(largeMaskE, r), _mm_andnot_ps(largeMaskE, t));
    }

    // floor + 1 (so integral inputs come out one higher, as in the game)
    __forceinline float ceil(const float r)
    {
        const __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(_mm_add_ps(quadFloor(v), *(const __m128*)hkMath_hkSse_floatOne));
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void hkaNURBS_Point_ctor(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float hkaNURBS_Point_operator_index_hkaNURBS(int i) const;
        float& hkaNURBS_Point_operator_index_hkaNURBS_2(int i);

        Point ceil() const;

        float point[4];
    };
};

// Component-wise ceiling.
// src: PC_PDB_2019 0x141fc0e10
hkaNURBS::Point hkaNURBS::Point::ceil() const
{
    Point R;
    R.hkaNURBS_Point_ctor(hkMath::ceil(point[0]), hkMath::ceil(point[1]), hkMath::ceil(point[2]), hkMath::ceil(point[3]));
    return R;
}
}   // namespace ns_hkaNURBS_Point_ceil

// @f4 0x141fc4350
namespace ns_hkaNURBS_Distance3D {
__m128* hkaNURBS_Point_operator_sub(void* object, __m128* out, const void* other);
float hkaNURBS_Point_mag(const void* vector);

// Returns the length (hkaNURBS_Point_mag) of the vector hkaNURBS_Point_operator_sub builds from the second and the first argument.
float hkaNURBS_Distance3D(const void* first, void* second)
{
    __m128 difference;
    return hkaNURBS_Point_mag(hkaNURBS_Point_operator_sub(second, &difference, first));
}
}   // namespace ns_hkaNURBS_Distance3D
