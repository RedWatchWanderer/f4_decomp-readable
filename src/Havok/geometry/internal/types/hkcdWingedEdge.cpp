// Functions of Havok/geometry/internal/types/hkcdWingedEdge in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141946560
namespace ns_hkMath_quadReciprocal_hkcdWingedEdge {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkcdWingedEdge(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hkcdWingedEdge

// @f4 0x141946580
namespace ns_hkMath_quadReciprocalSquareRoot_hkcdWingedEdge {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkcdWingedEdge(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hkcdWingedEdge

// @f4 0x1419465b0
namespace ns_hkMath_quadFabs_hkcdWingedEdge {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs_hkcdWingedEdge(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace ns_hkMath_quadFabs_hkcdWingedEdge

// @f4 0x1419465d0
namespace ns_hkcdWingedEdge_codeBegin {
// src: PC_PDB_2019 0x1419465d0
class hkcdWingedEdge {
public:
    static void codeEnd();
};

void hkcdWingedEdge::codeEnd()
{
}
}   // namespace ns_hkcdWingedEdge_codeBegin

// @f4 0x1419465e0
namespace ns_hkcdWingedEdge_codeEnd {
// src: PC_PDB_2019 0x1419465e0
class hkcdWingedEdge {
public:
    static void codeEnd();
};

void hkcdWingedEdge::codeEnd()
{
}
}   // namespace ns_hkcdWingedEdge_codeEnd

// @f4 0x1419465f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdWingedEdge_Triangle_calculateTriangleData {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkcdWingedEdge
{
public:
    struct Triangle;

    struct WingedEdgeVertex
    {
        hkVector4f m_position;
    };

    struct Edge
    {
        WingedEdgeVertex* m_start;
        Edge* m_twin;
        Triangle* m_triangle;
        Edge* m_next;
    };

    struct Triangle
    {
        void calculateTriangleData();

        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
    };
};

// src: PC_PDB_2019 0x1419465f0
void hkcdWingedEdge::Triangle::calculateTriangleData()
{
    const hkVector4f& first = m_edge[0].m_start->m_position;
    const hkVector4f& v1 = m_edge[1].m_start->m_position;
    const hkVector4f& v2 = m_edge[2].m_start->m_position;
    hkVector4f a;
    a.setSub(first, v1);
    hkVector4f b;
    b.setSub(v1, v2);

    hkVector4f normal;
    normal.setCross(a, b);
    normal.normalize<3>();
    m_normal = normal;
    normal.dot<3>(first).store<1>(&m_distanceToOrigin);
}
}   // namespace ns_hkcdWingedEdge_Triangle_calculateTriangleData
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419466a0
namespace ns_hkcdWingedEdge_findTriangleNearestOrigin {
// src: PC_PDB_2019 0x1419466a0. Edge and vertex fields are named for their geometric roles.
class hkcdWingedEdge
{
public:
    struct Edge;
    struct Triangle;

    struct SupportVertex
    {
        hkVector4f m_position;
        hkVector4f m_supportA;
        hkVector4f m_supportB;
        Edge* m_edge;
    };

    struct Edge
    {
        SupportVertex* m_start;
        Edge* m_next;
        Edge* m_twin;
        Triangle* m_triangle;
    };

    struct Triangle
    {
        enum TriangleState
        {
            UNVISITED = 0,
            VISITED = 3
        };

        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
        TriangleState m_state;
    };

    Triangle* findTriangleNearestOrigin(Triangle* triangleOnNearestPlane);

private:
    void resetTriangleAndVertexStates()
    {
        for (int i = 0; i < m_numTriangles; ++i)
        {
            m_triangles[i].m_state = Triangle::UNVISITED;
        }
        for (int i = 0; i < m_numVertices; ++i)
        {
            m_vertex[i].m_edge = nullptr;
        }
    }

    hkPadSpu<float> m_toleranceBorder;
    hkPadSpu<float> m_previousMinimumDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangle;
    hkPadSpu<int> m_numTriangles;
    SupportVertex m_vertex[55];
    Triangle* m_freeTriangle[100];
    Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1419466a0
hkcdWingedEdge::Triangle* hkcdWingedEdge::findTriangleNearestOrigin(Triangle* triangleOnNearestPlane)
{
    resetTriangleAndVertexStates();

    Triangle* nearestTriangle = triangleOnNearestPlane;
    Edge* goodEdge = nullptr;
    hkBool failed = false;
    int e;
    do
    {
        if (failed)
        {
            break;
        }

        nearestTriangle->m_state = Triangle::VISITED;
        for (e = 0; e < 3; ++e)
        {
            if (&nearestTriangle->m_edge[e] == goodEdge)
            {
                continue;
            }

            hkVector4f edgeNormal;
            const hkVector4f& start = nearestTriangle->m_edge[e].m_start->m_position;
            hkSimdFloat32 tol;
            hkVector4f edgeVector;
            edgeVector.setSub(nearestTriangle->m_edge[e].m_next->m_start->m_position, start);
            hkVector4f edgeComponentsSquared;
            edgeComponentsSquared.setMul(edgeVector, edgeVector);
            edgeNormal.setCross(edgeVector, nearestTriangle->m_normal);
            const hkSimdFloat32 distanceToEdge = edgeNormal.dot<3>(start);
            const hkSimdFloat32 edgeLengthSquared = edgeComponentsSquared.horizontalAdd<3>();
            tol.setFromFloat(-1.0e-5f * 1.0e-5f);
            hkSimdFloat32 absDistanceToEdge;
            absDistanceToEdge.setAbs(distanceToEdge);

            if (distanceToEdge * absDistanceToEdge < edgeLengthSquared * tol)
            {
                Triangle* neighbourTriangle = nearestTriangle->m_edge[e].m_twin->m_triangle;
                if (triangleOnNearestPlane->m_distanceToOrigin > 0.0f &&
                    triangleOnNearestPlane->m_distanceToOrigin * 0.9f > neighbourTriangle->m_distanceToOrigin)
                {
                    continue;
                }

                goodEdge = nearestTriangle->m_edge[e].m_twin;
                failed = neighbourTriangle->m_state == Triangle::VISITED;
                nearestTriangle = neighbourTriangle;
                break;
            }
        }
    } while (e != 3);

    return nearestTriangle;
}
}   // namespace ns_hkcdWingedEdge_findTriangleNearestOrigin

// @f4 0x141946850
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdWingedEdge_find2ClosestMultiTriangles {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkcdVertex : public hkVector4f {};

class hkcdWingedEdge {
public:
  struct WingVertex;
  struct Triangle;
  struct Edge {
    WingVertex *m_vertex;
    Edge *m_next;
    Edge *m_neighbour;
    Triangle *m_triangle;
  };
  struct WingVertex {
    hkVector4f m_position;
    hkcdVertex m_pointAinA, m_pointBinX;
    hkPadSpu<Edge *> m_referee;
  };
  struct Triangle {
    hkVector4f m_normal;
    Edge m_edge[3];
    float m_distanceToOrigin;
    int m_state;
  };
  hkPadSpu<float> m_toleranceBorder, m_previousMinimumDistance;
  hkPadSpu<int> m_numVertices, m_numFreeTriangle, m_numTriangles;
  WingVertex m_vertex[55];
  Triangle *m_freeTriangle[100];
  Triangle m_triangles[100];
  static void find2ClosestMultiTriangles(hkcdWingedEdge &we0,
                                         hkcdWingedEdge &we1,
                                         hkVector4f &directionOut,
                                         Triangle *&nearestTriangle0,
                                         Triangle *&nearestTriangle1);
};

// src: PC_PDB_2019 0x141946850
void hkcdWingedEdge::find2ClosestMultiTriangles(hkcdWingedEdge &we0,
                                                hkcdWingedEdge &we1,
                                                hkVector4f &directionOut,
                                                Triangle *&nearestTriangle0,
                                                Triangle *&nearestTriangle1) {
  hkSimdFloat32 best = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  hkSimdFloat32 bestA, bestB;
  bestA.setZero();
  bestB.setZero();
  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  for (int i = we0.m_numTriangles - 1; i >= 0; --i) {
    Triangle &t0 = we0.m_triangles[i];
    hkSimdFloat32 a = hkSimdFloat32::fromFloat(t0.m_distanceToOrigin);
    const hkVector4f &n0 = t0.m_normal;
    hkSimdFloat32 aa = a * a;
    if (aa > best)
      continue;
    for (int j = we1.m_numTriangles - 1; j >= 1; --j) {
      Triangle &t1 = we1.m_triangles[j];
      hkSimdFloat32 b = hkSimdFloat32::fromFloat(t1.m_distanceToOrigin);
      hkSimdFloat32 bb = b * b;
      if (bb > best)
        continue;
      hkSimdFloat32 c = n0.dot<3>(t1.m_normal);
      if (c < -half)
        continue;
      hkSimdFloat32 da = a - b * c, db = b - a * c;
      hkSimdFloat32 w0, w1, dist;
      if (da > eps) {
        if (db > eps) {
          hkSimdFloat32 p, q;
          if (da > db) {
            hkSimdFloat32 ratio = db / da;
            w0.setReciprocal(one + ratio * c);
            w1 = w0 * ratio;
            p = w0 * a;
            q = p * ratio;
          } else {
            hkSimdFloat32 ratio = da / db;
            w1.setReciprocal(one + ratio * c);
            w0 = w1 * ratio;
            q = w1 * b;
            p = q * ratio;
          }
          p.addMul(q, c);
          const hkSimdFloat32 &projection = p;
          dist = projection * projection + (one - c * c) * q * q;
        } else {
          hkVector4fComparison active = b.greaterZero();
          w0.setSelect(active, one, half);
          w1.setSelect(active, zero, half);
          dist.setSelect(active, aa, -c * c);
        }
      } else {
        hkVector4fComparison active = a.greater(eps);
        w0.setSelect(active, zero, half);
        w1.setSelect(active, one, half);
        dist.setSelect(active, bb, -c * c);
      }
      if (dist < best) {
        nearestTriangle0 = &t0;
        nearestTriangle1 = &t1;
        bestA = w0;
        bestB = w1;
        best = dist;
      }
    }
  }
  hkSimdFloat32 positive;
  positive.setMax(zero, best);
  directionOut.setMul(nearestTriangle0->m_normal, bestA);
  directionOut.addMul(nearestTriangle1->m_normal, bestB);
  directionOut.normalize<3>();
  directionOut.setW(positive.sqrt());
}
}   // namespace ns_hkcdWingedEdge_find2ClosestMultiTriangles
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
