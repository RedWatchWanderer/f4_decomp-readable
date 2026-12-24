// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fb9460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_pointTriangleDistance_VectorCode {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f clampVector;
extern const hkVector4f maxVector_hclLandscapeUtil;
extern const hkSimdFloat32 maxLength_hclLandscapeUtil;

struct TriangleCache
{
	hkVector4f m_e01;
	hkVector4f m_e02;
	hkVector4f m_e12;
	hkVector4f m_normal;
	hkVector4f m_lengths;
	hkVector4f m_b0;
	hkVector4f m_b1;
	hkVector4f m_b2;
};

// src: PC_PDB_2019 0x141fb9460
void pointTriangleDistance_VectorCode(const hkVector4f& pos, const hkVector4f* __restrict v, const TriangleCache& cache,
	hkVector4f& normalDists, hkVector4f& posAndDistanceOut)
{
	const hkVector4f v0 = v[0];
	hkVector4f d0; d0.setSub(pos, v0);
	hkVector4f d1; d1.setSub(pos, v[1]);

	hkVector4fUtil::dot3_4vs4(cache.m_e01, d0, cache.m_e02, d0, cache.m_e12, d1, cache.m_normal, d0, normalDists);

	hkVector4f sideDists;
	hkVector4fUtil::dot3_3vs3(cache.m_b0, d0, cache.m_b1, d0, cache.m_b2, d1, sideDists);
	sideDists.zeroComponent<3>();

	hkVector4f maxParams; maxParams.setXYZ_W(cache.m_lengths, maxLength_hclLandscapeUtil);
	hkVector4f params; params.setMax(normalDists, clampVector);
	params.setMin(params, maxParams);

	hkVector4f p0; p0.setAddMul(v0, cache.m_e01, params.getComponent<0>());
	hkVector4f p1; p1.setAddMul(v0, cache.m_e02, params.getComponent<1>());
	hkVector4f p2; p2.setAddMul(v[1], cache.m_e12, params.getComponent<2>());
	hkVector4f p3; p3.setSubMul(pos, cache.m_normal, params.getComponent<3>());

	hkVector4f e0; e0.setSub(p0, pos);
	hkVector4f e1; e1.setSub(p1, pos);
	hkVector4f e2; e2.setSub(p2, pos);
	hkVector4f e3; e3.setSub(p3, pos);
	hkVector4f distances;
	hkVector4fUtil::dot3_4vs4(e0, e0, e1, e1, e2, e2, e3, e3, distances);

	hkVector4f dist0; dist0.setBroadcast<0>(distances);
	hkVector4f dist1; dist1.setBroadcast<1>(distances);
	hkVector4f dist2; dist2.setBroadcast<2>(distances);
	hkVector4f dist3; dist3.setBroadcast<3>(distances);

	p3.setW(dist3);
	const hkVector4fComparison inside = sideDists.horizontalMax<4>().lessEqualZero();
	// Q14: match Havok select mask/register reuse
	dist3.m_quad = _mm_or_ps(_mm_and_ps(dist3.m_quad, inside.m_mask), _mm_andnot_ps(inside.m_mask, maxVector_hclLandscapeUtil.m_quad));

	const hkVector4fComparison use0 = dist0.less(dist1);
	const hkVector4fComparison use2 = dist2.less(dist3);
	hkVector4f best01; best01.m_quad = _mm_or_ps(_mm_andnot_ps(use0.m_mask, dist1.m_quad), _mm_and_ps(use0.m_mask, dist0.m_quad));
	const __m128& mask2 = use2.m_mask;
	const __m128& val2 = dist2.m_quad;
	const __m128& val3 = dist3.m_quad;
	hkVector4f best23; best23.m_quad = hkVector4_AdvancedInterface::quadSelect(mask2, val2, val3);
	const hkVector4fComparison use01 = best01.less(best23);

	p0.setW(dist0);
	p1.setW(dist1);
	p2.setW(dist2);
	hkVector4f r01; r01.setSelect(use0, p0, p1);
	hkVector4f r23; r23.setSelect(use2, p2, p3);
	posAndDistanceOut.setSelect(use01, r01, r23);
}
}   // namespace ns_pointTriangleDistance_VectorCode
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fb9730
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndTriangles {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclCollisionTriangles {
public:
    struct Triangle {
        hkVector4f m_a, m_b, m_c;
    };
};

extern const hkSimdFloat32 xmm_38d1b71738d1b71738d1b71738d1b717, g_vectorfConstants_4_m128_f32_0, g_vectorfConstants_3_m128_f32_0;
extern const hkVector4f clampVector;
extern const hkSimdFloat32 maxLength_hclLandscapeUtil, maxVector_hclLandscapeUtil;
extern const float real_4b38aa3b, real_4e7ddeae;

class ParticleTriangleIterator {
    int m_flipped;
    const hkAabb16 *__restrict m_current, *__restrict m_other;
    const hkAabb16 *__restrict m_particles, *__restrict m_triangles;
    int m_numParticles, m_numTriangles;

    static __forceinline unsigned yz(const unsigned short *bounds) {
        return *reinterpret_cast<const unsigned *>(&bounds[1]);
    }

    __forceinline void selectRange() {
        m_flipped = m_particles->m_min[0] > m_triangles->m_min[0];
        if (m_flipped) {
            m_current = m_triangles;
            m_other = m_particles;
        } else {
            m_current = m_particles;
            m_other = m_triangles;
        }
    }

    __forceinline void findOverlap() {
        const hkAabb16 *other = m_other;
        const hkAabb16 *current = m_current;
        int flipped = m_flipped;
        do {
            while (other->m_min[0] < current->m_max[0]) {
                unsigned lower = yz(other->m_max) - yz(current->m_min);
                unsigned upper = yz(current->m_max) - yz(other->m_min);
                if (!((upper | lower) & 0x80008000u)) {
                    m_current = current;
                    m_other = other;
                    m_flipped = flipped;
                    return;
                }
                ++other;
            }
            ++(flipped ? m_triangles : m_particles);
            --(flipped ? m_numTriangles : m_numParticles);
            flipped = m_particles->m_min[0] > m_triangles->m_min[0];
            if (flipped) {
                current = m_triangles;
                other = m_particles;
            } else {
                current = m_particles;
                other = m_triangles;
            }
        } while (isValid());
    }

public:
    __forceinline ParticleTriangleIterator(const hkAabb16 *particles, int numParticles,
                                            const hkAabb16 *triangles, int numTriangles)
        : m_particles(particles), m_triangles(triangles),
          m_numParticles(numParticles), m_numTriangles(numTriangles) {
        selectRange();
        findOverlap();
    }

    __forceinline bool isValid() const { return m_numParticles > 0 && m_numTriangles > 0; }
    __forceinline void next() {
        ++m_other;
        findOverlap();
    }
    __forceinline void getKeys(unsigned &particle, unsigned &triangle) const {
        const hkAabb16 *p, *t;
        if (m_flipped) {
            p = m_other;
            t = m_triangles;
        } else {
            p = m_particles;
            t = m_other;
        }
        triangle = t->m_key;
        particle = p->m_key;
    }
};

static __forceinline float contactWeight(float exponent) {
    union { int bits; float weight; } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * real_4b38aa3b + real_4e7ddeae);
    return result.weight;
}

struct TriangleCache {
    unsigned lastTriangle;
    hkVector4f ab, ac, bc, normal, sideAB, sideAC, sideBC, lengths;
    hkSimdFloat32 areaWeight;
    __forceinline TriangleCache() : lastTriangle(~0u) {
        ab.setZero();
        ac.setZero();
        bc.setZero();
        normal.setZero();
        lengths.setZero();
        sideAB.setZero();
        sideAC.setZero();
        sideBC.setZero();
        areaWeight = g_vectorfConstants_3_m128_f32_0;
    }
    __forceinline void update(const hclCollisionTriangles::Triangle &triangle, unsigned triangleIndex,
                  const hkSimdFloat32 &areaLimit, const hkSimdFloat32 &invAreaLimit) {
        if (lastTriangle != triangleIndex) {
            ab.setSub(triangle.m_b, triangle.m_a);
            ac.setSub(triangle.m_c, triangle.m_a);
            bc.setSub(triangle.m_c, triangle.m_b);
            normal.setCross(ab, bc);
            hkVector4f squared, inverse;
            hkVector4Util::dot3_4vs4(ab, ab, ac, ac, bc, bc, normal, normal, squared);
            inverse.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(squared);
            lengths.setMul(squared, inverse);
            ab.mul(inverse.getComponent<0>());
            ac.mul(inverse.getComponent<1>());
            bc.mul(inverse.getComponent<2>());
            normal.mul(inverse.getComponent<3>());
            sideAB.setCross(ab, normal);
            sideAC.setCross(normal, ac);
            sideBC.setCross(bc, normal);
            areaWeight.setMin(lengths.getComponent<3>(), areaLimit);
            areaWeight.mul(invAreaLimit);
            lastTriangle = triangleIndex;
        }
    }
};

// src: PC_PDB_2019 0x141fb9730
void collideParticlesAndTriangles(const hkVector4f *__restrict particlePositions,
    const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
    hkAabb16 *__restrict particleAabbs, const hclCollisionTriangles::Triangle *__restrict triangles,
    int numTriangles, const hkAabb16 *__restrict triangleAabbs, const hkSimdFloat32 &radius,
    hkVector4f *__restrict contactPlanes) {
    const hkSimdFloat32 radiusSq = radius * radius + xmm_38d1b71738d1b71738d1b71738d1b717;
    const hkSimdFloat32 areaLimit = radiusSq * g_vectorfConstants_4_m128_f32_0;
    hkSimdFloat32 invAreaLimit;
    invAreaLimit.setReciprocal(areaLimit);
    const hkSimdFloat32 scale = -g_vectorfConstants_4_m128_f32_0 / radiusSq;
    TriangleCache cache;
    ParticleTriangleIterator iter(particleAabbs, numActiveParticles, triangleAabbs, numTriangles);
    for (; iter.isValid(); iter.next()) {
        unsigned particleIndex, triangleIndex;
        iter.getKeys(particleIndex, triangleIndex);
        const hclCollisionTriangles::Triangle triangle = triangles[triangleIndex];
        cache.update(triangle, triangleIndex, areaLimit, invAreaLimit);
        const hkVector4f &position = particlePositions[particleIndex];
        hkVector4f fromA, fromB, projection, sides;
        fromA.setSub(position, triangle.m_a);
        fromB.setSub(position, triangle.m_b);
        hkVector4Util::dot3_4vs4(cache.ab, fromA, cache.ac, fromA, cache.bc, fromB, cache.normal, fromA, projection);
        hkVector4Util::dot3_3vs3(cache.sideAB, fromA, cache.sideAC, fromA, cache.sideBC, fromB, sides);
        sides.setXYZ_0(sides);
        hkVector4f upper, clamped;
        upper.setXYZ_W(cache.lengths, maxLength_hclLandscapeUtil);
        clamped.setMax(projection, clampVector);
        clamped.setMin(clamped, upper);
        hkVector4f onAB, onAC, onBC, onFace;
        onAB.setAddMul(triangle.m_a, cache.ab, clamped.getComponent<0>());
        onAC.setAddMul(triangle.m_a, cache.ac, clamped.getComponent<1>());
        onBC.setAddMul(triangle.m_b, cache.bc, clamped.getComponent<2>());
        onFace.setSubMul(position, cache.normal, clamped.getComponent<3>());

        hkVector4f dAB, dAC, dBC, dFace, distances;
        dAB.setSub(onAB, position);
        dAC.setSub(onAC, position);
        dBC.setSub(onBC, position);
        dFace.setSub(onFace, position);
        hkVector4Util::dot3_4vs4(dAB, dAB, dAC, dAC, dBC, dBC, dFace, dFace, distances);
        const hkSimdFloat32 distAB = distances.getComponent<0>();
        const hkSimdFloat32 distAC = distances.getComponent<1>();
        const hkSimdFloat32 distBC = distances.getComponent<2>();
        hkSimdFloat32 distFace;
        distFace = distances.getComponent<3>();
        onAB.setW(distAB);
        onAC.setW(distAC);
        onBC.setW(distBC);
        onFace.setW(distFace);
        distFace.setSelect(sides.horizontalMax<4>().lessEqualZero(), distFace, maxVector_hclLandscapeUtil);
        const hkVector4fComparison first = distAB.less(distAC);
        const hkVector4fComparison second = distBC.less(distFace);
        hkSimdFloat32 firstDistance, secondDistance;
        firstDistance.setSelect(first, distAB, distAC);
        secondDistance.setSelect(second, distBC, distFace);
        hkVector4f firstPoint, secondPoint, closest;
        firstPoint.setSelect(first, onAB, onAC);
        secondPoint.setSelect(second, onBC, onFace);
        closest.setSelect(firstDistance.less(secondDistance), firstPoint, secondPoint);
        const float contribution = contactWeight((closest.getComponent<3>() * scale).getReal());
        hkVector4f plane;
        plane.setXYZ_W(cache.normal, -projection.getComponent<3>());
        hkSimdFloat32 weight;
        weight.load<1>(&contribution);
        contactPlanes[particleIndex].addMul(plane, weight * cache.areaWeight);
    }
}
}   // namespace ns_collideParticlesAndTriangles
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fba850
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclConvexGeometryShape {
// src: PC_PDB_2019 0x141fba850
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape
{
public:
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) hkUint8 m_buffer[512];
	};
};

class hclCollisionConvexes
{
public:
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclConvexGeometryShape : public hclShape
{
public:
	hclConvexGeometryShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& tolerance, unsigned short particleIndex, hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const;
	void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& tolerance, const unsigned short* const particleIndices, hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
	{
		hkSimdFloat32 d0, d1, d2, d3;
		getClosestPoint(positions[0], tolerance.getComponent<0>(), particleIndices[0], closestPoints[0], normals[0], d0);
		getClosestPoint(positions[1], tolerance.getComponent<1>(), particleIndices[1], closestPoints[1], normals[1], d1);
		getClosestPoint(positions[2], tolerance.getComponent<2>(), particleIndices[2], closestPoints[2], normals[2], d2);
		getClosestPoint(positions[3], tolerance.getComponent<3>(), particleIndices[3], closestPoints[3], normals[3], d3);
		distances.set(d0, d1, d2, d3);
	}
};

// game's Havok hkMath::fastExp: clamps at -87 (about ln FLT_MIN) and pre-combines the constants; kit prelude text differs
static inline hkFloat32 fastExp(hkFloat32 x)
{
	const hkFloat32 clamped = hkMath::max2(-87.0f, x);
	union { float f; int i; } u;
	u.i = (int)(12102203*clamped + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdReal factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(-hkSimdReal::getConstant<HK_QUADREAL_2>(), radius * radius + hkSimdReal(1e-4f));

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);

	hkMxSinglef<4> zero; zero.setZero();

	const int numSimdParticles = numActiveParticles - (numActiveParticles % 4);
	for (int i = 0; i < numSimdParticles; i += 4)
	{
		hkMxVectorf<4> normals;
		hkUint16 particleIndex[4];
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkMxVectorf<4> poss; poss.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
		poss.setW(zero);

		hkVector4f dists;
		hkMxVectorf<4> curs = poss;
		normals.setZero();

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		shape->getClosestPoint4(poss.m_vec.v, tolerance, particleIndex, curs.m_vec.v, normals.m_vec.v, dists);

		dists.mul(dists);
		dists.mul(factor);

		hkMxRealf<4> weights;
		weights.m_real.r[0] = hkSimdReal::fromFloat(fastExp(dists.getComponent<0>().getReal()));
		weights.m_real.r[1] = hkSimdReal::fromFloat(fastExp(dists.getComponent<1>().getReal()));
		weights.m_real.r[2] = hkSimdReal::fromFloat(fastExp(dists.getComponent<2>().getReal()));
		weights.m_real.r[3] = hkSimdReal::fromFloat(fastExp(dists.getComponent<3>().getReal()));

		hkMxVectorf<4> diffs; diffs.setSub(curs, poss);
		hkVector4f dots; hkVector4fUtil::dot3_4vs4(normals.m_vec.v[0], diffs.m_vec.v[0], normals.m_vec.v[1], diffs.m_vec.v[1], normals.m_vec.v[2], diffs.m_vec.v[2], normals.m_vec.v[3], diffs.m_vec.v[3], dots);
		normals.setW(hkMxRealf<4>(dots));
		normals.mul(weights);

		contactPlanes[particleIndex[0]].add(normals.m_vec.v[0]);
		contactPlanes[particleIndex[1]].add(normals.m_vec.v[1]);
		contactPlanes[particleIndex[2]].add(normals.m_vec.v[2]);
		contactPlanes[particleIndex[3]].add(normals.m_vec.v[3]);
	}

	for (int i = numSimdParticles; i < numActiveParticles; i++)
	{
		const hkUint16 index = particleAabbs[i].m_key;
		const hkVector4f& particlePos = particlePositions[index];
		hkVector4f pos; pos.setXYZ_0(particlePos);
		hkVector4f normal; normal.setZero();
		hkSimdReal dist;
		hkVector4f cur = pos;
		shape->getClosestPoint(pos, collisionTolerance, index, cur, normal, dist);

		dist = dist * dist * factor;
		hkVector4f diff; diff.setSub(cur, pos);
		hkVector4f contactPlane; contactPlane.setXYZ_W(normal, diff.dot<3>(normal));
		contactPlane.mul(hkSimdReal(fastExp(dist.getReal())));
		contactPlanes[index].add(contactPlane);
	}
}

template void collideParticlesAndConvex<hclConvexGeometryShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace ns_collideParticlesAndConvex_hclConvexGeometryShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbaf80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclConvexHeightFieldShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape {
  public:
    struct hclShapeBufferStorage {
        hkVector4f m_storage[32];
    };
};

class hclConvexHeightFieldShape : public hclShape {
  public:
    hclConvexHeightFieldShape *createTransformedShape(const hkTransformf &,
                                                      hclShape::hclShapeBufferStorage &) const;
    void getClosestPoint4(const hkVector4f *const, const hkVector4f &, const unsigned short *const,
                          hkVector4f *const, hkVector4f *const, hkVector4f &) const;
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, unsigned short, hkVector4f &,
                         hkVector4f &, hkSimdFloat32 &) const;
};

class hclCollisionConvexes {
  public:
    struct Convex {
        const hclShape *m_convex;
        hkTransformf m_transform;
    };
};

extern const hkSimdFloat32 xmm_38d1b71738d1b71738d1b71738d1b717;

static __forceinline float contactWeight(float exponent) {
    union {
        int bits;
        float weight;
    } result;
    result.bits = static_cast<int>(hkMath::max2(-87.0f, exponent) * 12102203.0f + 1064807296.0f);
    return result.weight;
}

static __forceinline hkSimdFloat32 broadcastWeight(float exponent) {
    hkSimdFloat32 weight;
    const float f = contactWeight(exponent);
    weight.m_real = _mm_set1_ps(f);
    return weight;
}

// src: PC_PDB_2019 0x141fbaf80
template <class Shape>
void collideParticlesAndConvex(const hkVector4f *__restrict particlePositions,
                               const hkVector4f *__restrict prevParticlePositions, int numActiveParticles,
                               hkAabb16 *__restrict particleAabbs, const hclCollisionConvexes::Convex *convex,
                               const hkSimdFloat32 &radius, const hkSimdFloat32 &collisionTolerance,
                               hkVector4f *__restrict contactPlanes) {
    hclShape::hclShapeBufferStorage buffer;
    const hkSimdFloat32 scale =
        -hkSimdFloat32::getConstant<HK_QUADREAL_2>() / (radius * radius + xmm_38d1b71738d1b71738d1b71738d1b717);
    const Shape *shape =
        static_cast<const Shape *>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);
    const int groupEnd = numActiveParticles - numActiveParticles % 4;
    int i = 0;
    for (; i < groupEnd; i += 4) {
        unsigned short particleIndex[4];
        hkVector4f dists, tolerance;
        hkMxVectorf<4> curs;
        hkMxVectorf<4> poss;
        hkMxVectorf<4> normals;
        particleIndex[0] = particleAabbs[i + 0].m_key;
        particleIndex[1] = particleAabbs[i + 1].m_key;
        particleIndex[2] = particleAabbs[i + 2].m_key;
        particleIndex[3] = particleAabbs[i + 3].m_key;
        curs.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
        hkMxSinglef<4> zero;
        zero.setZero();
        curs.setW(zero);
        poss = curs;
        normals.m_vec.v[0].setZero();
        normals.m_vec.v[1].setZero();
        normals.m_vec.v[2].setZero();
        normals.m_vec.v[3].setZero();
        tolerance.setAll(collisionTolerance);
        shape->getClosestPoint4(curs.m_vec.v, tolerance, particleIndex, poss.m_vec.v, normals.m_vec.v, dists);
        dists.mul(dists);
        dists.mul(scale);
        hkMxRealf<4> weights;
        weights.setReal<0>(broadcastWeight(dists.getComponent<0>().getReal()));
        weights.setReal<1>(broadcastWeight(dists.getComponent<1>().getReal()));
        weights.setReal<2>(broadcastWeight(dists.getComponent<2>().getReal()));
        weights.setReal<3>(broadcastWeight(dists.getComponent<3>().getReal()));
        hkMxVectorf<4> offsets;
        hkVector4f depths;
        offsets.setSub(poss, curs);
        hkVector4Util::dot3_4vs4(offsets.getVector<0>(), normals.getVector<0>(), offsets.getVector<1>(),
                                 normals.getVector<1>(), offsets.getVector<2>(), normals.getVector<2>(),
                                 offsets.getVector<3>(), normals.getVector<3>(), depths);
        hkMxRealf<4> planeDists;
        planeDists.setBroadcast(depths);
        normals.setW(planeDists);

        normals.m_vec.v[0].mul(weights.getReal<0>());
        hkVector4f &plane0 = contactPlanes[particleIndex[0]];
        normals.m_vec.v[1].mul(weights.getReal<1>());
        normals.m_vec.v[2].mul(weights.getReal<2>());
        normals.m_vec.v[3].mul(weights.getReal<3>());
        plane0.add(normals.getVector<0>());
        contactPlanes[particleIndex[1]].add(normals.getVector<1>());
        contactPlanes[particleIndex[2]].add(normals.getVector<2>());
        contactPlanes[particleIndex[3]].add(normals.getVector<3>());
    }
    for (i = groupEnd; i < numActiveParticles; ++i) {
        unsigned short particleIndex = particleAabbs[i].m_key;
        hkSimdFloat32 dist;
        hkVector4f cur;
        const hkVector4f &position = particlePositions[particleIndex];
        cur.setXYZ_0(position);
        hkVector4f pos = cur;
        hkVector4f normal;
        normal.setZero();
        shape->getClosestPoint(cur, collisionTolerance, particleIndex, pos, normal, dist);
        dist = dist * dist * scale;
        hkVector4f weight;
        weight.setAll(contactWeight(dist.getReal()));
        hkVector4f offset;
        offset.setSub(pos, cur);
        hkVector4f plane = normal;
        plane.setW(offset.dot<3>(normal));
        plane.mul(weight);
        contactPlanes[particleIndex].add(plane);
    }
}

template void collideParticlesAndConvex<hclConvexHeightFieldShape>(
    const hkVector4f *__restrict, const hkVector4f *__restrict, int, hkAabb16 *__restrict,
    const hclCollisionConvexes::Convex *, const hkSimdFloat32 &, const hkSimdFloat32 &,
    hkVector4f *__restrict);
}   // namespace ns_collideParticlesAndConvex_hclConvexHeightFieldShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbb5b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclConvexPlanesShape {
// src: PC_PDB_2019 0x141fbb5b0
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape
{
public:
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) hkUint8 m_buffer[512];
	};
};

class hclCollisionConvexes
{
public:
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclConvexPlanesShape : public hclShape
{
public:
	hclConvexPlanesShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& tolerance, unsigned short particleIndex, hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const;
	void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& tolerance, const unsigned short* const particleIndices, hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
	{
		hkSimdFloat32 d0, d1, d2, d3;
		getClosestPoint(positions[0], tolerance.getComponent<0>(), particleIndices[0], closestPoints[0], normals[0], d0);
		getClosestPoint(positions[1], tolerance.getComponent<1>(), particleIndices[1], closestPoints[1], normals[1], d1);
		getClosestPoint(positions[2], tolerance.getComponent<2>(), particleIndices[2], closestPoints[2], normals[2], d2);
		getClosestPoint(positions[3], tolerance.getComponent<3>(), particleIndices[3], closestPoints[3], normals[3], d3);
		distances.set(d0, d1, d2, d3);
	}
};

// game's Havok hkMath::fastExp: clamps at -87 (about ln FLT_MIN) and pre-combines the constants; kit prelude text differs
static inline hkFloat32 fastExp(hkFloat32 x)
{
	const hkFloat32 clamped = hkMath::max2(-87.0f, x);
	union { float f; int i; } u;
	u.i = (int)(12102203*clamped + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdReal factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(-hkSimdReal::getConstant<HK_QUADREAL_2>(), radius * radius + hkSimdReal(1e-4f));

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);

	hkMxSinglef<4> zero; zero.setZero();

	const int numSimdParticles = numActiveParticles - (numActiveParticles % 4);
	for (int i = 0; i < numSimdParticles; i += 4)
	{
		hkMxVectorf<4> normals;
		hkUint16 particleIndex[4];
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkMxVectorf<4> poss; poss.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
		poss.setW(zero);

		hkVector4f dists;
		hkMxVectorf<4> curs = poss;
		normals.setZero();

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		shape->getClosestPoint4(poss.m_vec.v, tolerance, particleIndex, curs.m_vec.v, normals.m_vec.v, dists);

		dists.mul(dists);
		dists.mul(factor);

		hkMxRealf<4> weights;
		weights.m_real.r[0] = hkSimdReal::fromFloat(fastExp(dists.getComponent<0>().getReal()));
		weights.m_real.r[1] = hkSimdReal::fromFloat(fastExp(dists.getComponent<1>().getReal()));
		weights.m_real.r[2] = hkSimdReal::fromFloat(fastExp(dists.getComponent<2>().getReal()));
		weights.m_real.r[3] = hkSimdReal::fromFloat(fastExp(dists.getComponent<3>().getReal()));

		hkMxVectorf<4> diffs; diffs.setSub(curs, poss);
		hkVector4f dots; hkVector4fUtil::dot3_4vs4(normals.m_vec.v[0], diffs.m_vec.v[0], normals.m_vec.v[1], diffs.m_vec.v[1], normals.m_vec.v[2], diffs.m_vec.v[2], normals.m_vec.v[3], diffs.m_vec.v[3], dots);
		normals.setW(hkMxRealf<4>(dots));
		normals.mul(weights);

		contactPlanes[particleIndex[0]].add(normals.m_vec.v[0]);
		contactPlanes[particleIndex[1]].add(normals.m_vec.v[1]);
		contactPlanes[particleIndex[2]].add(normals.m_vec.v[2]);
		contactPlanes[particleIndex[3]].add(normals.m_vec.v[3]);
	}

	for (int i = numSimdParticles; i < numActiveParticles; i++)
	{
		const hkUint16 index = particleAabbs[i].m_key;
		const hkVector4f& particlePos = particlePositions[index];
		hkVector4f pos; pos.setXYZ_0(particlePos);
		hkVector4f normal; normal.setZero();
		hkSimdReal dist;
		hkVector4f cur = pos;
		shape->getClosestPoint(pos, collisionTolerance, index, cur, normal, dist);

		dist = dist * dist * factor;
		hkVector4f diff; diff.setSub(cur, pos);
		hkVector4f contactPlane; contactPlane.setXYZ_W(normal, diff.dot<3>(normal));
		contactPlane.mul(hkSimdReal(fastExp(dist.getReal())));
		contactPlanes[index].add(contactPlane);
	}
}

template void collideParticlesAndConvex<hclConvexPlanesShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace ns_collideParticlesAndConvex_hclConvexPlanesShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbcaf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclTaperedCapsuleShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkQuadFloat32 xmm_38d1b71738d1b71738d1b71738d1b717;   // 1e-4 in all four lanes

struct hclShape
{
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) char m_storage[512];
	};
};

struct hclCollisionConvexes
{
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclTaperedCapsuleShape : public hclShape
{
public:
	hclTaperedCapsuleShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;

	void getClosestPoint(const hkVector4f& pos, const hkSimdFloat32& tolerance, unsigned short particleIndex,
		hkVector4f& point, hkVector4f& normal, hkSimdFloat32& dist) const;

	void getClosestPoint4(const hkVector4f positions[4], const hkVector4f& tolerance, const unsigned short particleIndices[4],
		hkVector4f points[4], hkVector4f normals[4], hkVector4f& dists) const;
};

// exp(x) for x clamped at -87, with the bias constants folded into one
static inline hkFloat32 computeFactor(hkFloat32 x)
{
	const hkFloat32 v = hkMath::max2(-87.0f, x);
	union { float f; int i; } u; u.i = (int)(12102203 * v + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdFloat32 eps; eps.m_real = xmm_38d1b71738d1b71738d1b71738d1b717;
	const hkSimdFloat32 radiusSquared = radius * radius + eps;
	hkSimdFloat32 zero; zero.setZero();
	const hkSimdFloat32 negTwo = zero - hkSimdFloat32::getConstant<HK_QUADREAL_2>();
	hkSimdFloat32 invRadiusSquared; invRadiusSquared.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(radiusSquared);
	hkSimdFloat32 scale = negTwo; scale.mul(invRadiusSquared);

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);


	const int numGrouped = numActiveParticles - numActiveParticles % 4;
	for (int i = 0; i < numGrouped; i += 4)
	{
		unsigned short particleIndex[4];
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkVector4f poss[4];
		poss[0] = *hkAddByteOffsetConst(particlePositions, particleIndex[0] * hkUint32(sizeof(hkVector4f)));
		poss[1] = *hkAddByteOffsetConst(particlePositions, particleIndex[1] * hkUint32(sizeof(hkVector4f)));
		poss[2] = *hkAddByteOffsetConst(particlePositions, particleIndex[2] * hkUint32(sizeof(hkVector4f)));
		poss[3] = *hkAddByteOffsetConst(particlePositions, particleIndex[3] * hkUint32(sizeof(hkVector4f)));
		poss[0].setW(zero);
		poss[1].setW(zero);
		poss[2].setW(zero);
		poss[3].setW(zero);

		hkVector4f curs[4];
		curs[0] = poss[0];
		curs[1] = poss[1];
		curs[2] = poss[2];
		curs[3] = poss[3];

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		hkVector4f normals[4];
		normals[0].setZero();
		normals[1].setZero();
		normals[2].setZero();
		normals[3].setZero();
		hkVector4f dists;
		shape->getClosestPoint4(poss, tolerance, particleIndex, curs, normals, dists);

		dists.mul(dists);
		dists.mul(scale);

		const hkSimdFloat32 f0 = hkSimdFloat32::fromFloat(computeFactor(dists.getComponent<0>().getReal()));
		hkVector4f f1; f1.setAll(computeFactor(dists.getComponent<1>().getReal()));
		hkVector4f f2; f2.setAll(computeFactor(dists.getComponent<2>().getReal()));
		hkVector4f f3; f3.setAll(computeFactor(dists.getComponent<3>().getReal()));

		hkVector4f deltas[4];
		deltas[0].setSub(curs[0], poss[0]);
		deltas[1].setSub(curs[1], poss[1]);
		deltas[2].setSub(curs[2], poss[2]);
		deltas[3].setSub(curs[3], poss[3]);
		hkVector4f dots;
		hkVector4Util::dot3_4vs4(deltas[0], normals[0], deltas[1], normals[1], deltas[2], normals[2], deltas[3], normals[3], dots);

		hkSimdFloat32 offsets[4] = { dots.getComponent<0>(), dots.getComponent<1>(), dots.getComponent<2>(), dots.getComponent<3>() };
		normals[0].setW(offsets[0]);
		normals[1].setW(offsets[1]);
		normals[2].setW(offsets[2]);
		normals[3].setW(offsets[3]);
		normals[0].mul(f0);
		normals[1].mul(f1);
		normals[2].mul(f2);
		normals[3].mul(f3);

		contactPlanes[particleIndex[0]].add(normals[0]);
		contactPlanes[particleIndex[1]].add(normals[1]);
		hkVector4f& plane2 = contactPlanes[particleIndex[2]];
		plane2.add(normals[2]);
		hkVector4f& plane3 = contactPlanes[particleIndex[3]];
		plane3.add(normals[3]);
	}

	for (int i = numGrouped; i < numActiveParticles; i++)
	{
		const unsigned short particleIndex = particleAabbs[i].m_key;
		const hkVector4f& position = particlePositions[particleIndex];
		hkVector4f pos; pos.setXYZ_0(position);
		hkVector4f normal; normal.setZero();
		hkSimdFloat32 dist;
		hkVector4f cur = pos;
		shape->getClosestPoint(pos, collisionTolerance, particleIndex, cur, normal, dist);

		hkVector4f diff; diff.setSub(cur, pos);
		dist = dist * dist * scale;
		hkVector4f f; f.setAll(computeFactor(dist.getReal()));
		hkVector4f plane; plane.setXYZ_W(normal, diff.dot<3>(normal));
		plane.mul(f);
		contactPlanes[particleIndex].add(plane);
	}
}

// src: PC_PDB_2019 0x141fbcaf0
template void collideParticlesAndConvex<hclTaperedCapsuleShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions,
	int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex,
	const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace ns_collideParticlesAndConvex_hclTaperedCapsuleShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
