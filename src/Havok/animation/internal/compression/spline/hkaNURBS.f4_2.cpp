// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141fc7150
namespace ns_hkArrayUtil_construct_hkaNURBS_Point {
struct Type
{
    Type(float x, float y, float z, float w);

    float v[4];
};

void hkArrayUtil_construct_hkaNURBS_Point(Type* items, int count)
{
    for (int i = 0; i < count; ++i)
        new (&items[i]) Type(0.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace ns_hkArrayUtil_construct_hkaNURBS_Point

// @f4 0x141fc8170
namespace ns_hkaCGSolver_float_SolveOneColumn {
class hkBool
{
public:
	hkBool(bool b) { m_bool = static_cast<char>(b); }

	char m_bool;
};

template <typename FT>
class hkaMatrix
{
public:
	hkaMatrix(int numRows, int numColumns);
	hkaMatrix(const hkaMatrix& other);
	~hkaMatrix();
	hkaMatrix operator-(const hkaMatrix& other) const;

	FT* m_data;
	int m_size;
	int m_capacityAndFlags;
	int m_numRows;
	int m_numColumns;
};

template <typename FT>
class hkaSparseLSQMatrix
{
public:
	hkaMatrix<FT> operator*(const hkaMatrix<FT>& x) const;
	void Multiply(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
	void MultiplyAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
};

int hkaMatrix_float_Height(const hkaMatrix<float>& matrix);
int hkaSparseLSQMatrix_float_Height(const hkaSparseLSQMatrix<float>& matrix);

template <typename FT>
class hkaCGSolver
{
public:
	static hkBool SolveOneColumn(const hkaSparseLSQMatrix<FT>& A, hkaMatrix<FT>& x, const hkaMatrix<FT>& b, int maxIterations, FT tolerance);

private:
	static FT InnerProduct(const hkaMatrix<FT>& a, const hkaMatrix<FT>& b);
	static void ScaleAdd(hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void ScaleAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void CopyNegative(hkaMatrix<FT>& result, const hkaMatrix<FT>& x);
	static void Negate(hkaMatrix<FT>& x);
};

// src: PC_PDB_2019 0x141fc8170
template <>
hkBool hkaCGSolver<float>::SolveOneColumn(const hkaSparseLSQMatrix<float>& A, hkaMatrix<float>& x, const hkaMatrix<float>& b, int maxIterations, float tolerance)
{
	const int n = hkaMatrix_float_Height(x);
	hkaMatrix<float> r = b - A * x;
	hkaMatrix<float> d(r);
	hkaMatrix<float> q(n, 1);
	hkaMatrix<float> temp(hkaSparseLSQMatrix_float_Height(A), 1);

	float deltaNew = InnerProduct(r, r);
	const float epsilon = tolerance * tolerance;

	for (int i = 0; i < maxIterations;)
	{
		if (!(deltaNew >= epsilon))
		{
			return true;
		}
		A.Multiply(q, d, temp);
		const float dq = InnerProduct(d, q);
		ScaleAdd(x, deltaNew / dq, d);
		i++;
		if ((i % 50) == 0)
		{
			CopyNegative(r, b);
			A.MultiplyAdd(r, x, temp);
			Negate(r);
		}
		else
		{
			ScaleAdd(r, -(deltaNew / dq), q);
		}
		float deltaOld = deltaNew;
		deltaNew = InnerProduct(r, r);
		ScaleAdd(d, r, deltaNew / deltaOld, d);
	}
	return false;
}
}   // namespace ns_hkaCGSolver_float_SolveOneColumn
