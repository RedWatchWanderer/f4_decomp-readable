// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141fc1010
namespace ns_hkaNURBS_Point_normalize {
float hkaNURBS_Point_mag(const void* vector);
void hkaNURBS_Point_operator_div(const void* vector, void* out, float length);

// Stores the vector divided by its length (hkaNURBS_Point_mag, then hkaNURBS_Point_operator_div) into the output; returns the output.
void* hkaNURBS_Point_normalize(const void* vector, void* out)
{
    float length = hkaNURBS_Point_mag(vector);
    hkaNURBS_Point_operator_div(vector, out, length);
    return out;
}
}   // namespace ns_hkaNURBS_Point_normalize

// @f4 0x141fc1050
namespace ns_hkaNURBS_Point_Dist {
__m128* hkaNURBS_Point_operator_sub(void* object, __m128* out, const void* other);
float hkaNURBS_Point_mag(const void* vector);

// Returns the length (hkaNURBS_Point_mag) of the vector hkaNURBS_Point_operator_sub builds from the two arguments.
float hkaNURBS_Point_Dist(void* object, const void* other)
{
    __m128 difference;
    return hkaNURBS_Point_mag(hkaNURBS_Point_operator_sub(object, &difference, other));
}
}   // namespace ns_hkaNURBS_Point_Dist

// @f4 0x141fc1080
namespace ns_hkaNURBS_Point_Dot {
extern "C" float hkaNURBS_Point_operator_index_hkaNURBS(const float*, int);

float hkaNURBS_Point_Dot(const float* P, const float* Q)
{
    float sum = hkaNURBS_Point_operator_index_hkaNURBS(P, 1) * hkaNURBS_Point_operator_index_hkaNURBS(Q, 1);
    sum += hkaNURBS_Point_operator_index_hkaNURBS(P, 0) * hkaNURBS_Point_operator_index_hkaNURBS(Q, 0);
    sum += hkaNURBS_Point_operator_index_hkaNURBS(P, 2) * hkaNURBS_Point_operator_index_hkaNURBS(Q, 2);
    sum = sum + hkaNURBS_Point_operator_index_hkaNURBS(P, 3) * hkaNURBS_Point_operator_index_hkaNURBS(Q, 3);
    return (&sum)[0];
}
}   // namespace ns_hkaNURBS_Point_Dot

// @f4 0x141fc1140
namespace ns_hkaNURBS_Point_Cos {
namespace hkaNURBS {
struct Point;
}

float hkaNURBS_Point_Dot(hkaNURBS::Point const& P, hkaNURBS::Point const& Q);
float hkaNURBS_Point_mag(hkaNURBS::Point const& P);

namespace hkaNURBS {

struct Point {
    float point[4];

    // src: PC_PDB_2019 0x141fc1140
    static float Cos(Point const& P, Point const& Q);
};

float Point::Cos(Point const& P, Point const& Q) {
    return hkaNURBS_Point_Dot(P, Q) / (hkaNURBS_Point_mag(P) * hkaNURBS_Point_mag(Q));
}

} // namespace hkaNURBS
}   // namespace ns_hkaNURBS_Point_Cos

// @f4 0x141fc11a0
namespace ns_hkaNURBS_Point_Max {
// src: PC_PDB_2019 0x141fc11a0
extern "C" float hkaNURBS_Point_operator_index_hkaNURBS(const float* arr, int idx);
extern "C" float* hkaNURBS_Point_operator_index_hkaNURBS_2(float* arr, int idx);

namespace hkaNURBS {
    struct Point {
        float m_data[4];

        Point(float x, float y, float z, float w);
        static Point Max(const Point& a, const Point& b);
    };
}

hkaNURBS::Point hkaNURBS::Point::Max(const hkaNURBS::Point& a, const hkaNURBS::Point& b) {
    Point res(0.0f, 0.0f, 0.0f, 0.0f);
    *hkaNURBS_Point_operator_index_hkaNURBS_2(res.m_data, 0) =
        (hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 0) > hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 0)) ? hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 0) : hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 0);
    *hkaNURBS_Point_operator_index_hkaNURBS_2(res.m_data, 1) =
        (hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 1) > hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 1)) ? hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 1) : hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 1);
    *hkaNURBS_Point_operator_index_hkaNURBS_2(res.m_data, 2) =
        (hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 2) > hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 2)) ? hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 2) : hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 2);
    *hkaNURBS_Point_operator_index_hkaNURBS_2(res.m_data, 3) =
        (hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 3) > hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 3)) ? hkaNURBS_Point_operator_index_hkaNURBS(a.m_data, 3) : hkaNURBS_Point_operator_index_hkaNURBS(b.m_data, 3);
    return res;
}
}   // namespace ns_hkaNURBS_Point_Max

// @f4 0x141fc1d90
namespace ns_hkaNURBS_CurvePoint_hkaNURBS {
struct hkContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0C
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkaNURBS
{
public:
    // A control point of the curve.
    class Point
    {
    public:
        Point() {}

        Point& operator+=(const Point& other);
        Point operator*(float s) const;

        float point[4];   // 0x00
    };

private:
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float u);
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N);
};

// Scales a control point by a basis weight.
hkaNURBS::Point operator_mul_float_hkaNURBS_Point(float s, const hkaNURBS::Point& pt);

// Evaluates the curve at u: the weighted sum of the p + 1 control points of the knot span holding u.
// src: PC_PDB_2019 0x141fc1d90
hkaNURBS::Point hkaNURBS::CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float u)
{
    float N[4];
    int span = FindSpan(n, p, u, U);
    BasisFuns(span, u, p, U, N);
    Point C = operator_mul_float_hkaNURBS_Point(N[0], P[span - p]);
    for (int i = 1; i <= p; ++i)
        C += operator_mul_float_hkaNURBS_Point(N[i], P[span - p + i]);
    return C;
}
}   // namespace ns_hkaNURBS_CurvePoint_hkaNURBS

// @f4 0x141fc1e80
namespace ns_hkaNURBS_CurvePoint_hkaNURBS_2 {
struct SplineValue
{
    float x;
    float y;
    float z;
    float w;
};

struct SplineValueArray
{
    SplineValue* values;
};

struct SplineTimeArray
{
    const float* times;
};

SplineValue* hkaNURBS_CurvePoint_hkaNURBS(SplineValue* result, int degree, int lastControlPoint, const SplineTimeArray* knots, const SplineValueArray* controlPoints, float time);
SplineValue* hkaNURBS_Point_operator_assign(SplineValue* destination, const SplineValue* source);

void hkaNURBS_CurvePoint_hkaNURBS_2(int degree, int lastControlPoint, const SplineTimeArray* knots,
                  const SplineValueArray* controlPoints, int lastSample,
                  const SplineTimeArray* sampleTimes, SplineValueArray* samples)
{
    if (lastSample >= 0)
    {
        size_t remaining = static_cast<unsigned int>(lastSample) + 1;
        size_t timeOffset = 0;
        size_t sampleIndex = 0;
        do
        {
            SplineValue value;
            hkaNURBS_Point_operator_assign(&samples->values[sampleIndex],
                hkaNURBS_CurvePoint_hkaNURBS(&value, degree, lastControlPoint, knots, controlPoints, *reinterpret_cast<const float*>(reinterpret_cast<const char*>(sampleTimes->times) + timeOffset)));
            ++sampleIndex;
            timeOffset += sizeof(float);
        } while (--remaining);
    }
}
}   // namespace ns_hkaNURBS_CurvePoint_hkaNURBS_2

// @f4 0x141fc1fb0
namespace ns_hkaNURBS_ChordLengthParameterization {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point operator-(const Point& p) const;
        hkReal mag() const;

    private:
        hkReal point[4];
    };

private:
    static void ChordLengthParameterization(int m, const hkArray<Point>& Q, hkArray<hkReal>& U);
};

// src: PC_PDB_2019 0x141fc1fb0
void hkaNURBS::ChordLengthParameterization(int m, const hkArray<Point>& Q, hkArray<hkReal>& U)
{
    U.setSize(m + 1);
    U[0] = 0.0f;
    if (m >= 1)
    {
        const Point* cursor = Q.begin() + 1;
        uint64_t remaining = static_cast<uint32_t>(m); // Q14: Preserve the zero-extended 64-bit loop counter.
        int k = 1;
        do
        {
            U[k] = U[k - 1] + (*cursor - cursor[-1]).mag();
            ++cursor;
            ++k;
        } while (--remaining != 0);
    }
    for (int k = 1; k < m; ++k)
    {
        U[k] /= U[m];
    }
    U[m] = 1.0f;
}
}   // namespace ns_hkaNURBS_ChordLengthParameterization
