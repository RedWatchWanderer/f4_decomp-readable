// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415aba20
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryBase_processLeaf {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_2;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_3;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }

		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void decode(const T& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
		{
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x7ff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x7ff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3ff, 0 };
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y); z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
				hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(offset, v, scale);
		}

		static __forceinline void decode(const T& vertex, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_offset, decoder.m_scale, output);
		}
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
		hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
		z.setOr(z, x); z.setOr(z, y);
		hkVector4f v; z.convertS32ToF32(v);
		vertexOut.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpHeightFieldShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector
{
	public:

		__forceinline hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
		virtual ~hknpCollisionQueryCollector() {}
		virtual void reset();
		virtual bool hasHit() const;
		virtual void addHit(const void* hit);
		virtual bool shouldStop() const;

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
	public:

		__forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
		:	m_childCollector(childCollector)
		{
			m_hints = childCollector->m_hints;
			m_earlyOutThreshold = childCollector->m_earlyOutThreshold;
		}

		virtual ~hknpFlippedGetClosestPointsQueryCollector() {}
		virtual void reset();
		virtual bool hasHit() const;
		virtual void addHit(const void* hit);
		virtual int getNumHits() const;
		virtual const void* getHits() const;

		hknpCollisionQueryCollector* m_childCollector;
};

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }
		__forceinline int getSize() const { return m_size; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkReal m_maxDistanceForContactChecking;
	const hknpBody* m_body;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void convertToSingleTriangle() { hkcdVertex* v = m_vertices.begin(); v[3] = v[0]; }
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpHeightFieldShape : public hknpShape
{
	public:

		static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpHeightFieldShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		__forceinline hkBool32 isTrianglePartOfQuad(hknpShapeKey key) const { return m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1); }
		hkBitFieldStandIn m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void getVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
			}
			else
			{
				hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			}
		}

		__forceinline hknpShapeKey getShapeKey(int primitiveIndex) const { return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1); }

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		template <int N>
		static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		__forceinline int decodeCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_2);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_3);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[getSwappedIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[getSwappedIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[getSwappedIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitive(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		__forceinline const hknpShape* buildCustomShape(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitive(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_targetShape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitive(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			decodeCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				shapeVertices[i].setMul(scale, shapeVertices[i]);
				shapeVertices[i].setInt24W(i);
			}
			if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		template <typename NODE_CONTEXT>
		unsigned int processLeaf(const NODE_CONTEXT& leaf);

		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;
	};
}

// src: PC_PDB_2019 0x1415aba20
template <>
unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryBase::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
{
	const int primitiveIndex = leaf.m_node->getData();
	const Primitive& primitive = m_primitives[primitiveIndex];
	const Primitive::Type pType = m_primitives[primitiveIndex].getType();
	if (pType == Primitive::INVALID)
	{
		return 1;
	}
	int numKeys = 1;

	hkBool32 isTriangleOrQuad;
	__declspec(align(16)) hkUint8 shapeBuffer[2048];
	hkcdVertex customVertices[2];
	hkVector4f vertices[4];
	const hknpShape* queryTriangleShape;
	if (pType == Primitive::TRIANGLE || pType == Primitive::QUAD)
	{
		isTriangleOrQuad = 1;
		getVertex(primitive.m_indices[0], vertices[0]);
		getVertex(primitive.m_indices[1], vertices[1]);
		getVertex(primitive.m_indices[2], vertices[2]);
		getVertex(primitive.m_indices[3], vertices[3]);
		if (m_targetShapeInfo->m_shapeIsScaled)
		{
			const hkVector4f& scale = m_targetShapeInfo->m_shapeScale;
			const hkVector4f& offset = m_targetShapeInfo->m_shapeScaleOffset;
			for (int i = 0; i < 4; ++i)
			{
				vertices[i].mul(scale); vertices[i].add(offset);
			}
		}
		hknpTriangleShape* triangle = m_queryContext->m_queryTriangle;
		triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
		triangle->m_convexRadius = m_targetShape->m_convexRadius;
		queryTriangleShape = triangle;
		if (pType == Primitive::QUAD)
		{
			const hknpShapeKey quadKey = getShapeKey(primitiveIndex);
			if (!m_targetShape->isTrianglePartOfQuad(quadKey))
			{
				numKeys = 2;
				triangle->convertToSingleTriangle();
			}
		}
	}
	else
	{
		isTriangleOrQuad = 0;
		queryTriangleShape = buildCustomShape(primitiveIndex, shapeBuffer, customVertices);
	}

	const hkUint16 targetShapeTag = findDataRun(primitiveIndex)->m_value;
	m_flippedQuery = *m_query;
	m_flippedQuery.m_shape = queryTriangleShape;
	hknpFlippedGetClosestPointsQueryCollector flippedCollector(m_collector);

	for (int i = 0; i < numKeys; ++i)
	{
		const hknpShapeKey targetPrimitiveKey = getShapeKey(primitiveIndex) | i;
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask != 0 && !mask->isShapeKeyEnabled(targetPrimitiveKey << m_keyShift))
		{
			continue;
		}

		if (i == 1)
		{
			hknpTriangleShape* triangle = m_queryContext->m_queryTriangle;
			triangle->setVertices(vertices[0], vertices[2], vertices[3]);
			triangle->m_convexRadius = m_targetShape->m_convexRadius;
		}

		hknpShapeQueryInfo childShapeInfo(*m_targetShapeInfo);
		const int bitsPerKey = m_mesh->m_bitsPerKey;
		childShapeInfo.m_shapeKeyPath.appendSubKey(targetPrimitiveKey, bitsPerKey);
		childShapeInfo.m_shapeConvexRadius = queryTriangleShape->m_convexRadius;
		if (isTriangleOrQuad || !childShapeInfo.m_shapeIsScaled)
		{
			childShapeInfo.m_shapeIsScaled = 0;
			childShapeInfo.m_shapeScale.setAll(1.0f);
			childShapeInfo.m_shapeScaleOffset.setZero();
		}
		else
		{
			const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(queryTriangleShape);
			hknpShapeUtil::calcScalingParameters(queryTriangleShape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
				hknpShape::ScaleMode(childShapeInfo.m_shapeScaleMode.val()), &childShapeInfo.m_shapeScale,
				&childShapeInfo.m_shapeConvexRadius.ref(), &childShapeInfo.m_shapeScaleOffset);
		}

		if (m_queryContext->m_shapeTagCodec)
		{
			m_flippedQuery.m_filterData = *m_targetShapeFilterData;
			m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::GET_CLOSEST_POINTS, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, childShapeInfo.m_shapeKeyPath.getKey(), queryTriangleShape, &m_flippedQuery.m_filterData);
		}

		hknpHeightFieldShape::getClosestPointsImpl(m_queryContext, m_flippedQuery, childShapeInfo, m_queryShape,
			m_query->m_filterData, *m_queryShapeInfo, m_targetToQuery, !m_queryAndTargetSwapped, &flippedCollector);
	}
	return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryBase_processLeaf
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1415b7e50
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryBase_processLeaves {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HKVOLATILE_SPECIAL_MEMBERS 1

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	hkUint8 m_xyz[3];
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;
	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : ((index & ~(N - 1)) - (index & (N - 1)) + (N - 1));
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
			config.m_origin = aabb.m_min;
		}

		static __forceinline void decode(const T& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
		{
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x7ff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x7ff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3ff, 0 };
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y); hkVector4f v; z.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				hkVector4f v; xyz.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
		}

		static __forceinline void decode(const T& vertex, const CodecParameters& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_origin, decoder.m_scale, output);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices { hkUint32 m_data; };
		struct Primitives { hkUint32 m_data; };
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
	{
		static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
		hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
		z.setOr(z, x); z.setOr(z, y);
		hkVector4f v; z.convertS32ToF32(v);
		output.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& vertex, const CodecParameters& decoder, hkVector4f& output)
	{
		decode(vertex, decoder.m_origin, decoder.m_scale, output);
	}
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline const Primitive& getPrimitive(int primitiveIndex) const { return m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex).getType(); }

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedParms, vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedVertices[index], m_packedParms, vertexOut);
			}
		}

		__forceinline void decodePrimitive(int primitiveIndex, hkVector4f* verticesOut) const
		{
			const Primitive& p = getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], parms, verticesOut[i]);
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], parms, verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], parms, verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* verticesOut, int maxVertices) const
		{
			const int customIndex = m_primitives[primitiveIndex].getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
			case 0:
				{
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedParms, count, &m_sharedVertices[dataOffset], verticesOut);
				}
				break;

			case 1:
				{
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(config, count, reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			case 2:
				{
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<Custom16Codec, hkUint16>(config, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			default:
				{
					if (1)
					{
						char assertBuf[512];
						hkErrStream ostr(assertBuf, sizeof(assertBuf));
						ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
						if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
						{
							__debugbreak();
						}
					}
				}
				break;
			}
			return count;
		}

		__forceinline const hknpCompressedMeshShapeTreeDataRunData& getPrimitiveData(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int bounds[2];
			bounds[0] = 0;
			bounds[1] = m_section->m_dataRuns.getCount() - 1;
			int n = bounds[1] - bounds[0] + 1;
			while (n > 4)
			{
				const int mid = (bounds[0] + bounds[1]) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return runs[mid].getValue();
					}
					bounds[0] = mid + 1;
				}
				else
				{
					bounds[1] = mid;
				}
				n = bounds[1] - bounds[0] + 1;
			}
			const DataRunType* run = &runs[bounds[0]];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found->getValue();
		}
	};

	struct BaseBinaryQuery
	{
		Decoder m_decoders[2];
	};
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4
	};
};

extern const hknpShapeType::Enum hknpCompressedMeshShapeInternals_s_customPrimitiveToShapeType[];

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody
{
public:
	__forceinline hknpBodyId getId() const { return m_id; }
	hkUint8 m_reserved00[0x60];
	hknpBodyId m_id;
};

class hknpShape : public hkReferencedObject
{
public:
	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const void* m_properties;
};

class hknpCompressedMeshShape : public hknpShape
{
public:
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

class hknpShapeKeyMask : public hkBaseObject
{
public:
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }
	__forceinline hknpShapeKey getKey() const { return m_key; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline void setFromInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void init();
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkPadSpu<float> m_maxDistance;
	hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);
};

namespace hkcdGsk
{
	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING = 2,
		STATUS_PD_OUT_OF_MEMORY = 3,
		STATUS_OK_FLAG = 4,
		STATUS_PD_DISTANCE_TOO_BIG = 5,
		STATUS_PENETRATING = 6,
		STATUS_PD_UNSOLVABLE = 7
	};

	struct GetClosestPointInput
	{
		__forceinline GetClosestPointInput()
		:	m_handlePenetration(1),
			m_coreCollisionTolerance(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>()),
			m_terminationGrowthRate(1.4f)
		{
		}

		hkTransformf m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdFloat32 m_coreCollisionTolerance;
		hkPadSpu<float> m_terminationGrowthRate;
	};

	struct GetClosestPointOutput
	{
		hkSimdFloat32 m_distance;
		hkVector4f m_normalInA;
		hkVector4f m_pointAinA;
	};

	struct Cache
	{
		hkUint8 m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	GetClosestPointStatus getClosestPoint(const hkcdVertex* vertsA, int numVertsA, const hkcdVertex* vertsB, int numVertsB,
		const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

static __forceinline void hkcdPointTriangleProject(
	hkVector4fParameter point,
	hkVector4fParameter vA,
	hkVector4fParameter vB,
	hkVector4fParameter vC,
	hkVector4f& closestPointOut)
{
	hkVector4f zero; zero.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
	hkVector4f one; one.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

	hkVector4f ab; ab.setSub(vB, vA);
	hkVector4f bc; bc.setSub(vC, vB);
	hkVector4f ca; ca.setSub(vA, vC);
	hkVector4f ap; ap.setSub(point, vA);
	hkVector4f bp; bp.setSub(point, vB);
	hkVector4f cp; cp.setSub(point, vC);

	hkVector4f normal; normal.setCross(ab, bc);
	hkVector4f c0; c0.setCross(ab, ap);
	hkVector4f c1; c1.setCross(bc, bp);
	hkVector4f c2; c2.setCross(ca, cp);

	hkVector4f dots;
	hkVector4Util::dot3_3vs3(c0, normal, c1, normal, c2, normal, dots);

	if (dots.greater(zero).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		hkSimdFloat32 ratio; ratio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(ap), normal.lengthSquared<3>());
		closestPointOut.setSubMul(point, normal, ratio);
	}
	else
	{
		hkVector4f edgeLenSq;
		hkVector4Util::dot3_3vs3(ab, ab, bc, bc, ca, ca, edgeLenSq);
		hkVector4f proj;
		hkVector4Util::dot3_3vs3(ap, ab, bp, bc, cp, ca, proj);
		hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, edgeLenSq);
		t.setClamped(t, zero, one);

		hkVector4f d0; d0.setSubMul(ap, ab, t.getComponent<0>());
		hkVector4f d1; d1.setSubMul(bp, bc, t.getComponent<1>());
		hkVector4f d2; d2.setSubMul(cp, ca, t.getComponent<2>());

		hkVector4f best; best.setSelect(d0.lengthSquared<3>().less(d1.lengthSquared<3>()), d0, d1);
		best.setSelect(best.lengthSquared<3>().less(d2.lengthSquared<3>()), best, d2);

		closestPointOut.setSub(point, best);
	}
}

static __forceinline void getClosestPointsConvexConvex(
	const hkcdVertex* verticesA, int numVerticesA, const hknpQueryFilterData& filterDataA, const hknpShapeQueryInfo& shapeInfoA,
	const hkcdVertex* verticesB, int numVerticesB, const hknpQueryFilterData& filterDataB, const hknpShapeQueryInfo& shapeInfoB,
	const hkTransformf& aToB, hknpCollisionQueryCollector* collector)
{
	const hkcdVertex* vertsA = verticesA;
	const hkcdVertex* vertsB = verticesB;
	if (shapeInfoA.m_shapeIsScaled)
	{
		hkcdVertex* scaledA = hkAllocateStack<hkcdVertex>(numVerticesA);
		for (hkLong i = 0; i < numVerticesA; ++i)
		{
			const hkcdVertex& vIn = verticesA[i];
			hkVector4f v;
			v.setMul(shapeInfoA.m_shapeScale, vIn);
			v.add(shapeInfoA.m_shapeScaleOffset);
			scaledA[i].setXYZ_W(v, vIn);
		}
		vertsA = scaledA;
	}
	if (shapeInfoB.m_shapeIsScaled)
	{
		hkcdVertex* scaledB = hkAllocateStack<hkcdVertex>(numVerticesB);
		for (hkLong i = 0; i < numVerticesB; ++i)
		{
			const hkcdVertex& vIn = verticesB[i];
			hkVector4f v;
			v.setMul(shapeInfoB.m_shapeScale, vIn);
			v.add(shapeInfoB.m_shapeScaleOffset);
			scaledB[i].setXYZ_W(v, vIn);
		}
		vertsB = scaledB;
	}

	const float radiusBf = shapeInfoB.m_shapeConvexRadius;
	const float radiusAf = shapeInfoA.m_shapeConvexRadius;
	const hkSimdFloat32 radiusB = hkSimdFloat32::fromFloat(radiusBf);
	const hkSimdFloat32 radiusA = hkSimdFloat32::fromFloat(radiusAf);
	const hkSimdFloat32 sumRadius = radiusA + radiusB;

	hkVector4f normal; normal.setZero();
	hkVector4f position; position.setZero();
	hkSimdFloat32 distance = collector->getEarlyOutThreshold();
	bool hit;

	if (numVerticesA == 1 && numVerticesB == 3)
	{
		hkVector4f pointInB;
		pointInB._setTransformedPos(aToB, vertsA[0]);
		hkVector4f closestPoint;
		hkcdPointTriangleProject(pointInB, vertsB[0], vertsB[1], vertsB[2], closestPoint);

		hkVector4f delta; delta.setSub(pointInB, closestPoint);
		hkSimdFloat32 dist = delta.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
		dist = dist - sumRadius;
		if (dist.isLess(distance))
		{
			hit = true;
			normal = delta;
			position.setAddMul(closestPoint, delta, radiusB);
			distance = dist;
		}
		else
		{
			hit = false;
		}
	}
	else
	{
		hkcdGsk::GetClosestPointInput input;
		input.m_aTb = aToB;

		hkcdGsk::Cache cache;
		*reinterpret_cast<hkUint32*>(cache.m_vertexIds) = 0;
		cache.m_dimAb = 0x41;

		hkcdGsk::GetClosestPointOutput output;
		hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(vertsB, numVerticesB, vertsA, numVerticesA, input, &cache, output);
		hkSimdFloat32 dist = output.m_distance - sumRadius;
		if (status <= hkcdGsk::STATUS_OK_FLAG && dist.isLess(distance))
		{
			hit = true;
			position.setSubMul(output.m_pointAinA, output.m_normalInA, radiusB);
			distance = dist;
			normal.setNeg<4>(output.m_normalInA);
		}
		else
		{
			hit = false;
		}
	}

	if (shapeInfoB.m_shapeIsScaled)
	{
		hkDeallocateStack(const_cast<hkcdVertex*>(vertsB), numVerticesB);
	}
	if (shapeInfoA.m_shapeIsScaled)
	{
		hkDeallocateStack(const_cast<hkcdVertex*>(vertsA), numVerticesA);
	}

	if (hit)
	{
		hknpCollisionResult result;
		result.m_fraction = distance.getReal();
		result.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
		result.m_position._setTransformedPos(*shapeInfoB.m_shapeToWorld, position);
		result.m_normal._setRotatedDir(shapeInfoB.m_shapeToWorld->getRotation(), normal);
		result.m_queryBodyInfo.m_bodyId = shapeInfoA.m_body ? shapeInfoA.m_body->getId() : hknpBodyId::invalid();
		result.m_queryBodyInfo.m_shapeKey = shapeInfoA.m_shapeKeyPath.getKey();
		result.m_queryBodyInfo.m_shapeMaterialId = filterDataA.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = filterDataA.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = filterDataA.m_userData;
		result.m_hitBodyInfo.m_bodyId = shapeInfoB.m_body ? shapeInfoB.m_body->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_shapeKey = shapeInfoB.m_shapeKeyPath.getKey();
		result.m_hitBodyInfo.m_shapeMaterialId = filterDataB.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = filterDataB.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = filterDataB.m_userData;
		collector->addHit(result);
	}
}

namespace hknpCompressedMeshShapeInternals
{
static __forceinline int decodePrimitiveVertices(
	const hknpCompressedMeshShapeTree::Decoder& decoder,
	int primitiveIndex,
	hkcdStaticMeshTreeBase::Primitive::Type pType,
	hkcdVertex* __restrict verticesOut,
	int* __restrict numVerticesOut,
	float defaultConvexRadius,
	float* __restrict convexRadiusOut)
{
	int numKeys = 1;
	float convexRadius = defaultConvexRadius;
	if (pType != hkcdStaticMeshTreeBase::Primitive::CUSTOM)
	{
		decoder.decodePrimitive(primitiveIndex, verticesOut);
		verticesOut[0].setInt24W(0);
		verticesOut[1].setInt24W(1);
		verticesOut[2].setInt24W(2);
		verticesOut[3].setInt24W(3);
		if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
		{
			numKeys = 2;
			verticesOut[4] = verticesOut[0];
			verticesOut[5] = verticesOut[2];
			verticesOut[6] = verticesOut[3];
			verticesOut[7] = verticesOut[0];
			verticesOut[3] = verticesOut[0];
			verticesOut[0].setInt24W(0);
			verticesOut[1].setInt24W(1);
			verticesOut[2].setInt24W(2);
			verticesOut[3].setInt24W(0);
			verticesOut[4].setInt24W(0);
			verticesOut[5].setInt24W(1);
			verticesOut[6].setInt24W(2);
			verticesOut[7].setInt24W(0);
		}
		*numVerticesOut = 4;
	}
	else
	{
		hkAabb aabb;
		if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == 0)
		{
			aabb.setEmpty();
		}
		else
		{
			decoder.getPrimitiveAabb(primitiveIndex, aabb);
		}

		int numVertices = decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, verticesOut, 112);
		for (int i = 0; i < numVertices; ++i)
		{
			verticesOut[i].setInt24W(i);
		}
		while (numVertices & 3)
		{
			verticesOut[numVertices] = verticesOut[numVertices - 1];
			++numVertices;
		}
		*numVerticesOut = numVertices;

		if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
		{
			convexRadius = reinterpret_cast<const hkHalf*>(&decoder.getCustomPrimitive(primitiveIndex)[2])->getReal();
		}
	}
	*convexRadiusOut = convexRadius;
	return numKeys;
}

struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;

	__forceinline bool filterPrimitiveKeyInA(hknpShapeKey key, const hknpShapeKeyMask* mask) const
	{
		return mask && !mask->isShapeKeyEnabled(key << m_bitsShiftA);
	}
	__forceinline bool filterPrimitiveKeyInB(hknpShapeKey key, const hknpShapeKeyMask* mask) const
	{
		return mask && !mask->isShapeKeyEnabled(key << m_bitsShiftB);
	}
};

struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;

	template <typename NodeContextType>
	void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415b7e50
template <>
void hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase::processLeaves<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leafA,
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leafB)
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	int primitiveIndex[2];
	primitiveIndex[0] = leafA->getData();
	primitiveIndex[1] = leafB->getData();

	Primitive::Type pType[2];
	pType[0] = m_decoders[0].getPrimitiveType(primitiveIndex[0]);
	pType[1] = m_decoders[1].getPrimitiveType(primitiveIndex[1]);
	if (pType[0] == Primitive::INVALID || pType[1] == Primitive::INVALID)
	{
		return;
	}

	hkcdVertex vertexBuffer[2][112];
	const hkcdVertex* vertices[2] = { vertexBuffer[0], vertexBuffer[1] };
	int numVertices[2];
	int numKeys[2];
	float convexRadius[2];
	hkUint16 shapeTag[2];
	const hknpCompressedMeshShape* shapes[2] = { m_queryShape, m_targetShape };

	for (int i = 0; i < 2; ++i)
	{
		shapeTag[i] = m_decoders[i].getPrimitiveData(primitiveIndex[i]);
		numKeys[i] = decodePrimitiveVertices(m_decoders[i], primitiveIndex[i], pType[i], vertexBuffer[i], &numVertices[i], shapes[i]->m_convexRadius, &convexRadius[i]);
	}

	for (int i = 0; i < numKeys[0]; ++i)
	{
		const hknpShapeKey keyA = m_decoders[0].getPrimitiveKey(primitiveIndex[0], i);
		if (filterPrimitiveKeyInA(keyA, m_queryShapeInfo->m_shapeKeyMask))
		{
			continue;
		}

		hknpShapeQueryInfo queryChildShapeInfo; queryChildShapeInfo.setFromInfo(*m_queryShapeInfo);
		queryChildShapeInfo.m_shapeKeyPath.appendSubKey(keyA, m_decoders[0].m_mesh->m_bitsPerKey);
		queryChildShapeInfo.m_shapeConvexRadius = convexRadius[0];

		if (i == 1)
		{
			vertices[0] = &vertexBuffer[0][4];
		}

		for (int j = 0; j < numKeys[1]; ++j)
		{
			const hknpShapeKey keyB = m_decoders[1].getPrimitiveKey(primitiveIndex[1], j);
			if (filterPrimitiveKeyInB(keyB, m_targetShapeInfo->m_shapeKeyMask))
			{
				continue;
			}

			hknpQueryFilterData queryShapeFilterData = m_query->m_filterData;
			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			hknpShapeQueryInfo targetChildShapeInfo; targetChildShapeInfo.setFromInfo(*m_targetShapeInfo);
			targetChildShapeInfo.m_shapeKeyPath.appendSubKey(keyB, m_decoders[1].m_mesh->m_bitsPerKey);
			targetChildShapeInfo.m_shapeConvexRadius = convexRadius[1];

			if (m_queryContext->m_shapeTagCodec)
			{
				m_queryShapeTagCodec->decode(shapeTag[0], hknpCollisionQueryType::GET_CLOSEST_POINTS, m_queryShapeInfo->m_body,
					m_queryShapeInfo->m_rootShape, m_queryShape, queryChildShapeInfo.m_shapeKeyPath.getKey(), 0, &queryShapeFilterData);
				m_targetShapeTagCodec->decode(shapeTag[1], hknpCollisionQueryType::GET_CLOSEST_POINTS, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_targetShape, targetChildShapeInfo.m_shapeKeyPath.getKey(), 0, &targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = queryShapeFilterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					shapeFilterInputA.m_shapeKey = queryChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (j == 1)
			{
				vertices[1] = &vertexBuffer[1][4];
			}

			hknpShapeQueryInfo* shapeInfos[2] = { &queryChildShapeInfo, &targetChildShapeInfo };
			for (int k = 0; k < 2; ++k)
			{
				hknpShapeQueryInfo* shapeInfo = shapeInfos[k];
				if (pType[k] == Primitive::CUSTOM && shapeInfo->m_shapeIsScaled)
				{
					hknpShapeUtil::calcScalingParameters(
						hknpCompressedMeshShapeInternals_s_customPrimitiveToShapeType[m_decoders[k].getCustomPrimitiveType(primitiveIndex[k])],
						vertices[k],
						numVertices[k],
						hknpShape::ScaleMode(shapeInfo->m_shapeScaleMode.val()),
						&shapeInfo->m_shapeScale,
						&shapeInfo->m_shapeConvexRadius.ref(),
						&shapeInfo->m_shapeScaleOffset);
				}
			}

			getClosestPointsConvexConvex(
				vertices[0], numVertices[0], queryShapeFilterData, queryChildShapeInfo,
				vertices[1], numVertices[1], targetChildShapeFilterData, targetChildShapeInfo,
				m_queryToTarget, m_collector);
		}
	}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryBase_processLeaves
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
