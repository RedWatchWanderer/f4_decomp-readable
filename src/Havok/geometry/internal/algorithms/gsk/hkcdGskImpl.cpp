// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGskImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x1418004f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdWingedEdge_Triangle_calculateTriangleDataWithCheck {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkcdWingedEdge
{
public:
    struct Triangle;
    struct WingedEdgeVertex { hkVector4f m_position; };
    struct Edge
    {
        WingedEdgeVertex* m_start;
        Edge* m_twin;
        Triangle* m_triangle;
        Edge* m_next;
    };
    struct Triangle
    {
        hkResult calculateTriangleDataWithCheck(const hkVector4f& v1, const hkVector4f& v2, const hkVector4f& v3);
        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
    };
};

// src: PC_PDB_2019 0x1418004f0
hkResult hkcdWingedEdge::Triangle::calculateTriangleDataWithCheck(
    const hkVector4f& v1, const hkVector4f& v2, const hkVector4f& v3)
{
    hkVector4f a;
    a.setSub(v1, v2);
    hkVector4f b;
    b.setSub(v2, v3);
    hkVector4f normal;
    normal.setCross(a, b);
    if (normal.lengthSquared<3>().isLessEqualZero())
    {
        return HK_FAILURE;
    }
    normal.normalize<3>();
    normal.dot<3>(v1).store<1>(&m_distanceToOrigin);
    m_normal = normal;
    return HK_SUCCESS;
}

}   // namespace ns_hkcdWingedEdge_Triangle_calculateTriangleDataWithCheck
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418007b0
namespace ns_hkcdConvexPenetrationUtil_case1To2 {
// src: PC_PDB_2019 0x1418007b0

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f& operator=(const hkVector4f& o) {
        m_quad = o.m_quad;
        return *this;
    }
};

namespace hkcdWingedEdge {
struct Vertex {
    hkVector4f pos;
    hkVector4f q10;
    hkVector4f q20;
    hkVector4f q30;
};
}

struct hkSimplexPoint {
    hkVector4f pos;
    hkVector4f out10;
};

class hkcdConvexPenetrationUtil {
public:
    char f00[0x88];
    hkSimplexPoint* p88; // 0x88
    hkSimplexPoint* p90; // 0x90
    hkSimplexPoint* p98; // 0x98
    int m_numVertices;            // 0xa0

    void getPointForSimplex(const hkVector4f& dir, hkcdWingedEdge::Vertex* __restrict out);

protected:
    void case1To2();
};

void hkcdConvexPenetrationUtil::case1To2() {
    const hkVector4f& dir0 = p98->pos;
    hkcdWingedEdge::Vertex v1;
    getPointForSimplex(dir0, &v1);
    __m128 d1 = _mm_sub_ps(v1.pos.m_quad, p98->pos.m_quad);
    __m128 d1sq = _mm_mul_ps(d1, d1);

    hkVector4f neg;
    neg.m_quad = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)), dir0.m_quad);

    hkcdWingedEdge::Vertex v2;
    getPointForSimplex(neg, &v2);
    __m128 d2 = _mm_sub_ps(v2.pos.m_quad, p98->pos.m_quad);
    __m128 d2sq = _mm_mul_ps(d2, d2);

    __m128 len1 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d1sq, d1sq, 0x55), _mm_shuffle_ps(d1sq, d1sq, 0x00)), _mm_shuffle_ps(d1sq, d1sq, 0xaa));
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d2sq, d2sq, 0x55), _mm_shuffle_ps(d2sq, d2sq, 0x00)), _mm_shuffle_ps(d2sq, d2sq, 0xaa));
    if (!_mm_ucomilt_ss(len1, len2)) {
        p98->out10 = v1.pos;
        p88->out10 = v1.q10;
        p90->out10 = v1.q20;
    } else {
        p98->out10 = v2.pos;
        p88->out10 = v2.q10;
        p90->out10 = v2.q20;
    }
    m_numVertices = 2;
}
}   // namespace ns_hkcdConvexPenetrationUtil_case1To2

// @f4 0x1418008e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdConvexPenetrationUtil_case2To3 {
// Bind the reciprocal-square-root constants used by this geometry unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkcdWingedEdge
{
public:
    struct Vertex;
};

struct hkcdWingedEdge::Vertex
{
    hkVector4f m_position;
    hkVector4f m_supportA;
    hkVector4f m_supportB;
    hkUint64 m_topologyData;
};

class hkcdConvexPenetrationUtil
{
public:
    hkSimdFloat32 findBestProjection(const hkVector4f& direction, const hkVector4f& origin,
                                     hkcdWingedEdge::Vertex& vertex);

protected:
    void case2To3();

private:
    hkUint8 m_queryState[0x88];
    hkVector4f* m_supportA;
    hkVector4f* m_supportB;
    hkVector4f* m_simplex;
    int m_numVertices;
};

// src: PC_PDB_2019 0x1418008e0
void hkcdConvexPenetrationUtil::case2To3()
{
    hkVector4f edge;
    edge.setSub(m_simplex[0], m_simplex[1]);

    hkVector4f perpendicular;
    hkVector4fUtil::calculatePerpendicularVector(edge, perpendicular);
    hkVector4f cross;
    cross.setCross(edge, perpendicular);
    perpendicular.normalize<3>();
    cross.normalize<3>();

    hkcdWingedEdge::Vertex perpendicularVertex;
    hkcdWingedEdge::Vertex crossVertex;
    const hkSimdFloat32 perpendicularProjection = findBestProjection(perpendicular, m_simplex[0], perpendicularVertex);
    const hkSimdFloat32 crossProjection = findBestProjection(cross, m_simplex[0], crossVertex);

    if (crossProjection.isLess(perpendicularProjection)) {
        m_simplex[2] = perpendicularVertex.m_position;
        m_supportA[2] = perpendicularVertex.m_supportA;
        m_supportB[2] = perpendicularVertex.m_supportB;
    } else {
        m_simplex[2] = crossVertex.m_position;
        m_supportA[2] = crossVertex.m_supportA;
        m_supportB[2] = crossVertex.m_supportB;
    }
    m_numVertices = 3;
}
}   // namespace ns_hkcdConvexPenetrationUtil_case2To3
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141800b20
namespace ns_hkcdConvexPenetrationUtil_case3To4 {
struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    __m128 unk30;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    __m128 unk40;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Node* unk88;
    Node* unk90;
    Node* unk98;
    uint32_t count;
};

void hkcdConvexPenetrationUtil_findBestProjection(Context* context, __m128* distance, void* tag, Node* node, __m128* results);

int* hkcdConvexPenetrationUtil_case3To4(Context* context, int* result, void* tag)
{
    Node* node = context->unk98;
    __m128 distance;
    __m128 results[4];

    hkcdConvexPenetrationUtil_findBestProjection(context, &distance, tag, node, results);

    if (_mm_ucomilt_ss(distance, _mm_shuffle_ps(context->unk40, context->unk40, 0)))
    {
        *result = 1;
    }
    else
    {
        Node* first = context->unk98;
        *result = 0;
        first->unk30 = results[0];
        context->unk88->unk30 = results[1];
        context->unk90->unk30 = results[2];
        context->count = 4;
    }
    return result;
}
}   // namespace ns_hkcdConvexPenetrationUtil_case3To4

// @f4 0x141801270
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdCvxCvxDistByHeuristicSampling {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdVertex : public hkVector4f {};

class hkcdGskBase {
public:
    class ShapeInterface {
    public:
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(const void* shapeA, const hkVector4f& directionA,
                                           const void* shapeB, const hkTransformf& bToA,
                                           hkcdVertex* supportA, hkcdVertex* supportB,
                                           hkcdVertex* supportBInA) const = 0;
    };
};

namespace hkcdGsk {
struct GetClosestPointOutput {
    hkSimdFloat32 m_distance;
    hkVector4f m_normal;
    hkVector4f m_position;
};
}

// src: PC_PDB_2019 0x141801270
void hkcdCvxCvxDistByHeuristicSampling(const hkcdGskBase::ShapeInterface* shapeInterface,
                                     const void* shapeA, const void* shapeB, const hkTransformf& bToA,
                                     hkcdVertex* closestA, hkcdVertex* closestB,
                                     hkcdGsk::GetClosestPointOutput& output)
{
    hkVector4f direction0 = hkVector4f::getConstant<HK_QUADREAL_1000>();
    hkVector4f direction1 = hkVector4f::getConstant<HK_QUADREAL_0100>();
    hkVector4f direction2 = hkVector4f::getConstant<HK_QUADREAL_0010>();
    hkVector4f direction3 = hkVector4f::getConstant<HK_QUADREAL_MINUS1>();
    direction3.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkVector4f bestDirection = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
    hkcdVertex bestA, bestB;
    bestA.setZero();
    bestB.setZero();

    const __m128 directionSignBits = _mm_castsi128_ps(_mm_shuffle_epi32(
        _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), _MM_SHUFFLE(0, 0, 0, 0)));
    for (int refinement = 0;; ++refinement) {
        for (int sample = 0; sample < 4; ++sample) {
            hkVector4f supportDirection;
            supportDirection.m_quad = _mm_xor_ps(directionSignBits, direction0.m_quad);
            hkcdVertex supportA, supportBInA, supportB;
            shapeInterface->getSupportingVertices(shapeA, supportDirection, shapeB, bToA,
                                                  &supportA, &supportB, &supportBInA);
            hkVector4f separation;
            separation.setSub(supportA, supportBInA);
            const hkSimdFloat32 distance = separation.dot<3>(direction0);
            if (distance > bestDirection.getComponent<3>()) {
                bestB = supportB;
                bestDirection.setXYZ_W(direction0, distance);
                bestA = supportA;
            }
            direction0 = direction1;
            direction1 = direction2;
            direction2 = direction3;
        }
        if (refinement >= 20) {
            break;
        }

        // Use the longer of the two perpendiculars in the XY and XZ planes.
        hkVector4f xyz;
        xyz.setXYZ_0(bestDirection);
        hkVector4f inXZ, inXY;
        inXY.setPermutation<hkVectorPermutation::YXWW>(xyz);
        inXZ.setPermutation<hkVectorPermutation::ZWXW>(xyz);
        const hkSimdFloat32 xyLength = bestDirection.lengthSquared<2>();
        const hkSimdFloat32 xzLength = inXZ.lengthSquared<4>();
        const hkVector4fComparison useXZ = xyLength.less(xzLength);
        const __m128 xSignBit = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
        inXZ.m_quad = _mm_xor_ps(xSignBit, inXZ.m_quad);
        inXY.m_quad = _mm_xor_ps(xSignBit, inXY.m_quad);
        hkVector4f tangent;
        tangent.setSelect(useXZ, inXZ, inXY);
        tangent.normalize<3>();
        hkVector4f bitangent;
        bitangent.setCross(bestDirection, tangent);
        tangent.mul(step);
        bitangent.mul(step);
        direction0.setAdd(tangent, bestDirection);
        direction1.setSub(bestDirection, tangent);
        direction2.setAdd(bitangent, bestDirection);
        direction3.setSub(bestDirection, bitangent);
        const hkSimdFloat32 inverseLength = direction0.lengthInverse<3>();
        step.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        direction0.mul(inverseLength);
        direction1.mul(inverseLength);
        direction2.mul(inverseLength);
        direction3.mul(inverseLength);
    }

    *closestA = bestA;
    *closestB = bestB;
    output.m_normal = bestDirection;
    output.m_position = bestA;
    output.m_distance = bestDirection.getComponent<3>();
}
}   // namespace ns_hkcdCvxCvxDistByHeuristicSampling
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418016d0
namespace ns_hkcdWingedEdge_init {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	struct Triangle;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_vertexA;
		hkcdVertex m_vertexB;
		Triangle* m_triangle;
	};

	void init(const hkcdVertex* AinA, const hkcdVertex* BinA, const hkVector4f* simplex);

protected:
	void addTetrahedron();

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
};

// src: PC_PDB_2019 0x1418016d0
void hkcdWingedEdge::init(const hkcdVertex* AinA, const hkcdVertex* BinA, const hkVector4f* simplex)
{
	m_numVertices = 4;
	Vertex* __restrict v = m_vertex;
	for (int i = 0; i < 4; i++)
	{
		v[i].m_vertexA = AinA[i];
		v[i].m_vertexB = BinA[i];
		v[i].m_position = simplex[i];
		v[i].m_triangle = nullptr;
	}
	addTetrahedron();
	m_numFreeTriangle = 0;
}
}   // namespace ns_hkcdWingedEdge_init

// @f4 0x1418017a0
namespace ns_hkcdWingedEdge_initializePolytopeExpansion {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	enum WingedEdgeStatus
	{
		WINGED_EDGE_OK = 0,
		WINGED_EDGE_FAILED = 2
	};

	struct Triangle;
	struct Edge;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_pointAinA;
		hkcdVertex m_pointBinX;
		Edge* m_referee;
	};

	struct Edge
	{
		Vertex* m_vertex;
		Edge* m_next;
		Edge* m_neighbour;
		Triangle* m_triangle;
	};

	struct Triangle
	{
		enum TriangleState
		{
			TRIANGLE_STATE_NONE = 0
		};

		hkVector4f m_normal;
		Edge m_edge[3];
		float m_distanceToOrigin;
		TriangleState m_state;
		hkUint8 m_pad78[0x80 - 0x78];
	};

protected:
	WingedEdgeStatus initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v);

	__forceinline hkBool32 calculateTriangleDataWithCheck(Triangle* t, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2)
	{
		hkVector4f e0; e0.setSub(p0, p1);
		hkVector4f e1; e1.setSub(p1, p2);
		hkVector4f normal; normal.setCross(e0, e1);
		if (normal.lengthSquared<3>().isGreaterZero())
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			const hkSimdFloat32 d = p0.dot<3>(normal);
			d.store<1>(&t->m_distanceToOrigin);
			t->m_normal = normal;
			return true;
		}
		return false;
	}

	__forceinline void resetTriangleAndVertexStates()
	{
		for (int i = 0; i < m_numTriangles; i++)
		{
			m_triangles[i].m_state = Triangle::TRIANGLE_STATE_NONE;
		}
		for (int i = 0; i < m_numVertices; i++)
		{
			m_vertex[i].m_referee = nullptr;
		}
	}

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
	Triangle* m_freeTriangle[100];
	Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1418017a0
hkcdWingedEdge::WingedEdgeStatus hkcdWingedEdge::initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v)
{
	Edge* currentEdge = edgeChain;
	for (int i = 0; i < numTriangles; i++)
	{
		if (!currentEdge)
		{
			return WINGED_EDGE_FAILED;
		}
		Triangle* currentT = newTriangles[i];
		Triangle* nextT = (i + 1 < numTriangles) ? newTriangles[i + 1] : newTriangles[0];

		currentT->m_edge[0].m_triangle = currentT;
		currentT->m_edge[0].m_next = &currentT->m_edge[1];
		currentT->m_edge[1].m_triangle = currentT;
		currentT->m_edge[1].m_next = &currentT->m_edge[2];
		currentT->m_edge[2].m_triangle = currentT;
		currentT->m_edge[2].m_next = &currentT->m_edge[0];

		Vertex* v1 = currentEdge->m_next->m_vertex;
		Vertex* v2 = currentEdge->m_vertex;
		Vertex* v3 = v;
		currentT->m_edge[0].m_vertex = v1;
		currentT->m_edge[1].m_vertex = v2;
		currentT->m_edge[2].m_vertex = v3;

		currentEdge->m_neighbour = &currentT->m_edge[0];
		currentT->m_edge[0].m_neighbour = currentEdge;
		nextT->m_edge[1].m_neighbour = &currentT->m_edge[2];
		currentT->m_edge[2].m_neighbour = &nextT->m_edge[1];

		if (!calculateTriangleDataWithCheck(currentT, v1->m_position, v2->m_position, v3->m_position))
		{
			return WINGED_EDGE_FAILED;
		}

		Edge* nextEdge = currentEdge->m_next->m_vertex->m_referee;
		currentEdge->m_next->m_vertex->m_referee = nullptr;
		currentEdge = nextEdge;
	}

	resetTriangleAndVertexStates();
	return (edgeChain != currentEdge) ? WINGED_EDGE_FAILED : WINGED_EDGE_OK;
}
}   // namespace ns_hkcdWingedEdge_initializePolytopeExpansion

// @f4 0x1418019d0
namespace ns_hkcdWingedEdge_patchInBoundaryToPointOfViewExpansion {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	enum WingedEdgeStatus
	{
		WINGED_EDGE_OK = 0,
		WINGED_EDGE_FAILED = 2
	};

	struct Triangle;
	struct Edge;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_pointAinA;
		hkcdVertex m_pointBinX;
		Edge* m_referee;
	};

	struct Edge
	{
		Vertex* m_vertex;
		Edge* m_next;
		Edge* m_neighbour;
		Triangle* m_triangle;
	};

	struct Triangle
	{
		enum TriangleState
		{
			TRIANGLE_STATE_NONE = 0
		};

		hkVector4f m_normal;
		Edge m_edge[3];
		float m_distanceToOrigin;
		TriangleState m_state;
		hkUint8 m_pad78[0x80 - 0x78];
	};

public:
	WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView);

	__forceinline WingedEdgeStatus initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v)
{
		Edge* currentEdge = edgeChain;
		for (int i = 0; i < numTriangles; i++)
		{
			if (!currentEdge)
			{
				return WINGED_EDGE_FAILED;
			}
			Triangle* currentT = newTriangles[i];
			Triangle* nextT = (i + 1 < numTriangles) ? newTriangles[i + 1] : newTriangles[0];

			currentT->m_edge[0].m_triangle = currentT;
			currentT->m_edge[0].m_next = &currentT->m_edge[1];
			currentT->m_edge[1].m_triangle = currentT;
			currentT->m_edge[1].m_next = &currentT->m_edge[2];
			currentT->m_edge[2].m_triangle = currentT;
			currentT->m_edge[2].m_next = &currentT->m_edge[0];

			Vertex* v1 = currentEdge->m_next->m_vertex;
			Vertex* v2 = currentEdge->m_vertex;
			Vertex* v3 = v;
			currentT->m_edge[0].m_vertex = v1;
			currentT->m_edge[1].m_vertex = v2;
			currentT->m_edge[2].m_vertex = v3;

			currentEdge->m_neighbour = &currentT->m_edge[0];
			currentT->m_edge[0].m_neighbour = currentEdge;
			nextT->m_edge[1].m_neighbour = &currentT->m_edge[2];
			currentT->m_edge[2].m_neighbour = &nextT->m_edge[1];

			if (!calculateTriangleDataWithCheck(currentT, v1->m_position, v2->m_position, v3->m_position))
			{
				return WINGED_EDGE_FAILED;
			}

			Edge* nextEdge = currentEdge->m_next->m_vertex->m_referee;
			currentEdge->m_next->m_vertex->m_referee = nullptr;
			currentEdge = nextEdge;
		}

		resetTriangleAndVertexStates();
		return (edgeChain != currentEdge) ? WINGED_EDGE_FAILED : WINGED_EDGE_OK;
	}

	__forceinline void allocateTriangles(Triangle** triangles, int numTriangles)
	{
		int numAllocated = 0;
		for (int f = m_numFreeTriangle - 1; numTriangles && f >= 0; f--)
		{
			triangles[numAllocated] = m_freeTriangle[f];
			m_numFreeTriangle--;
			numAllocated++;
			numTriangles--;
		}
		for (int j = 0; j < numTriangles; j++)
		{
			const int idx = m_numTriangles++;
			triangles[numAllocated++] = &m_triangles[idx];
		}
	}

	__forceinline hkBool32 calculateTriangleDataWithCheck(Triangle* t, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2)
	{
		hkVector4f e0; e0.setSub(p0, p1);
		hkVector4f e1; e1.setSub(p1, p2);
		hkVector4f normal; normal.setCross(e0, e1);
		if (normal.lengthSquared<3>().isGreaterZero())
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			const hkSimdFloat32 d = p0.dot<3>(normal);
			d.store<1>(&t->m_distanceToOrigin);
			t->m_normal = normal;
			return true;
		}
		return false;
	}

	__forceinline void resetTriangleAndVertexStates()
	{
		for (int i = 0; i < m_numTriangles; i++)
		{
			m_triangles[i].m_state = Triangle::TRIANGLE_STATE_NONE;
		}
		for (int i = 0; i < m_numVertices; i++)
		{
			m_vertex[i].m_referee = nullptr;
		}
	}

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
	Triangle* m_freeTriangle[100];
	Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1418019d0
hkcdWingedEdge::WingedEdgeStatus hkcdWingedEdge::patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView)
{
	Triangle* newTriangles[100];
	allocateTriangles(newTriangles, chainLength);
	WingedEdgeStatus status = initializePolytopeExpansion(newTriangles, chainLength, edgeChain, pointOfView);
	return status;
}
}   // namespace ns_hkcdWingedEdge_patchInBoundaryToPointOfViewExpansion

// @f4 0x141801c80
namespace ns_hkcdCvxCvxDistByHeuristicSamplingSample_performSample {
class Quad
{
public:
    void operator=(const Quad& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class SupportPoint : public Quad
{
};

class Transform;

class ShapeInterface
{
public:
    virtual void unk00() const = 0;
    virtual void unk08(const void* shapeA, const Quad& directionA, const void* shapeB,
                                       const Transform& aTb, SupportPoint& vertexAinA,
                                       SupportPoint& vertexBinB, Quad& vertexBinA) const = 0;
};

struct Sample
{
    SupportPoint m_vertexAinA;
    SupportPoint m_vertexBinB;
    Quad m_separatingNormalA;
};

// src: PC_PDB_2019 0x141801c80
void hkcdCvxCvxDistByHeuristicSamplingSample_performSample(Sample* self, const ShapeInterface* shapeInterface, const void* shapeA,
                   const void* shapeB, const Transform& aTb, const Quad& direction)
{
    Quad negDir;
    negDir.m_quad = _mm_xor_ps(direction.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));
    SupportPoint vertexAinA;
    SupportPoint vertexBinB;
    Quad vertexBinA;
    shapeInterface->unk08(shapeA, negDir, shapeB, aTb, vertexAinA, vertexBinB, vertexBinA);
    __m128 diffInA = _mm_sub_ps(vertexAinA.m_quad, vertexBinA.m_quad);
    __m128 x2 = _mm_mul_ps(diffInA, direction.m_quad);
    __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
    __m128 z = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 dist = _mm_add_ps(z, xySum);
    __m128 w = _mm_shuffle_ps(self->m_separatingNormalA.m_quad, self->m_separatingNormalA.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    if (_mm_ucomigt_ss(dist, w))
    {
        self->m_separatingNormalA.m_quad = _mm_shuffle_ps(direction.m_quad, _mm_unpackhi_ps(direction.m_quad, dist), _MM_SHUFFLE(3, 0, 1, 0));
        self->m_vertexAinA = vertexAinA;
        self->m_vertexBinB = vertexBinB;
    }
}
}   // namespace ns_hkcdCvxCvxDistByHeuristicSamplingSample_performSample
