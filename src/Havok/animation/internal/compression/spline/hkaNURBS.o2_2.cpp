// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fc5410
namespace ns_hkaNURBS_ComputeBounds {
// Array of floats (data pointer first).
struct FloatArray
{
    float* data;
    int size;
    int capacityAndFlags;
};

struct CostTable;

// Boolean with a constructor, returned through memory.
struct Flag
{
    char value;

    Flag(bool set) : value(set) {}
};

Flag hkaNURBS_IsUnique(int index, const FloatArray& costs, int limit);
int hkaNURBS_Multiplicity(int index, int limit, const FloatArray& costs);
float hkaNURBS_GetRemovalBoundCurve(int start, int count, const FloatArray& costs, CostTable* table, float cost, int index, int next);

// Resets the results in [first, last] to the largest cost, then recomputes each index the cost array marks.
void hkaNURBS_ComputeBounds(int start, int count, const FloatArray& costs, CostTable* table, FloatArray& results, int first,
                   int last)
{
    int limit = start + count;
    for (int i = first; i <= last; ++i)
        results.data[i] = 3.40282e38f;
    for (int i = first; i <= last; ++i)
    {
        if (hkaNURBS_IsUnique(i, costs, limit + 1).value)
        {
            float* costData = costs.data;
            float* resultData = results.data;
            int next = hkaNURBS_Multiplicity(i, limit + 1, costs);
            resultData[i] = hkaNURBS_GetRemovalBoundCurve(start, count, costs, table, costData[i], i, next);
        }
    }
}
}   // namespace ns_hkaNURBS_ComputeBounds

// @f4 0x141fc58c0
namespace ns_hkaNURBS_WithinTolerance_hkaNURBS {

class hkaNURBS
{
public:
    struct Point
    {
        hkReal m_x;
        hkReal m_y;
        hkReal m_z;
        hkReal m_w;
    };

    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                  const hkArray<hkReal, hkContainerHeapAllocator>& U, int m,
                                  const hkArray<Point, hkContainerHeapAllocator>& Q,
                                  const hkArray<hkReal, hkContainerHeapAllocator>& ub, hkReal E);
};

hkReal hkaNURBS_Point_Dist(const hkaNURBS::Point& a, const hkaNURBS::Point& b);
void hkaNURBS_CurvePoint_hkaNURBS(hkaNURBS::Point& B, int n, int p,
                   const hkArray<hkReal, hkContainerHeapAllocator>& U,
                   const hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& P, hkReal u);

// src: PC_PDB_2019 0x141fc58c0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                 const hkArray<hkReal, hkContainerHeapAllocator>& U, int m,
                                 const hkArray<Point, hkContainerHeapAllocator>& Q,
                                 const hkArray<hkReal, hkContainerHeapAllocator>& ub, hkReal E)
{
    hkBool inTolerance(true);
    hkInt64 lastIndex = m;
    if ( lastIndex >= 0 )
    {
        hkReal tolerance = E * 1.1f;
        const hkReal* u = ub.begin();
        const Point* q = Q.begin();
        hkInt64 samples = lastIndex + 1;
        do
        {
            Point A = *q;
            Point B;
            hkaNURBS_CurvePoint_hkaNURBS(B, n, p, U, P, *u);
            if ( hkaNURBS_Point_Dist(A, B) > tolerance )
            {
                inTolerance = false;
            }
            ++q;
            ++u;
        } while ( --samples != 0 );
    }
    return inTolerance;
}
}   // namespace ns_hkaNURBS_WithinTolerance_hkaNURBS

// @f4 0x141fc59d0
namespace ns_hkaNURBS_WithinTolerance_hkaNURBS_2 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        static float Dist(const Point& a, const Point& b);
        Point(float x, float y, float z, float w);
        float point[4];
    };

private:
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float parameter);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P, const hkArray<float, hkContainerHeapAllocator>& U, int m, const hkArray<Point, hkContainerHeapAllocator>& Q, const hkArray<float, hkContainerHeapAllocator>& ub, const hkArray<float, hkContainerHeapAllocator>& E);
};

// src: PC_PDB_2019 0x141fc59d0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P, const hkArray<float, hkContainerHeapAllocator>& U, int m, const hkArray<Point, hkContainerHeapAllocator>& Q, const hkArray<float, hkContainerHeapAllocator>& ub, const hkArray<float, hkContainerHeapAllocator>& E)
{
    int64_t index = 0;
    if (index <= m)
    {
        const float* errors = E.begin();
        const Point* points = Q.begin();
        const float* parameters = ub.begin();
        for (; index <= m; ++index)
        {
            Point A = points[index];
            Point B = CurvePoint(n, p, U, P, parameters[index]);
            if (Point::Dist(A, B) > errors[index] + 0.001f)
                return false;
        }
    }
    return true;
}
}   // namespace ns_hkaNURBS_WithinTolerance_hkaNURBS_2

// @f4 0x141fc5af0
namespace ns_hkaNURBS_WithinTolerance_hkaNURBS_3 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        ~Point() {}
        float x;
        float y;
        float z;
        float w;
        static float Dist(const Point& a, const Point& b);
    };

private:
    static float ClosestPoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
        const hkArray<Point, hkContainerHeapAllocator>& P, const Point& point,
        int maximumIterations, int refinementSteps, float parameterTolerance, float distanceTolerance);
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
        const hkArray<Point, hkContainerHeapAllocator>& P, float parameter);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
        const hkArray<float, hkContainerHeapAllocator>& U, int m,
        const hkArray<Point, hkContainerHeapAllocator>& Q, float E);
};

// src: PC_PDB_2019 0x141fc5af0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
    const hkArray<float, hkContainerHeapAllocator>& U, int m,
    const hkArray<Point, hkContainerHeapAllocator>& Q, float E)
{
    for (int index = 0; index <= m; ++index)
    {
        Point A = Q[index];
        const float parameter = ClosestPoint(n, p, U, P, Q[index], 100, 10, 0.0001f, 0.0001f);
        Point B = CurvePoint(n, p, U, P, parameter);
        if (Point::Dist(A, B) > E)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkaNURBS_WithinTolerance_hkaNURBS_3

// @f4 0x141fc6600
namespace ns_hkaNURBS_Bin {
// src: PC_PDB_2019 0x141fc6600
// Binomial coefficient "i choose j", computed from factorials.
class hkaNURBS {
    static int Factorial(int n);
    static int Bin(int i, int j);
};

int hkaNURBS::Bin(int i, int j)
{
    return Factorial(i) / (Factorial(i - j) * Factorial(j));
}
}   // namespace ns_hkaNURBS_Bin

// @f4 0x141fc6650
namespace ns_hkaNURBS_Factorial {
uint32_t hkaNURBS_Factorial(int32_t n)
{
    uint32_t table[12];
    table[0] = 1;
    table[1] = 1;
    table[2] = 2;
    table[3] = 6;
    table[4] = 24;
    table[5] = 120;
    table[6] = 720;
    table[7] = 5040;
    table[8] = 40320;
    table[9] = 362880;
    table[10] = 3628800;

    if (n <= 0)
        return 1;

    if (n <= 10)
        return table[n];

    uint32_t result = 3628800;
    for (int32_t i = 11; i <= n; ++i)
        result *= i;
    return result;
}
}   // namespace ns_hkaNURBS_Factorial

// @f4 0x141fc66f0
namespace ns_hkaNURBS_UniqueKnot {
class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkContainerHeapAllocator;

template <class T, class A> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNURBS
{
private:
    static hkBool IsUnique(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m);
    static int UniqueKnot(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m);
};

// src: PC_PDB_2019 0x141fc66f0
int hkaNURBS::UniqueKnot(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m)
{
    while (!IsUnique(i, U, m))
        i++;
    return i;
}
}   // namespace ns_hkaNURBS_UniqueKnot

// @f4 0x141fc6760
namespace ns_hkaNURBS_Remove {
class hkaNURBS
{
private:
    static void Remove(int index, hkArray<float, hkContainerHeapAllocator>& knots, int multiplicity);
};

// src: PC_PDB_2019 0x141fc6760
void hkaNURBS::Remove(int index, hkArray<float, hkContainerHeapAllocator>& knots, int)
{
    knots.removeAtAndCopy(index);
}
}   // namespace ns_hkaNURBS_Remove

// @f4 0x141fc67b0
namespace ns_hkaNURBS_RemoveSubtractOne {
class hkaNURBS {static void RemoveSubtractOne(int,hkArray<int,hkContainerHeapAllocator>&,int);};
// src: PC_PDB_2019 0x141fc67b0
void hkaNURBS::RemoveSubtractOne(int i,hkArray<int,hkContainerHeapAllocator>& U,int m){U.removeAtAndCopy(i);for(int j=i;j<m;++j)--U[j];}
}   // namespace ns_hkaNURBS_RemoveSubtractOne

// @f4 0x141fc6820
namespace ns_hkaNURBS_CurveDerivs {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x, float y, float z, float w);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point operator*(float s) const;

        float point[4];
    };

private:
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
                              float (* const ders)[4]);
    static void CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK);
};

// scalar * point (pdb lists it as a free operator; not bound in the symbol map)
hkaNURBS::Point operator_mul_float_hkaNURBS_Point(float s, const hkaNURBS::Point& pt);

// src: PC_PDB_2019 0x141fc6820
void hkaNURBS::CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                           const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK)
{
    int nders = d < p ? d : p;
    for (int k = p + 1; k <= d; k++)
    {
        CK[k] = Point(0.0f, 0.0f, 0.0f, 0.0f);
    }

    int span = FindSpan(n, p, u, U);
    float nd[4][4];
    DersBasisFuns(span, u, p, nders, U, nd);

    for (int k = 0; k <= nders; k++)
    {
        CK[k] = Point(0.0f, 0.0f, 0.0f, 0.0f);
        for (int j = 0; j <= p; j++)
        {
            CK[k] += operator_mul_float_hkaNURBS_Point(nd[k][j], P[span - p + j]);
        }
    }
}
}   // namespace ns_hkaNURBS_CurveDerivs

// @f4 0x141fc69f0
namespace ns_hkaNURBS_UpdateFit {
// src: PC_PDB_2019 0x141fc69f0
class hkaNURBS
{
public:
	class Point
	{
	public:
		float components[4];
		Point();
		// Q14: Point subtraction reads only its operands and returns a new point.
		__declspec(noalias) Point operator-(const Point& other) const;
		float mag() const;
	};

private:
	static void UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
		const hkArray<float>& U, const hkArray<Point>& P,
		hkArray<float>& e, hkArray<float>& ub,
		int density, int maxiter, float e1, float e2, hkBool project);
	static float ClosestPoint(int n, int p, const hkArray<float>& U,
		const hkArray<Point>& P, const Point& q, int density, int maxiter, float e1, float e2);
	static Point CurvePoint(int n, int p, const hkArray<float>& U,
		const hkArray<Point>& P, float u);
};

void hkaNURBS::UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
	const hkArray<float>& U, const hkArray<Point>& P,
	hkArray<float>& e, hkArray<float>& ub,
	int density, int maxiter, float e1, float e2, hkBool project)
{
	for (int i = 0; i <= m; ++i)
	{
		float u;
		if (project)
			u = ClosestPoint(n, p, U, P, Q[i], density, maxiter, e1, e2);
		else
			u = ub[i];
		Point R = CurvePoint(n, p, U, P, u);
		// Q14: Capture the parameter slot before the independent sample array.
		float& param = ub[i];
		const Point* __restrict sample = Q.begin();
		param = u;
		float dist = (sample[i] - R).mag();
		e[i] = dist;
	}
}
}   // namespace ns_hkaNURBS_UpdateFit

// @f4 0x141fc6fa0
namespace ns_hkaNURBS_MaxIndex {
struct FloatArrayHolder {
    float* values;
};

int32_t hkaNURBS_MaxIndex(FloatArrayHolder* holder, int32_t count)
{
    if (count <= 0)
        return -1;

    float* values = holder->values;
    float best = values[0];
    int32_t bestIndex = 0;

    for (int32_t i = 1; i < count; ++i) {
        if (values[i] > best) {
            best = values[i];
            bestIndex = i;
        }
    }

    return bestIndex;
}
}   // namespace ns_hkaNURBS_MaxIndex
