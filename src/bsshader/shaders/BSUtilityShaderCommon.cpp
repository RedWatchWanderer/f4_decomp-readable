// Functions of bsshader/shaders/BSUtilityShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <math.h>
#include <emmintrin.h>
#include <float.h>
#include <string.h>

// @f4 0x1428ff220
namespace f4m_1428ff220 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 CalcPackedPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_1428ff220

// @f4 0x142902670
namespace ns_CellVisualizer_ctor {
// src: reasoned layouts. Umbra class and member names from the symbol map (KDTree::getLUTSize 0x1428e28f0,
// ImpTile::getTreeData 0x142904a40 returning DataArray, KDTreePointLocator 0x1429028d0); field roles from the verified
// traversal siblings 0x1429052e0 and 0x1429051c0 and the kept tree-traversal initialiser 0x1428e3180.
namespace Umbra
{
class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}

    float x;
    float y;
    float z;
};

class AABB
{
public:
    Vector3 m_min;
    Vector3 m_max;
};

class KDTree
{
public:
    KDTree() : m_numNodes(0), m_treeData(0) {}
    // Q14: the bit-vector dword count is used unsigned (the game zero-extends the shifted count for the pointer)
    KDTree(int numNodes, const uint32_t* treeData)
        : m_numNodes(numNodes), m_treeData(treeData), m_lut(treeData + (uint32_t)((numNodes * 2 + 31) >> 5))
    {
    }

    static int getLUTSize(int numNodes);

    int m_numNodes;
    const uint32_t* m_treeData;
    const uint32_t* m_lut;
};

class DataArray
{
public:
    DataArray() : m_base(0), m_offset(0), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, uint32_t offset, uint32_t elemSize, int count)
        : m_base(base), m_offset(offset), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* getPtr() const
    {
        const void* p = 0;
        if (m_offset)
            p = (const uint8_t*)m_base + m_offset;
        return p;
    }

    const void* m_base;
    uint32_t m_offset;
    uint32_t m_elemSize;
    int m_count;
};

class ImpTile
{
public:
    int getNumNodes() const { return m_treeHeader >> 5; }
    AABB getAABB() const { return m_aabb; }
    DataArray getTreeData() const
    {
        const int numNodes = getNumNodes();
        return DataArray(this, m_treeDataOffset, 4, ((numNodes * 2 + 31) >> 5) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, m_numSplitValues); }

    AABB m_aabb;
    uint32_t m_treeHeader;
    uint32_t m_treeDataOffset;
    uint32_t unk20;
    int m_numSplitValues;
    uint32_t m_splitValueOffset;
};
}

// A box on the traversal stack: bounds, node index, split side and axis, and a face mask.
struct TraversalBox
{
    TraversalBox() : nodeIndex(-1) {}

    Umbra::Vector3 minimum;
    int32_t nodeIndex;
    Umbra::Vector3 maximum;
    uint8_t side;
    uint8_t axis;
    uint8_t faceMask;
    uint8_t unk1f;
};

struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint32_t pointMask;
};

// The tree a traversal walks: the node bits and the split-plane values.
struct TreeData
{
    Umbra::KDTree tree;
    Umbra::DataArray splits;
};

struct TraversalStack
{
    // src: the kept copy of this initialiser is 0x1428e3180 (another unit)
    void init(const TreeData& data, const Umbra::AABB& bounds)
    {
        top = -1;
        this->data = data;
        if (data.tree.m_numNodes != 0)
        {
            TraversalBox root;
            root.minimum.x = bounds.m_min.x;
            root.minimum.y = bounds.m_min.y;
            root.minimum.z = bounds.m_min.z;
            root.nodeIndex = 0;
            root.maximum.x = bounds.m_max.x;
            root.maximum.y = bounds.m_max.y;
            root.maximum.z = bounds.m_max.z;
            root.side = 0;
            root.axis = data.tree.m_treeData[0] & 3;
            root.faceMask = 0x3f;
            root.unk1f = 0;
            entries[0].box = root;
            top = 0;
        }
    }

    TreeData data;
    int32_t top;
    TraversalEntry entries[40];
};

struct BoxTraversal
{
    void* unk00;
    TraversalStack stack;
    bool useInitialMask;
};

struct QueryContext;

// The tile node visualizer walked by 0x142903700: a box traversal of the tile's tree plus the tile, the query context
// and the node data value to look for.
struct NodeVisualizer : BoxTraversal
{
    NodeVisualizer(QueryContext* context, const Umbra::ImpTile* tile, uint32_t target);

    const Umbra::ImpTile* tile;
    QueryContext* context;
    uint32_t target;
};

// src: reasoned name (unknown; the constructor of the tile node visualizer walked by 0x142903700)
NodeVisualizer::NodeVisualizer(QueryContext* context, const Umbra::ImpTile* tile, uint32_t target)
    : tile(tile), context(context), target(target)
{
    const Umbra::DataArray splits = tile->getSplitValues();
    const Umbra::DataArray treeData = tile->getTreeData();
    TreeData data = {Umbra::KDTree(tile->getNumNodes(), (const uint32_t*)treeData.getPtr()), splits};
    stack.init(data, tile->getAABB());
    useInitialMask = true;
}
}   // namespace ns_CellVisualizer_ctor

// @f4 0x142902bf0
namespace ns_CellVisualizer_dtor {
// Does nothing (an empty override or callback).
void CellVisualizer_dtor()
{
}
}   // namespace ns_CellVisualizer_dtor

// @f4 0x142904c40
namespace ns_MultiPointTraverse_initialNode {
// An object with a 32-bit value at +0xC.
struct Holder
{
	void* unk00;
	int unk08;
	int m_value;  // 0C

	void MultiPointTraverse_initialNode(void* a_argument);
};

void MultiPointTraverse_filterPoints(Holder* a_holder, void* a_argument, int a_value);

// Forwarder: the object, the argument and the value at +0xC to MultiPointTraverse_filterPoints.
void Holder::MultiPointTraverse_initialNode(void* a_argument)
{
	MultiPointTraverse_filterPoints(this, a_argument, m_value);
}
}   // namespace ns_MultiPointTraverse_initialNode

// @f4 0x142906d60
namespace f4m_142906d60 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 ReducePackedPairExtrema(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142906d60

// @f4 0x14290e2a0
namespace ns_Umbra_DepthFirstRegionFinder_execute_helper {
extern __m128 Umbra_g_intScale;
extern const __m128 xmm_00000000ffffffffffffffffffffffff;

namespace Umbra
{
	typedef __m128 SIMDRegister;
	typedef __m128i SIMDRegister32;

	static inline SIMDRegister SIMDAdd(SIMDRegister a, SIMDRegister b) { return _mm_add_ps(a, b); }
	static inline SIMDRegister SIMDSub(SIMDRegister a, SIMDRegister b) { return _mm_sub_ps(a, b); }
	static inline SIMDRegister SIMDMultiply(SIMDRegister a, SIMDRegister b) { return _mm_mul_ps(a, b); }
	static inline SIMDRegister SIMDMin(SIMDRegister a, SIMDRegister b) { return _mm_min_ps(a, b); }
	static inline SIMDRegister SIMDMax(SIMDRegister a, SIMDRegister b) { return _mm_max_ps(a, b); }
	static inline SIMDRegister SIMDBitwiseAnd(SIMDRegister a, SIMDRegister b) { return _mm_and_ps(a, b); }
	static inline SIMDRegister SIMDZero() { return _mm_setzero_ps(); }
	static inline SIMDRegister SIMDLoadAligned(const float* a) { return _mm_load_ps(a); }
	static inline void SIMDStoreAligned(float* dst, SIMDRegister a) { _mm_store_ps(dst, a); }
	template <int I> static inline SIMDRegister SIMDReplicate(SIMDRegister a) { return _mm_shuffle_ps(a, a, _MM_SHUFFLE(I, I, I, I)); }
	static inline SIMDRegister SIMDIntToFloat(SIMDRegister32 a) { return _mm_cvtepi32_ps(a); }
	static inline SIMDRegister32 SIMDSet1(int a) { return _mm_set1_epi32(a); }
	static inline SIMDRegister32 SIMDSet(int a, int b, int c, int d) { return _mm_set_epi32(d, c, b, a); }

	static inline float SIMDStoreScalar(SIMDRegister a)
	{
		float f;
		_mm_store_ss(&f, a);
		return f;
	}

	static inline SIMDRegister SIMDDot4(SIMDRegister a)
	{
		return SIMDAdd(SIMDAdd(SIMDAdd(SIMDReplicate<1>(a), SIMDReplicate<0>(a)), SIMDReplicate<2>(a)), SIMDReplicate<3>(a));
	}

	template <class T>
	static inline const T& min(const T& a, const T& b)
	{
		return (a >= b) ? b : a;
	}

	class Vector3
	{
	public:
		Vector3() {}
		Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

		float& operator[](int i) { return lane[i]; }
		const float& operator[](int i) const { return lane[i]; }

		Vector3 operator-(const Vector3& o) const { return Vector3(x - o.x, y - o.y, z - o.z); }
		Vector3 operator+(const Vector3& o) const { return Vector3(x + o.x, y + o.y, z + o.z); }
		Vector3 operator*(float s) const { return Vector3(x * s, y * s, z * s); }
		Vector3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
		Vector3& operator-=(const Vector3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }

		float dot(const Vector3& o) const { return y * o.y + x * o.x + z * o.z; }
		float lengthSqr() const { return y * y + x * x + z * z; }
		float length() const { return sqrtf(lengthSqr()); }
		Vector3& normalize(float& len)
		{
			float l = length();
			len = l;
			if (l != 0.0f)
			{
				float inv = 1.0f / l;
				x *= inv;
				y *= inv;
				z *= inv;
			}
			return *this;
		}

		union
		{
			struct { float x, y, z; };
			float lane[3];
		};
	};

	// four-float SIMD vector, 16-byte aligned so it loads and stores as one aligned register
	struct __declspec(align(16)) Vector4
	{
		Vector4() { v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f; v[3] = 0.0f; }
		Vector4(const Vector3& a, float w) { v[0] = a.x; v[1] = a.y; v[2] = a.z; v[3] = w; }

		float& operator[](int i) { return v[i]; }
		const float& operator[](int i) const { return v[i]; }

		float v[4];
	};

	class Portal
	{
	public:
		bool isPolygon() const { return ((m_data >> 27) & 1) != 0; }
		int getSide() const { return (int)((m_data >> 29) & 7); }
		int getAxis() const { return getSide() >> 1; }
		int getPlaneCoord() const { return (int)(m_target & 0xffff); }
		int getMinU() const { return (int)(m_xy >> 16); }
		int getMaxU() const { return (int)(m_xy & 0xffff); }
		int getMinV() const { return (int)(m_zw >> 16); }
		int getMaxV() const { return (int)(m_zw & 0xffff); }
		uint32_t getVertexIndex() const { return m_zw >> 12; }
		int getVertexCount() const { return (int)(m_zw & 0xfff); }

		uint32_t m_data;
		uint32_t m_target;
		uint32_t m_xy;
		uint32_t m_zw;
	};

	class ImpTome
	{
	public:
		// Q14: read the y component through the value accessor to reproduce
		// the load order of a triangle-fan copy. The source vertex is unchanged.
		Vector3 getFanVertex(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			Vector3 vertex;
			vertex.x = p[i].x;
			vertex.y = getPortalVertex(i)[1];
			vertex.z = p[i].z;
			return vertex;
		}

		const Vector3* getPortalVertices() const
		{
			return reinterpret_cast<const Vector3*>(reinterpret_cast<const uint8_t*>(this) + m_portalVerticesOfs);
		}

		Vector3 getPortalVertexRaw(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			Vector3 r = p[i];
			return r;
		}

		Vector3 getPortalVertex(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			return Vector3(p[i].x, p[i].y, p[i].z);
		}

		Vector3 getBoundsMin() const { return Vector3(m_boundsMin[0], m_boundsMin[1], m_boundsMin[2]); }
		Vector3 getBoundsMax() const { return Vector3(m_boundsMax[0], m_boundsMax[1], m_boundsMax[2]); }

		uint32_t unk00;
		uint32_t unk04;
		uint32_t unk08;
		uint32_t unk0c;
		uint32_t unk10;
		float m_boundsMin[3];
		float m_boundsMax[3];
		uint32_t unk2c;
		uint32_t unk30;
		uint32_t unk34;
		uint32_t unk38;
		uint32_t unk3c;
		uint32_t unk40;
		uint32_t unk44;
		uint32_t unk48;
		uint32_t unk4c;
		uint32_t unk50;
		uint32_t unk54;
		uint32_t unk58;
		uint32_t unk5c;
		uint32_t unk60;
		uint32_t unk64;
		uint32_t unk68;
		uint32_t unk6c;
		uint32_t m_portalVerticesOfs;
	};

	static inline float unquantize(int v)
	{
		return SIMDStoreScalar(SIMDMultiply(SIMDIntToFloat(SIMDSet1(v)), Umbra_g_intScale));
	}

	static inline SIMDRegister unquantize4(int a, int b, int c, int d)
	{
		return SIMDMultiply(SIMDIntToFloat(SIMDSet(a, b, c, d)), Umbra_g_intScale);
	}

	class MappedTome
	{
	public:
		bool intersectPortalSphere(const Portal& portal, const Vector3& point, float radius, float* insideDist, float* outsideDist) const;

		uint64_t unk00;
		uint64_t unk08;
		const ImpTome* m_tome;
	};
}

// Q14: same-unit point-to-triangle squared distance, reconstructed from the local call target.
// The helper uses an absolute determinant and rejects degenerate triangles.
// It is included for the call's register usage. Only intersectPortalSphere is claimed here.
// @f4-second-body 0x14290f570
static float Umbra_DepthFirstRegionFinder_execute_helper_2(const Umbra::Vector3& point, const Umbra::Vector3& v0, const Umbra::Vector3& v1, const Umbra::Vector3& v2)
{
	Umbra::Vector3 diff = v0 - point;
	Umbra::Vector3 edge0 = v1 - v0;
	Umbra::Vector3 edge1 = v2 - v0;
	float a00 = edge0.dot(edge0);
	float a01 = edge0.dot(edge1);
	float a11 = edge1.dot(edge1);
	float b0 = diff.dot(edge0);
	float b1 = diff.dot(edge1);
	float c = diff.dot(diff);
	float det = fabsf(a00 * a11 - a01 * a01);
	float s = a01 * b1 - a11 * b0;
	float t = a01 * b0 - a00 * b1;
	if (det < 1.0e-4f)
		return FLT_MAX;

	float sqrDist;
	if (s + t <= det)
	{
		if (s < 0.0f)
		{
			if (t < 0.0f)
			{
				if (b0 < 0.0f)
				{
					t = 0.0f;
					if (-b0 >= a00) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
					else { s = -b0 / a00; sqrDist = b0 * s + c; }
				}
				else
				{
					s = 0.0f;
					if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
					else if (-b1 >= a11) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
					else { t = -b1 / a11; sqrDist = b1 * t + c; }
				}
			}
			else
			{
				s = 0.0f;
				if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
				else if (-b1 >= a11) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else { t = -b1 / a11; sqrDist = b1 * t + c; }
			}
		}
		else if (t < 0.0f)
		{
			t = 0.0f;
			if (b0 >= 0.0f) { s = 0.0f; sqrDist = c; }
			else if (-b0 >= a00) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
			else { s = -b0 / a00; sqrDist = b0 * s + c; }
		}
		else
		{
			float invDet = 1.0f / det;
			s *= invDet;
			t *= invDet;
			sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
		}
	}
	else
	{
		if (s < 0.0f)
		{
			float tmp0 = a01 + b0;
			float tmp1 = a11 + b1;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { s = 1.0f; t = 0.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else { s = numer / denom; t = 1.0f - s; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
			else
			{
				s = 0.0f;
				if (tmp1 <= 0.0f) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
				else { t = -b1 / a11; sqrDist = b1 * t + c; }
			}
		}
		else if (t < 0.0f)
		{
			float tmp0 = a01 + b1;
			float tmp1 = a00 + b0;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { t = 1.0f; s = 0.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else { t = numer / denom; s = 1.0f - t; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
			else
			{
				t = 0.0f;
				if (tmp1 <= 0.0f) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else if (b0 >= 0.0f) { s = 0.0f; sqrDist = c; }
				else { s = -b0 / a00; sqrDist = b0 * s + c; }
			}
		}
		else
		{
			float numer = a11 + b1 - a01 - b0;
			if (numer <= 0.0f) { s = 0.0f; t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
			else
			{
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { s = 1.0f; t = 0.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else { s = numer / denom; t = 1.0f - s; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
		}
	}
	return fabsf(sqrDist);
}

// src: reasoned from Umbra::ImpTome portal layout and sibling portal traversal functions
// Sphere against a stored portal shape: a disc with a triangle fan (flag bit 27) or a quantised rectangle inside the
// tile bounds. Folds the penetration depth or the gap into the optional minimum outputs; returns true when inside.
bool Umbra::MappedTome::intersectPortalSphere(const Portal& portal, const Vector3& point, float radius, float* insideDist, float* outsideDist) const
{
	float radiusSq = radius * radius;
	if (portal.isPolygon())
	{
		const ImpTome* tome = m_tome;
		uint32_t index = portal.getVertexIndex();
		int count = portal.getVertexCount();

		float innerRadius = tome->getPortalVertexRaw((size_t)index + 2)[1];
		Vector3 center = tome->getPortalVertex(index);
		const Vector3& normal = tome->getPortalVertex((size_t)index + 1);
		float outerRadius = tome->getPortalVertexRaw((size_t)index + 2)[2];
		float planeD = tome->getPortalVertexRaw((size_t)index + 2).x;

		// Q14: accumulate Y, X, Z explicitly to preserve the original product order.
		float planeDist = normal.y * point.y;
		planeDist += normal.x * point.x;
		planeDist += normal.z * point.z;
		planeDist += planeD;
		Vector3 diff = center - point;
		Vector3 proj = point - normal * planeDist;
		proj -= center;
		float dist;
		proj.normalize(dist);

		float clampedOuter = min(dist, outerRadius);
		Vector3 outerVec = diff + proj * clampedOuter;
		float outerSq = outerVec.lengthSqr();
		if (outerSq > radiusSq)
		{
			if (outsideDist)
				*outsideDist = min(sqrtf(outerSq) - radius, *outsideDist);
			return false;
		}

		float clampedInner = min(dist, innerRadius);
		Vector3 innerVec = diff + proj * clampedInner;
		float innerSq = innerVec.lengthSqr();
		if (innerSq < radiusSq)
		{
			if (insideDist)
				*insideDist = min(radius - sqrtf(innerSq), *insideDist);
			return true;
		}

		float minDistSq = FLT_MAX;
		int numTris = count - 5;
		for (int i = 0; i < numTris; i++)
		{
			Vector3 v0 = tome->getPortalVertex((size_t)index + 3);
			Vector3 v1 = tome->getPortalVertex((size_t)index + 4 + i);
			Vector3 v2 = tome->getFanVertex((size_t)index + 5 + i);
			float triDistSq = Umbra_DepthFirstRegionFinder_execute_helper_2(point, v0, v1, v2);
			minDistSq = min(triDistSq, minDistSq);
			if (!insideDist && minDistSq <= radiusSq)
				break;
		}

		bool inside = (minDistSq <= radiusSq);
		if (inside)
		{
			if (insideDist)
				*insideDist = min(radius - sqrtf(minDistSq), *insideDist);
		}
		else if (outsideDist)
		{
			*outsideDist = min(sqrtf(minDistSq) - radius, *outsideDist);
		}
		return inside;
	}

	const ImpTome* tome = m_tome;
	int axis = portal.getAxis();
	float expand = 0.0f;
	Vector3 mn = tome->getBoundsMin();
	Vector3 mx = tome->getBoundsMax();

	Vector4 boxMin;
	Vector4 boxMax;
	Vector4 uv;

	float tPlane = unquantize(portal.getPlaneCoord());
	SIMDRegister t4 = unquantize4(portal.getMinU(), portal.getMaxU(), portal.getMinV(), portal.getMaxV());
	SIMDStoreAligned(uv.v, t4);

	float p = mn[axis] * (1.0f - tPlane) + mx[axis] * tPlane;
	boxMax[axis] = p;
	boxMin[axis] = p;

	int a1 = (axis + 1) % 3;
	float lo1 = mn[a1];
	float hi1 = mx[a1];
	boxMin[a1] = (lo1 * (1.0f - uv[0]) + hi1 * uv[0]) - expand;
	boxMax[a1] = (lo1 * (1.0f - uv[1]) + hi1 * uv[1]) + expand;

	int a2 = (a1 + 1) % 3;
	float lo2 = mn[a2];
	float hi2 = mx[a2];
	boxMin[a2] = (lo2 * (1.0f - uv[2]) + hi2 * uv[2]) - expand;
	boxMax[a2] = (lo2 * (1.0f - uv[3]) + hi2 * uv[3]) + expand;

	Vector4 pt(point, 0.0f);

	SIMDRegister pVec = SIMDLoadAligned(pt.v);
	SIMDRegister clamped = SIMDMin(SIMDLoadAligned(boxMax.v), SIMDMax(SIMDLoadAligned(boxMin.v), pVec));
	SIMDRegister delta = SIMDBitwiseAnd(SIMDSub(clamped, pVec), xmm_00000000ffffffffffffffffffffffff);
	float distSq = SIMDStoreScalar(SIMDDot4(SIMDMultiply(delta, delta)));

	bool inside = (distSq <= radiusSq);
	if (inside)
	{
		if (insideDist)
			*insideDist = min(radius - sqrtf(distSq), *insideDist);
	}
	else if (outsideDist)
	{
		*outsideDist = min(sqrtf(distSq) - radius, *outsideDist);
	}
	return inside;
}
}   // namespace ns_Umbra_DepthFirstRegionFinder_execute_helper

// @f4 0x14290f550
namespace ns_SetBit {
// Sets bit index in the bit array.
void SetBit_2(uint32_t* bits, int32_t index)
{
    bits[index >> 5] |= 1 << (index & 0x1F);
}
}   // namespace ns_SetBit

// @f4 0x14290f570
namespace ns_Umbra_DepthFirstRegionFinder_execute_helper_2 {
struct TrianglePoint
{
    float x, y, z;

    TrianglePoint(float px, float py, float pz) : x(px), y(py), z(pz) {}

    TrianglePoint operator-(const TrianglePoint& rhs) const
    {
        return TrianglePoint(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float dot(const TrianglePoint& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

float Umbra_DepthFirstRegionFinder_execute_helper_2(const TrianglePoint& point, const TrianglePoint& origin,
                    const TrianglePoint& vertex1, const TrianglePoint& vertex2)
{
    const TrianglePoint offset = origin - point;
    const TrianglePoint edge0 = vertex1 - origin;
    const TrianglePoint edge1 = vertex2 - origin;
    const float edge0Sq = edge0.dot(edge0);
    const float edgeDot = edge0.dot(edge1);
    const float edge1Sq = edge1.dot(edge1);
    const float offset0 = edge0.dot(offset);
    const float offset1 = edge1.dot(offset);
    const float offsetSq = offset.dot(offset);
    const float det = fabsf(edge0Sq * edge1Sq - edgeDot * edgeDot);
    float s = edgeDot * offset1 - edge1Sq * offset0;
    float t = edgeDot * offset0 - edge0Sq * offset1;
    // A nearly degenerate triangle has no usable barycentric basis.
    if (det < 0.0001f)
        return FLT_MAX;

    float distanceSq;
    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f) {
                if (offset0 < 0.0f) {
                    if (-offset0 >= edge0Sq)
                        distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
                    else {
                        s = -offset0 / edge0Sq;
                        distanceSq = offset0 * s + offsetSq;
                    }
                } else if (offset1 >= 0.0f) {
                    distanceSq = offsetSq;
                } else if (-offset1 >= edge1Sq) {
                    distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
                } else {
                    t = -offset1 / edge1Sq;
                    distanceSq = offset1 * t + offsetSq;
                }
            } else if (offset1 >= 0.0f) {
                distanceSq = offsetSq;
            } else if (-offset1 >= edge1Sq) {
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            } else {
                t = -offset1 / edge1Sq;
                distanceSq = offset1 * t + offsetSq;
            }
        } else if (t < 0.0f) {
            if (offset0 >= 0.0f)
                distanceSq = offsetSq;
            else if (-offset0 >= edge0Sq)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = -offset0 / edge0Sq;
                distanceSq = offset0 * s + offsetSq;
            }
        } else {
            const float invDet = 1.0f / det;
            s *= invDet;
            t *= invDet;
            distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                       + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
        }
    } else if (s < 0.0f) {
        const float start = edgeDot + offset0;
        const float end = edge1Sq + offset1;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        } else if (offset1 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            t = -offset1 / edge1Sq;
            distanceSq = offset1 * t + offsetSq;
        }
    } else if (t < 0.0f) {
        const float start = edgeDot + offset1;
        const float end = edge0Sq + offset0;
        if (end > start) {
            const float num = end - start;
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
            else {
                t = num / denom;
                s = 1.0f - t;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        } else if (end <= 0.0f) {
            distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
        } else if (offset0 >= 0.0f) {
            distanceSq = offsetSq;
        } else {
            s = -offset0 / edge0Sq;
            distanceSq = offset0 * s + offsetSq;
        }
    } else {
        const float num = edge1Sq + offset1 - edgeDot - offset0;
        if (num <= 0.0f)
            distanceSq = edge1Sq + 2.0f * offset1 + offsetSq;
        else {
            const float denom = edge0Sq - 2.0f * edgeDot + edge1Sq;
            if (num >= denom)
                distanceSq = edge0Sq + 2.0f * offset0 + offsetSq;
            else {
                s = num / denom;
                t = 1.0f - s;
                distanceSq = s * (edge0Sq * s + edgeDot * t + 2.0f * offset0)
                           + t * (edgeDot * s + edge1Sq * t + 2.0f * offset1) + offsetSq;
            }
        }
    }
    return fabsf(distanceSq);
}
}   // namespace ns_Umbra_DepthFirstRegionFinder_execute_helper_2

// @f4 0x14290fb80
namespace ns_ReadBitsPathFinder {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t ReadBitsPathFinder(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace ns_ReadBitsPathFinder

// @f4 0x142911ca0
namespace ns_ClearBit {
void ClearBit_2(uint32_t* bits, int index)
{
    bits[index >> 5] &= ~(1u << (index & 31));
}
}   // namespace ns_ClearBit

// @f4 0x142911cc0
namespace ns_MaxLanesOfTwoDepth {
// The maximum of the x and y components of two vectors, in the low lane.
__m128 MaxLanesOfTwoDepth(const __m128* a, const __m128* b)
{
    __m128 v = _mm_max_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_max_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace ns_MaxLanesOfTwoDepth

// @f4 0x142911d60
namespace ns_MinLanesOfTwoDepth {
// The minimum of the x and y components of two vectors, in the low lane.
__m128 MinLanesOfTwoDepth(const __m128* a, const __m128* b)
{
    __m128 v = _mm_min_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_min_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace ns_MinLanesOfTwoDepth

// @f4 0x142911d80
namespace f4m_142911d80 {
// Reduces four 16-byte vectors to one value per input pair: the smallest and the
// largest lane of (a, b) and of (c, d). The result is packed as
// (min a,b - min c,d - max a,b - max c,d).
__m128 CalcPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d)  // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142911d80
