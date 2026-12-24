// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14157e250
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShape_flagInteriorTriangles {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeTreeDataRun
{
    hkUint16 m_value;
    hkUint8 m_index;
    hkUint8 m_count;
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename Storage>
struct hkBitFieldStorage
{
    Storage m_words;
    int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline int getSize() const { return m_storage.m_numBits; }
    __forceinline int get(int index) const
    {
        return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1;
    }
    __forceinline void set(int index) { m_storage.m_words[index >> 5] |= 1 << (index & 0x1f); }
    __forceinline void clearAndDeallocate()
    {
        m_storage.m_numBits = 0;
        m_storage.m_words.clearAndDeallocate();
    }

    void setSizeAndFill(int startBit, int newNumBits, int fillValue);

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > >
{
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        __forceinline hkBool32 operator()(const T& a, const T& b) { return a < b; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }
}

struct hkcdStaticMeshTreeBase
{
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    struct Edge
    {
        __forceinline Edge() {}
        __forceinline Edge(hkUint32 key, hkUint32 idx) { m_key = key; m_idx = idx; }
        __forceinline bool isValid() const { return m_idx != 3; }

        hkUint32 m_key : 30;
        hkUint32 m_idx : 2;
    };

    struct Primitive
    {
        enum Type
        {
            INVALID = 0,
            TRIANGLE = 1,
            QUAD = 2,
            CUSTOM = 3
        };

        __forceinline Type getType() const
        {
            const int i3 = m_indices[3];
            const int i2 = m_indices[2];
            const int i1 = m_indices[1];
            if (i3 == i2)
            {
                if (i2 == i1)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            else if (m_indices[0] == 0xde && i1 == 0xad && i2 == 0xde && i3 == 0xad)
            {
                return INVALID;
            }
            else
            {
                return QUAD;
            }
        }

        hkUint8 m_indices[4];
    };

    struct DataRange
    {
        __forceinline int getCount() const { return m_data & 0xff; }
        __forceinline hkUint32 getOffset() const { return m_data >> 8; }

        hkUint32 m_data;
    };

    struct Section
    {
        hkUint8 m_tree[0x30];
        hkFloat32 m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        DataRange m_sharedVertices;
        DataRange m_primitives;
        DataRange m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    struct Connectivity
    {
        struct SectionHeader
        {
            hkUint32 m_baseLocal;
            hkUint32 m_baseGlobal;
        };

        __forceinline Connectivity() {}
        ~Connectivity();
        template <typename T>
        void build(const T& mesh);
        Edge link(const Edge& e) const;

        hkArray<SectionHeader> m_headers;
        hkArray<hkUint8> m_localLinks;
        hkArray<hkUint32> m_globalLinks;
    };

    hkArray<hkVector4f> m_nodes;
    hkVector4f m_domainMin;
    hkVector4f m_domainMax;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer;

// Q14: the named intermediate steps are needed for the operand order.
template <typename T>
__forceinline void unpackVertex(const T* p, const hkcdStaticMeshTreeBase::CodecParameters& parms, hkVector4f& out)
{
    if (sizeof(T) == 8)
    {
        hkIntVector v;
        const hkUint32* words = (const hkUint32*)p;
        v.loadNotAligned<2>(words);
        hkIntVector z;
        hkIntVector zShifted;
        zShifted.setShiftRight32<10>(v);
        z.setPermutation<hkVectorPermutation::YYYY>(zShifted);
        z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
        hkIntVector y;
        hkIntVector yShifted;
        yShifted.setShiftRight128<2>(v);
        y.setShiftRight32<5>(yShifted);
        y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
        hkIntVector x;
        x.setAnd(v, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
        hkIntVector r;
        hkIntVector xz;
        xz.setOr(x, z);
        r.setOr(xz, y);
        hkVector4f f;
        r.convertS32ToF32(f);
        hkVector4f g;
        g.setMul(f, parms.m_scale);
        out.setAdd(g, parms.m_offset);
    }
    else
    {
        hkIntVector v;
        v.loadNotAligned<1>((const hkUint32*)p);
        hkIntVector z;
        hkIntVector zShifted;
        zShifted.setShiftRight32<22>(v);
        z.setPermutation<hkVectorPermutation::XXXX>(zShifted);
        z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
        hkIntVector y;
        y.setShiftRight32<11>(v);
        y.setPermutation<hkVectorPermutation::XXXX>(y);
        y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
        hkIntVector x;
        x.setAnd(v, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
        hkIntVector xz;
        xz.setOr(x, z);
        hkIntVector r;
        r.setOr(xz, y);
        hkVector4f f;
        r.convertS32ToF32(f);
        out.setMul(f, parms.m_scale);
        out.add(parms.m_offset);
    }
}

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        __forceinline Decoder()
        {
            m_sharedParms.m_offset.setZero();
            m_sharedParms.m_scale.setZero();
            m_packedParms.m_offset.setZero();
            m_packedParms.m_scale.setZero();
        }
        __forceinline void init(const hkcdStaticMeshTree* mesh)
        {
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = -1;
            m_nodeSectionIndex = -1;
            m_mesh = mesh;
            m_sharedParms.m_scale.setSub(mesh->m_domainMax, mesh->m_domainMin);
            m_sharedParms.m_offset = mesh->m_domainMin;
            m_sharedParms.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer);
        }
        __forceinline void loadSection(int index)
        {
            const Section& section = m_mesh->m_sections[index];
            m_sectionIndex = m_nodeSectionIndex = index;
            m_section = &section;
            m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
            m_sharedVertices = m_mesh->m_sharedVertices.begin() + (section.m_page << 16);
            m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
            m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
            m_firstSharedIndex = section.m_sharedVertices.getCount();
            m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
            m_packedParms.m_offset.template load<4, HK_IO_NATIVE_ALIGNED>(section.m_codecParms);
            m_packedParms.m_scale.template load<3, HK_IO_NATIVE_ALIGNED>(section.m_codecParms + 3);
            m_packedParms.m_scale.zeroComponent<3>();
            m_sharedVerticesIndex -= section.m_sharedVertices.getCount();
        }

        __forceinline typename Primitive::Type getPrimitiveType(hkUint32 key)
        {
            const hkUint32 sectionIndex = key >> 8;
            const int primitiveIndex = (key >> 1) & 0x7f;
            if (sectionIndex != (hkUint32)m_sectionIndex)
            {
                loadSection(sectionIndex);
            }
            return m_primitives[primitiveIndex].getType();
        }

        __forceinline void decodeVertex(int index, hkVector4f& out) const
        {
            if (index >= m_firstSharedIndex)
            {
                const int sharedIndex = m_sharedVerticesIndex[index];
                unpackVertex(&m_sharedVertices[sharedIndex], m_sharedParms, out);
            }
            else
            {
                unpackVertex(&m_packedVertices[index], m_packedParms, out);
            }
        }
        template <typename K> __forceinline void decodeTriangle(const K& e, hkVector4f* vertices)
        {
            const hkUint32 key = e.m_key;
            const int sectionIndex = (int)key >> 8;
            if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
            {
                loadSection(sectionIndex);
            }
            const int primitiveIndex = (key >> 1) & 0x7f;
            const Primitive& primitive = m_primitives[primitiveIndex];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            if (e.m_key & 1)
            {
                vertices[1] = vertices[2];
                vertices[2] = vertices[3];
            }
        }

        CodecParameters m_sharedParms;
        CodecParameters m_packedParms;
        const hkcdStaticMeshTree* m_mesh;
        const Section* m_section;
        const Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    __forceinline hkUint32 getFirstKey() const
    {
        if (m_sections.getSize())
        {
            return 0;
        }
        return 0xffffffffu;
    }
    hkUint32 getNextKey(hkUint32 key) const;

    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DATARUN> m_primitiveDataRuns;
};

static const int s_numTriangles[4] = { 0, 1, 2, 2 };

template <typename CONFIG, typename DATARUN>
hkUint32 hkcdStaticMeshTree<CONFIG, DATARUN>::getNextKey(hkUint32 key) const
{
    int sectionIndex = key >> 8;
    int primitiveIndex = (key >> 1) & 0x7f;
    int triangleIndex = key & 1;
    const Section& section = m_sections[sectionIndex];
    const typename Primitive::Type type = m_primitives[section.m_primitives.getOffset() + primitiveIndex].getType();
    if (triangleIndex++ >= s_numTriangles[type] - 1)
    {
        triangleIndex = 0;
        if (++primitiveIndex >= section.m_primitives.getCount())
        {
            primitiveIndex = 0;
            if (++sectionIndex >= m_sections.getSize())
            {
                return 0xffffffffu;
            }
        }
    }
    if (sectionIndex < 0)
    {
        return 0xffffffffu;
    }
    return (((sectionIndex << 7) | primitiveIndex) << 1) | triangleIndex;
}

struct hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<
hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>,
hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData
{
    void* m_vtable;
    hkUint64 m_header;
    hknpCompressedMeshShapeTree m_meshTree;
};

class hknpCompressedMeshShape
{
protected:
    void flagInteriorTriangles(float angleThreshold);

    hkUint8 m_base[0x60];
    hknpCompressedMeshShapeData* m_data;
    hkBitField m_quadIsFlat;
    hkBitField m_triangleIsInterior;
    int m_numTriangles;
    int m_numConvexShapes;
};

namespace
{
    struct InternalEdgeSortingStruct
    {
        __forceinline bool operator<(const InternalEdgeSortingStruct& other) const { return m_value < other.m_value; }

        int m_key;
        hkFloat32 m_value;
    };

    __forceinline void calcNormal(const hkVector4f* v, hkVector4f& normal)
    {
        hkVector4f e0;
        hkVector4f e1;
        e0.setSub(v[1], v[0]);
        e1.setSub(v[2], v[0]);
        normal.setCross(e0, e1);
    }
}

typedef hkcdStaticMeshTreeBase::Edge MeshEdge;
struct PlainKey { __forceinline PlainKey(hkUint32 k) : m_key(k) {} hkUint32 m_key; };

struct EdgeDirs { hkVector4f m_edge; hkVector4f m_cross; };

// src: PC_PDB_2019 0x14157e250
void hknpCompressedMeshShape::flagInteriorTriangles(float angleThreshold)
{
    m_triangleIsInterior.clearAndDeallocate();
    m_triangleIsInterior.setSizeAndFill(0, m_data->m_meshTree.m_maxKeyValue + 1, 0);

    hknpCompressedMeshShapeTree::Decoder decoder;
    decoder.init(&m_data->m_meshTree);
    hkcdStaticMeshTreeBase::Connectivity connectivity;
    connectivity.build(m_data->m_meshTree);

    hkArray<InternalEdgeSortingStruct> keys;
    keys.reserve(m_data->m_meshTree.m_numPrimitiveKeys * 2);

    for (hkUint32 key = m_data->m_meshTree.getFirstKey(); key != 0xffffffffu;)
    {
        hkUint32 nextKey = m_data->m_meshTree.getNextKey(key);
        const hkcdStaticMeshTreeBase::Primitive::Type type = decoder.getPrimitiveType(key);
        switch (type)
        {
            case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
            case hkcdStaticMeshTreeBase::Primitive::QUAD:
            {
                int numVertices = 3;
                if (m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1))
                {
                    numVertices = 4;
                    nextKey = m_data->m_meshTree.getNextKey(nextKey);
                }

                hkVector4f verticesA[4];
                decoder.decodeTriangle(PlainKey(key), verticesA);
                hkVector4f normalA;
                calcNormal(verticesA, normalA);

                int numConcave = 0;

                for (int i = 0; i < numVertices; ++i)
                {
                    MeshEdge e = (numVertices == 4 && i >= 2) ? MeshEdge(key + 1, i - 1) : MeshEdge(key, i);
                    MeshEdge l = connectivity.link(e);
                    if (!l.isValid())
                    {
                        numVertices = 0;
                        break;
                    }

                    hkVector4f verticesB[4];
                    decoder.decodeTriangle(l, verticesB);
                    hkVector4f normalB;
                    calcNormal(verticesB, normalB);
                    // Q14: edge and cross product grouped, and the dot product taken in place, for the register order.
                    EdgeDirs dirs;
                    const int next = (i + 1) % numVertices;
                    dirs.m_edge.setSub(verticesA[next], verticesA[i]);
                    hkVector4f unitNormalB = normalB;
                    unitNormalB.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    dirs.m_cross.setCross(normalA, unitNormalB);
                    dirs.m_edge.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    dirs.m_edge.mul(dirs.m_cross);
                    if (dirs.m_edge.horizontalAdd<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                    {
                        ++numConcave;
                    }
                }

                if (numVertices)
                {
                    InternalEdgeSortingStruct& s = keys.expandOne();
                    s.m_key = key;
                    s.m_value = normalA.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal() + hkFloat32(numConcave) * 10.0f;
                }
            }
            break;
            default:
            break;
        }
        key = nextKey;
    }

    hkAlgorithm::quickSort(keys.begin(), keys.getSize(), hkAlgorithm::less<InternalEdgeSortingStruct>());

    const hkSimdFloat32 cosThreshold = hkSimdFloat32::fromFloat(hkMath::cos(angleThreshold));

    for (int k = 0; k < keys.getSize(); ++k)
    {
        const int key = keys[k].m_key;
        int numVertices = 3;
        if (m_quadIsFlat.getSize() && m_quadIsFlat.get((hkUint32)key >> 1))
        {
            numVertices = 4;
        }

        hkVector4f verticesA[4];
        decoder.decodeTriangle(PlainKey(key), verticesA);
        hkVector4f normalA;
        calcNormal(verticesA, normalA);
        hkVector4f unitNormalA = normalA;
        unitNormalA.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normalA = unitNormalA;

        bool isInterior = true;

        for (int i = 0; i < numVertices; ++i)
        {
            MeshEdge e = (numVertices == 4 && i >= 2) ? MeshEdge(key + 1, i - 1) : MeshEdge(key, i);
            MeshEdge l = connectivity.link(e);

            hkVector4f verticesB[4];
            decoder.decodeTriangle(PlainKey(l.m_key), verticesB);
            hkVector4f normalB;
            hkVector4f edge;
            hkVector4f cross;
            calcNormal(verticesB, normalB);
            normalB.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
            hkVector4f unitNormalB = normalB;
            // Q14: named end points give the load order.
            hkVector4f edgeEnd = verticesA[(i + 1) % numVertices];
            hkVector4f edgeStart = verticesA[i];
            edge.setSub(edgeEnd, edgeStart);
            cross.setCross(normalA, unitNormalB);
            edge.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            if (edge.dot<3>(cross).isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                if (m_triangleIsInterior.get(l.m_key) || unitNormalB.dot<3>(normalA).isLess(cosThreshold))
                {
                    isInterior = false;
                    break;
                }
            }
        }

        if (isInterior)
        {
            m_triangleIsInterior.set(key);
        }
    }
}
}   // namespace ns_hknpCompressedMeshShape_flagInteriorTriangles
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141585fc0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

// src: PDB 1.10.155
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

struct hknpCollisionQueryCollector : hkBaseObject
{
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

namespace hkAabbUtil
{
	// src: PC_PDB_2019 0x1417c3bd0
	void __cdecl calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

namespace hkcdStaticTree
{
// src: PDB 1.10.155
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	unsigned char m_xyz[3];

	// src: PC_PDB_2019 0x141578160
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector raw[2], bits[2];
		raw[0].load<1>((const hkUint32*)&childA);
		bits[0].setSplit8To32(raw[0]);
		raw[1].load<1>((const hkUint32*)&childB);
		bits[1].setSplit8To32(raw[1]);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits[0]);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits[1]);
		hkIntVector imaxA; imaxA.setAnd(bits[0], hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits[1], hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

// src: PDB 1.10.155
struct Codec3Axis4 : Codec3Axis
{
	unsigned char m_data;

	// src: PC_PDB_2019 0x1415e8c90
	__forceinline unsigned int isInternal() const { return m_data & 1; }

	// src: PC_PDB_2019 0x1415e5e70
	__forceinline int getDelta() const { return m_data & 0xfe; }
};

// src: PDB 1.10.155
struct Codec3Axis5 : Codec3Axis
{
	unsigned char m_hiData;
	unsigned char m_loData;

	int getDelta() const;
};

// src: PDB 1.10.155
template<typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }

	__forceinline CodecType* getNode(int index) { return &m_nodes[index]; }
	__forceinline const CodecType* getNode(int index, bool useCache) const { (void)useCache; return &m_nodes[index]; }
};

// src: PDB 1.10.155
class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

// src: PDB 1.10.155
class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

// src: PDB 1.10.155
template<typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}
};
} // namespace hkcdStaticTree

// src: PDB 1.10.155
template<typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

// src: PDB 1.10.155
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		unsigned char m_indices[4];
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			unsigned int m_data;
		};
		struct Primitives
		{
			unsigned int m_data;
		};
		struct DataRuns
		{
			unsigned int m_data;
		};

		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155
template<typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

// src: PDB 1.10.155
template<typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	struct BaseBinaryQuery
	{
		Decoder m_decoders[2];
	};
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpBody;
struct hknpShape;
struct hknpShapeKeyMask;

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	unsigned __int64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpCompressedMeshShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

namespace hknpCompressedMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;
};

// src: PDB 1.10.155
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

	// src: PC_PDB_2019 0x1415b7e50
	template<typename NodeContextType>
	__declspec(noalias) void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB); // Q14: intra-TU IPA noalias of processLeaves
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3890
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		hkAabb scaledA = aabbA;
		scaledA.m_min.mul(m_queryShapeInfo->m_shapeScale);
		scaledA.m_max.mul(m_queryShapeInfo->m_shapeScale);

		hkAabb aabbBinA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);

		hkVector4f centerB;
		aabbBinA.getCenter(centerB);
		hkVector4f halfExtentsB;
		aabbBinA.getHalfExtents(halfExtentsB);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(scaledA.m_min, halfExtentsB);
		aabbSum.m_max.setAdd(scaledA.m_max, halfExtentsB);

		hkVector4f closestPoint;
		closestPoint.setMax(aabbSum.m_min, centerB);
		closestPoint.setMin(aabbSum.m_max, closestPoint);
		return centerB.distanceToSquared(closestPoint);
	}

	// src: PC_PDB_2019 0x1415bad60
	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared;
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
		maxDistanceSquared = maxDistanceSquared * maxDistanceSquared;
		return distanceSquared(a.m_aabb, b.m_aabb).isLessEqual(maxDistanceSquared);
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
// src: PDB 1.10.155
template<int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }

	__forceinline ElementType& push()
	{
		return m_stack.expandOne();
	}

	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

// src: PDB 1.10.155
template<template<int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template<typename QueryType>
	struct UseTwoWayBinary
	{
		enum { Exist = 0 };
	};

	template<typename QueryType>
	struct IfProcessSelf
	{
		template<typename NodeContextType>
		__forceinline static unsigned int call(QueryType&, const NodeContextType&)
		{
			return 0;
		}
	};

	template<typename TreeA, typename TreeB>
	struct SlotPair
	{
		__forceinline SlotPair() {}
		__forceinline SlotPair(const typename TreeA::Slot& a, const typename TreeB::Slot& b) : m_nodeA(a), m_nodeB(b) {}

		typename TreeA::Slot m_nodeA;
		typename TreeB::Slot m_nodeB;
	};

	template<typename Queries, int A, int B>
	struct BinaryTrampoline
	{
		template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
		static __forceinline void processLeaves(bool, const TreeA&, const TreeB&, StackType&, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			query.processLeaves(contextA, contextB);
		}
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);
};

// src: PC_PDB_2019 0x141585fc0
template<> template<> void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::binary<hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>(bool self, const hkcdStaticMeshTreeBase::Section& treeA, const hkcdStaticMeshTreeBase::Section& treeB, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >& stackInstance, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* rootContextA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* rootContextB)
{
	typedef hkcdStaticMeshTreeBase::Section TreeA;
	typedef hkcdStaticMeshTreeBase::Section TreeB;
	typedef SlotPair<TreeA, TreeB> PairType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, PairType> LocalStackType;

	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
	const int stackBase = stack.getSize();

	TreeA::NodeContext contextA;
	if (rootContextA) contextA = *rootContextA; else treeA.initializeRootContext(contextA, true);
	TreeB::NodeContext contextB;
	if (rootContextB) contextB = *rootContextB; else treeB.initializeRootContext(contextB, true);
	TreeA::Slot slotA; treeA.setSlotFromContext(contextA, slotA);
	TreeB::Slot slotB; treeB.setSlotFromContext(contextB, slotB);

	if (self || query.processNodes(contextA, contextB))
	{
		for (;;)
		{
			if (self && contextA.m_node == contextB.m_node)
			{
				if (contextA->isInternal())
				{
					TreeA::NodeContext children[2];
					treeA.fetchChildren(contextA, children, true);
					slotA = children[0];
					slotB = children[1];

					stack.push() = PairType(slotB, slotB);

					if (query.processNodes(children[0], children[1]))
					{
						stack.push() = PairType(slotA, slotB);
					}

					slotB = slotA;
					contextA = children[0];
					contextB = contextA;
					continue;
				}
				else if (IfProcessSelf<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>::call(query, contextA))
				{
					BinaryTrampoline<hkcdTreeQueries, 0, 0>::processLeaves(self, treeA, treeB, stack, query, contextA, contextB);
				}
			}
			else if (contextA->isInternal())
			{
				TreeA::NodeContext childrenA[2];
				treeA.fetchChildren(contextA, childrenA, true);

				if (contextB->isInternal())
				{
					if (UseTwoWayBinary<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>::Exist)
					{
						if (treeA.m_nodes.getSize() > treeB.m_nodes.getSize())
							goto descendA;
						else
							goto descendB;
					}

					TreeB::NodeContext childrenB[2];
					treeB.fetchChildren(contextB, childrenB, true);

					const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
					const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
					const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);
					const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);

					TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
					TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

					if (c11)
					{
						stack.push() = PairType(childrenA[1], slotsB1);
					}
					if (c10)
					{
						stack.push() = PairType(childrenA[1], slotsB0);
					}
					if (c01)
					{
						stack.push() = PairType(childrenA[0], slotsB1);
					}
					if (c00)
					{
						stack.push() = PairType(childrenA[0], slotsB0);
					}
				}
				else
				{
				descendA:
					const unsigned int c0 = query.processNodes(childrenA[0], contextB);
					const unsigned int c1 = query.processNodes(childrenA[1], contextB);
					if (c1)
					{
						stack.push() = PairType(childrenA[1], slotB);
					}
					if (c0)
					{
						stack.push() = PairType(childrenA[0], slotB);
					}
				}
			}
			else if (contextB->isInternal())
			{
			descendB:
				TreeB::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);

				const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
				const unsigned int c1 = query.processNodes(contextA, childrenB[1]);

				TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
				TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

				if (c1)
				{
					stack.push() = PairType(slotA, slotsB1);
				}
				if (c0)
				{
					stack.push() = PairType(slotA, slotsB0);
				}
			}
			else
			{
				BinaryTrampoline<hkcdTreeQueries, 0, 0>::processLeaves(self, treeA, treeB, stack, query, contextA, contextB);
			}

			if (stack.getSize() > stackBase)
			{
				const PairType& slotPair = stack.pop();
				slotA = slotPair.m_nodeA;
				slotB = slotPair.m_nodeB;
				treeA.setContextFromSlot(slotA, contextA, true);
				treeB.setContextFromSlot(slotB, contextB, true);
			}
			else
			{
				break;
			}
		}
	}
}
}   // namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x14158a6e0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdStaticMeshTree_build {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// The number of triangles for each primitive type (g_typeToNumTriangles).
extern const int hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[];

// src: Havok 2014.1.0 SDK, hkBitField.h / hkBitField.inl
template <typename ArrayType>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage() : m_numBits(0) {}
    __forceinline void resize(int startBit, int numBits)
    {
        (void)startBit;
        m_numBits = numBits;
        m_words.setSize((numBits + 31) >> 5);
    }
    __forceinline int getOffset() const { return 0; }

    ArrayType m_words;
    int m_numBits;
};

// src: Havok 2014.1.0 SDK, hkBitField.h / hkBitField.inl
template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase() {}
    __forceinline void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }
    __forceinline void resize(int startBit, int numBits) { m_storage.resize(startBit, numBits); }
    __forceinline int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
    }
    __forceinline void clear(int index)
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] &= ~(1 << (index & 31));
    }

    Storage m_storage;
};

// src: Havok 2014.1.0 SDK, hkBitField.h
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
public:
    __forceinline hkBitField() {}
};

// src: PDB 1.10.155 (class and layout)
namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };

    struct Codec3Axis4 : public Codec3Axis
    {
        unsigned char m_data;
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };

    template <typename CODEC>
    class DynamicStorage
    {
    public:
        typedef CODEC Node;
        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
    {
    };

    class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
    {
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        hkAabb m_domain;
    };
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
namespace hkcdDynamicTree
{
    struct AnisotropicMetric
    {
    };

    template <typename DATA>
    struct CodecRaw
    {
        hkAabb m_aabb;
        DATA m_parent;
        DATA m_children[2];
    };

    struct CodecRawUlong : public CodecRaw<unsigned __int64>
    {
    };

    template <int FLAGS, typename METRIC, typename CODEC>
    struct DynamicStorage : public METRIC
    {
        __forceinline DynamicStorage()
        {
        }

        __forceinline void releaseAll()
        {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }

        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };

    template <typename CODEC>
    struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
    {
        __forceinline DefaultDynamicStorage()
        {
        }
    };

    struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
    {
        __forceinline DynamicStoragePtr()
        {
        }
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        __forceinline Tree()
        {
            clear();
        }

        __forceinline void clear()
        {
            releaseAll();
            m_root = 0;
            m_numLeaves = 0;
            m_path = 0;
        }

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}

// src: PDB 1.10.155 (class and layout)
class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int getNumVertices() const = 0;
    virtual int getNumTriangles() const = 0;
    virtual void getVertex(int, hkVector4f&) const = 0;
    virtual void getIndices(int, int*) const = 0;
    virtual unsigned short getTriangleShapeTag(int) const;
    virtual int getNumConvexShapes() const = 0;
    virtual const struct hknpShapeInstance& getConvexShape(int) const = 0;
    virtual unsigned short getConvexShapeTag(int) const;
};

// src: PDB 1.10.155 (class, members and layouts)
namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        struct PrimitiveCache;

        int getNumVertices() const { return m_cInfo.getNumVertices(); }
        int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
        void getVertex(int index, hkVector4f& vertexOut) const;

        const hknpCompressedMeshShapeCinfo& m_cInfo;
        hkArray<PrimitiveCache*, hkContainerHeapAllocator> m_primitiveCaches;
    };
}

// src: PDB 1.10.155 (namespace and class)
namespace hkGeometryUtils
{
    class IVertices
    {
    public:
        virtual ~IVertices();
        virtual int getNumVertices() const = 0;
        virtual void getVertex(int, hkVector4f&) const = 0;
        virtual bool isWeldingAllowed(int, int) const;
    };
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type { INVALID = 0, TRIANGLE = 1, QUAD = 2, CUSTOM = 3 };

        static __forceinline Type getType(int i0, int i1, int i2, int i3)
        {
            if (i3 == i2)
            {
                if (i2 == i1)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (i0 == 0xde && i1 == 0xad && i2 == 0xde && i3 == 0xad)
                return INVALID;
            return QUAD;
        }

        __forceinline Type getType() const
        {
            return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]);
        }

        __forceinline int getNumTriangles() const
        {
            return hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[getType()];
        }

        unsigned char m_indices[4];
        static const int g_typeToNumTriangles[4];
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int getFirstShared() const { return m_data >> 8; }
            unsigned int getFirstLocal() const { return (unsigned char)m_data; }

            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned int getFirst() const { return m_data >> 8; }
            unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        struct DataRuns
        {
            unsigned int getFirst() const { return m_data >> 8; }
            unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    template <typename VALUETYPE>
    struct PrimitiveDataRunBase
    {
        VALUETYPE m_value;
        unsigned char m_index;
        unsigned char m_count;
    };

    struct CodecParameters
    {
        CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
        void load(const float* const data)
        {
            m_origin.load<4, HK_IO_BYTE_ALIGNED>(data);
            m_scale.load<3, HK_IO_BYTE_ALIGNED>(data + 3);
            m_scale.zeroComponent<3>();
        }

        hkVector4f m_origin;
        hkVector4f m_scale;
    };

    struct BuildConfig
    {
        enum Vrp { VRP_EMBED_ADAPTIVE = 0, VRP_EMBED_GLOBAL = 1, VRP_EXTERN = 2 };
        enum Pbd { PBD_IGNORE = 0, PBD_MARK = 1, PBD_REMOVE = 2 };

        hkBool m_globalOptimizations;
        hkBool m_compactData;
        hkBool m_forceConvexQuads;
        hkBool m_preserveVertexOrder;
        hkBool m_vertexHasFlags;
        int m_balanceThreshold;
        Vrp m_vrp;
        Pbd m_pbd;
        int m_verbosity;
        hkBool m_weldVertices;
        float m_weldTolerance;
        float m_convexRadius;
        float m_degenerateTolerance;
        float m_maxCompressionError;
    };

    struct BuildMapping
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndexToKey;
        hkArray<unsigned int, hkContainerHeapAllocator> m_customIndexToKey;
        hkArray<unsigned char, hkContainerHeapAllocator> m_triangleVertexRotations;
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey(unsigned int key) { setPrimitiveKey(key); }
        ExpandedPrimitiveKey() {}
        void setPrimitiveKey(unsigned int key)
        {
            m_section = (int)(key >> 8);
            m_primitive = (int)((key >> 1) & 0x7f);
            m_triangle = (int)(key & 1);
        }
        unsigned int getPrimitiveKey() const { return (m_section << 8) | (m_primitive << 1) | m_triangle; }

        int m_section;
        int m_primitive;
        int m_triangle;
    };

    struct MemoryStatistics
    {
        int m_collisionSize;
        int m_geometrySize;
        int m_dataSize;
        int m_totalSize;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (classes, bases, members and layouts)
struct hknpCompressedMeshShapeTreeDataRunData
{
    unsigned short m_data;
};

// src: PDB 1.10.155 (class, base and layout)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (class and layout)
template <typename KEYTYPE, typename PLAYER, int NUMBITS0, int NUMBITS1>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PC_PDB_2019 0x1416a2a20
namespace hkcdTriangleUtil
{
    unsigned int isDegenerate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& tolerance);
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct EdgeBase
    {
        unsigned int m_t : 30;
        unsigned int m_s : 2;
    };

    struct Quad
    {
        Quad() {}
        unsigned int operator<(const Quad&) const;

        EdgeBase m_edges[2];
        float m_value;
    };

    struct SubTree
    {
        SubTree() {}
        SubTree(const struct DynamicTree&, unsigned __int64, int);

        unsigned __int64 m_node;
        int m_layer;
        int m_numLeaves;
        int m_numVertices;
    };

    struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
    {
        DynamicTree() {}
        ~DynamicTree() {}
    };

    struct Decoder
    {
        __forceinline void initialize(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
        {
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = -1;
            m_nodeSectionIndex = -1;
        }

        __forceinline void setSection(int section, bool requireSectionTree = false)
        {
            if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section))
            {
                m_section = &m_mesh->m_sections[section];
                m_nodeSectionIndex = section;
                m_sectionIndex = section;
                m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
                m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
                m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
                m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
                m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
                m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
                m_packedParms.load(m_section->m_codecParms);
                m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
            }
        }

        void setSection(const hkcdStaticMeshTreeBase::Section*& section)
        {
            setSection((int)(section - m_mesh->m_sections.begin()), true);
        }

        __forceinline int getSection() const { return m_sectionIndex; }
        __forceinline int getPrimitiveTriangleCount(int primitiveIndex) const { return m_primitives[primitiveIndex].getNumTriangles(); }
        __forceinline unsigned int getPrimitiveKey(int primitive, int triangle) const { return (((unsigned int)m_sectionIndex) << 8) | (primitive << 1) | triangle; }

        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
        const hkcdStaticMeshTree<CONFIG, DATARUN>* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned int* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    struct Iterator : public Decoder
    {
        enum Action { ACTION_INVALID = 0, ACTION_NEXT_TRIANGLE = 1, ACTION_NEXT_PRIMITIVE = 2, ACTION_NEXT_SECTION = 3 };

        __forceinline Iterator(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
            : m_currentSection(0)
            , m_currentPrimitive(0)
            , m_currentTriangle(0)
            , m_valid(false)
        {
            initialize(mesh);
            if (mesh->m_sections.getSize() != 0)
            {
                m_valid = true;
                setSection(0, false);
            }
        }

        __forceinline hkBool isValid() const { return m_valid; }
        __forceinline unsigned int getKey() const { return getPrimitiveKey(m_currentPrimitive, m_currentTriangle); }

        __forceinline Action nextTriangle()
        {
            if (++m_currentTriangle < getPrimitiveTriangleCount(m_currentPrimitive))
                return ACTION_NEXT_TRIANGLE;
            m_currentTriangle = 0;
            if (++m_currentPrimitive < (int)m_section->m_primitives.getCount())
                return ACTION_NEXT_PRIMITIVE;
            m_currentPrimitive = 0;
            if (++m_currentSection >= m_mesh->m_sections.getSize())
            {
                m_currentSection = -1;
                m_valid = false;
                return ACTION_INVALID;
            }
            setSection(m_currentSection, true);
            return ACTION_NEXT_SECTION;
        }

        __forceinline hkBool nextPrimitive()
        {
            while (nextTriangle() == ACTION_NEXT_TRIANGLE && m_valid)
            {
            }
            return m_valid;
        }

        int m_currentSection;
        int m_currentPrimitive;
        int m_currentTriangle;
        hkBool m_valid;
    };

    template <typename PROVIDER>
    struct BuildGeometryProvider : public hkGeometryUtils::IVertices
    {
        __forceinline BuildGeometryProvider(const PROVIDER& provider) : m_provider(provider)
        {
            m_vMap.setSize(provider.getNumVertices());
            for (int i = 0; i < m_vMap.getSize(); ++i)
                m_vMap[i] = i;
            m_validTriangles.resize(0, provider.getNumTriangles());
            m_validTriangles.assignAll(1);
        }

        virtual ~BuildGeometryProvider();
        int getNumVertices() const { return m_provider.getNumVertices(); }
        void getVertex(int index, hkVector4f& vertexOut) const { m_provider.getVertex(index, vertexOut); }
        int isValid(int index) const { return m_validTriangles.get(index); }
        void clrValid(int index) { m_validTriangles.clear(index); }

        const PROVIDER& m_provider;
        hkArray<int, hkContainerHeapAllocator> m_vMap;
        hkBitField m_validTriangles;
    };

    struct Utilities
    {
        struct QuantizersInfos
        {
            QuantizersInfos() : m_numTags(0)
            {
                for (int i = 0; i < 3; ++i)
                {
                    m_count[i] = 0;
                    m_size[i] = 0;
                }
            }

            int m_size[3];
            int m_count[3];
            int m_numTags;
        };

        template <typename PROVIDER>
        static bool buildStep12(const hkcdStaticMeshTreeBase::BuildConfig& config, PROVIDER& provider, hkcdStaticMeshTreeBase::BuildMapping& mapping, hkArray<Quad, hkContainerHeapAllocator>& quads, hkArray<SubTree, hkContainerHeapAllocator>& roots, DynamicTree& masterTree);
        template <typename PROVIDER>
        static bool buildStep3(const hkcdStaticMeshTreeBase::BuildConfig& config, QuantizersInfos& qInfos, PROVIDER& provider, hkcdStaticMeshTreeBase::BuildMapping& mapping, hkArray<Quad, hkContainerHeapAllocator>& quads, hkArray<SubTree, hkContainerHeapAllocator>& roots, DynamicTree& masterTree, hkcdStaticMeshTree<CONFIG, DATARUN>& mesh);
    };

    template <typename PROVIDER>
    bool build(const hkcdStaticMeshTreeBase::BuildConfig& baseConfig, const PROVIDER& baseProvider, hkcdStaticMeshTreeBase::BuildMapping& mapping);

    void clear();
    unsigned int getFirstKey() const
    {
        if (m_sections.getSize() == 0)
            return 0xffffffff;
        return 0;
    }
    unsigned int getNextKey(unsigned int primitiveKey) const
    {
        hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
        const hkcdStaticMeshTreeBase::Section& sec = m_sections[expKey.m_section];
        const hkcdStaticMeshTreeBase::Primitive& prim = m_primitives[sec.m_primitives.getFirst() + expKey.m_primitive];
        if (expKey.m_triangle < prim.getNumTriangles() - 1)
        {
            ++expKey.m_triangle;
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        }
        expKey.m_triangle = 0;
        if (++expKey.m_primitive < (int)sec.m_primitives.getCount())
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        expKey.m_primitive = 0;
        if (++expKey.m_section < m_sections.getSize())
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        return 0xffffffff;
    }
    void getTriangleVertices(unsigned int primitiveKey, hkVector4f* verticesOut) const;
    int getQuadVertices(unsigned int primitiveKey, hkVector4f* verticesOut) const;
    int getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics& stats) const
    {
        stats.m_collisionSize = m_nodes.getSize() * sizeof(hkcdStaticTree::Codec3Axis5);
        for (int i = 0; i < m_sections.getSize(); ++i)
            stats.m_collisionSize += m_sections[i].m_nodes.getSize() * sizeof(hkcdStaticTree::Codec3Axis4);
        stats.m_geometrySize = sizeof(*this);
        stats.m_geometrySize += m_sections.getSize() * sizeof(hkcdStaticMeshTreeBase::Section);
        stats.m_geometrySize += m_primitives.getSize() * sizeof(hkcdStaticMeshTreeBase::Primitive);
        stats.m_geometrySize += m_packedVertices.getSize() * sizeof(unsigned int);
        stats.m_geometrySize += m_sharedVertices.getSize() * sizeof(unsigned __int64);
        stats.m_geometrySize += m_sharedVerticesIndex.getSize() * sizeof(unsigned short);
        stats.m_dataSize = m_primitiveDataRuns.getSize() * sizeof(DATARUN);
        stats.m_totalSize = stats.m_collisionSize + stats.m_geometrySize + stats.m_dataSize;
        return stats.m_totalSize;
    }

    hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PC_PDB_2019 0x14158a6e0
template <>
template <>
bool hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::build<hknpCompressedMeshShapeInternals::GeometryProvider>(const hkcdStaticMeshTreeBase::BuildConfig& baseConfig, const hknpCompressedMeshShapeInternals::GeometryProvider& baseProvider, hkcdStaticMeshTreeBase::BuildMapping& mapping)
{
    typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTree;
    typedef MeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> BuildProvider;
    typedef MeshTree::Utilities::QuantizersInfos QuantizersInfos;

    BuildProvider provider(baseProvider);
    hkcdStaticMeshTreeBase::BuildConfig config = baseConfig;
    QuantizersInfos qInfos;

    for (;;)
    {
        clear();
        bool rebuild = false;
        {
            hkArray<MeshTree::Quad, hkContainerHeapAllocator> quads;
            MeshTree::DynamicTree masterTree;
            hkArray<MeshTree::SubTree, hkContainerHeapAllocator> roots;
            if (!MeshTree::Utilities::buildStep12<BuildProvider>(config, provider, mapping, quads, roots, masterTree))
                return false;
            if (!MeshTree::Utilities::buildStep3<BuildProvider>(config, qInfos, provider, mapping, quads, roots, masterTree, *this))
                return false;
        }

        m_numPrimitiveKeys = 0;
        for (int i = 0; i < m_primitives.getSize(); ++i)
            m_numPrimitiveKeys += m_primitives[i].getType() == hkcdStaticMeshTreeBase::Primitive::QUAD ? 2 : 1;

        unsigned int maxKey = 0;
        for (unsigned int key = getFirstKey(); key != 0xffffffff; key = getNextKey(key))
        {
            maxKey = hkMath::max2(key, maxKey);
        }
        m_maxKeyValue = maxKey;

        m_bitsPerKey = 0;
        {
            unsigned int key = maxKey + 1;
            while (key != 0)
            {
                ++m_bitsPerKey;
                key >>= 1;
            }
        }
        m_bitsPerKey = (m_bitsPerKey == 0 && m_numPrimitiveKeys != 0) ? 1 : m_bitsPerKey;

        if (config.m_vrp != hkcdStaticMeshTreeBase::BuildConfig::VRP_EXTERN)
        {
            hkSimdFloat32 tolerance;
            tolerance.setFromFloat(config.m_degenerateTolerance);
            int numDegenerated = 0;

            switch (config.m_pbd)
            {
            case hkcdStaticMeshTreeBase::BuildConfig::PBD_MARK:
            {
                for (MeshTree::Iterator iterator(this); iterator.isValid(); iterator.nextPrimitive())
                {
                    const unsigned int key = iterator.getKey();
                    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
                    hkcdStaticMeshTreeBase::Primitive& primitive = const_cast<hkcdStaticMeshTreeBase::Primitive&>(m_primitives[m_sections[expKey.m_section].m_primitives.getFirst() + expKey.m_primitive]);
                    const int numTriangles = primitive.getNumTriangles();
                    if (numTriangles != 0)
                    {
                        hkVector4f vertices[4];
                        getQuadVertices(key, vertices);
                        if (numTriangles > 1 && hkcdTriangleUtil::isDegenerate(vertices[0], vertices[2], vertices[3], tolerance))
                        {
                            primitive.m_indices[3] = primitive.m_indices[2];
                            ++numDegenerated;
                            const int index = mapping.m_triangleIndexToKey.indexOf(key + 1);
                            mapping.m_triangleIndexToKey[index] = 0xffffffff;
                        }
                        if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
                        {
                            if (primitive.m_indices[2] == primitive.m_indices[3])
                            {
                                *reinterpret_cast<unsigned int*>(primitive.m_indices) = 0xaddeadde;
                            }
                            else
                            {
                                primitive.m_indices[1] = primitive.m_indices[2];
                                primitive.m_indices[2] = primitive.m_indices[3];
                            }
                            ++numDegenerated;
                            const int index = mapping.m_triangleIndexToKey.indexOf(key);
                            mapping.m_triangleIndexToKey[index] = 0xffffffff;
                        }
                    }
                }
                if ((config.m_verbosity & 1) != 0 && numDegenerated != 0)
                {
                    char reportBuf[512];
                    {
                        hkErrStream ostr(reportBuf, sizeof(reportBuf));
                        ostr << "Found " << numDegenerated << " degenerated triangle(s) after build, marking them as invalid.";
                        hkError::messageReport(0, reportBuf, 0, 0);
                    }
                }
            }
            break;
            case hkcdStaticMeshTreeBase::BuildConfig::PBD_REMOVE:
            {
                for (MeshTree::Iterator iterator(this); iterator.isValid(); iterator.nextTriangle())
                {
                    const unsigned int key = iterator.getKey();
                    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
                    const int numTriangles = m_primitives[m_sections[expKey.m_section].m_primitives.getFirst() + expKey.m_primitive].getNumTriangles();
                    if (numTriangles != 0)
                    {
                        const int index = mapping.m_triangleIndexToKey.indexOf(key);
                        if (provider.isValid(index))
                        {
                            hkVector4f vertices[3];
                            getTriangleVertices(key, vertices);
                            if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
                            {
                                provider.clrValid(index);
                                ++numDegenerated;
                            }
                        }
                    }
                }
                if (numDegenerated != 0)
                {
                    config.m_weldVertices = false;
                    if (config.m_verbosity & 1)
                    {
                        char reportBuf[512];
                        {
                            hkErrStream ostr(reportBuf, sizeof(reportBuf));
                            ostr << "Found " << numDegenerated << " degenerated triangle(s) after build, rebuilding.";
                            hkError::messageReport(0, reportBuf, 0, 0);
                        }
                    }
                    rebuild = true;
                }
            }
            break;
            }
        }
        if (!rebuild)
            break;
    }

    if (config.m_verbosity & 2)
    {
        char reportBuf[512];
        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "==== Statistics for " << static_cast<const void*>(this) << " =====\n";
            hkError::messageReport(0, reportBuf, 0, 0);
        }

        hkcdStaticMeshTreeBase::MemoryStatistics stats;
        getMemoryFootPrint(stats);

        hkStringBuf text;
        text.appendPrintf("Total size: %d Kb\n", (stats.m_totalSize + 0x200) >> 10);
        text.appendPrintf("Collision: %d (%d%%)\n", stats.m_collisionSize, (stats.m_collisionSize * 100 + 50) / stats.m_totalSize);
        text.appendPrintf("Geometry: %d (%d%%)\n", stats.m_geometrySize, (stats.m_geometrySize * 100 + 50) / stats.m_totalSize);
        text.appendPrintf("Data: %d (%d%%)\n", stats.m_dataSize, (stats.m_dataSize * 100 + 50) / stats.m_totalSize);

        int csum = hkMath::max2(1, qInfos.m_count[0] + qInfos.m_count[1] + qInfos.m_count[2]);
        text.appendPrintf("Compression 'CM_GLOBAL' : %d (%d%%)\n", qInfos.m_count[0], (qInfos.m_count[0] * 100 + 50) / csum);
        text.appendPrintf("Compression 'CM_LOCAL_4' : %d (%d%%)\n", qInfos.m_count[1], (qInfos.m_count[1] * 100 + 50) / csum);
        text.appendPrintf("Compression 'CM_LOCAL_2' : %d (%d%%)\n", qInfos.m_count[2], (qInfos.m_count[2] * 100 + 50) / csum);
        text.appendPrintf("Tags: %d (%d bytes)\n", qInfos.m_numTags, qInfos.m_numTags * sizeof(unsigned short));

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        int minLeavesPerSection = 256;
        int maxLeavesPerSection = 0;
        int avgLeavesPerSection = 0;
        if (m_sections.getSize() != 0)
        {
            for (int i = 0; i < m_sections.getSize(); ++i)
            {
                const int numLeaves = (m_sections[i].m_nodes.getSize() + 1) >> 1;
                minLeavesPerSection = hkMath::min2(minLeavesPerSection, numLeaves);
                maxLeavesPerSection = hkMath::max2(maxLeavesPerSection, numLeaves);
                avgLeavesPerSection += numLeaves;
            }
            avgLeavesPerSection /= m_sections.getSize();
        }

        text.appendPrintf("Number of pages: %u\n", (unsigned int)(m_sections.back().m_page + 1));
        text.appendPrintf("Number of sections: %d\n", m_sections.getSize());
        text.appendPrintf("Number of primitives: %d\n", m_primitives.getSize());
        text.appendPrintf("Number of shared indices: %d\n", m_sharedVerticesIndex.getSize());
        text.appendPrintf("Number of shared vertices: %d\n", m_sharedVertices.getSize());
        text.appendPrintf("Number of packed vertices: %d\n", m_packedVertices.getSize());
        text.appendPrintf("Number of data-runs: %d\n", m_primitiveDataRuns.getSize());
        text.appendPrintf("Number of keys: %d\n", m_numPrimitiveKeys);
        text.appendPrintf("Min. keys per section: %d\n", minLeavesPerSection);
        text.appendPrintf("Max. keys per section: %d\n", maxLeavesPerSection);
        text.appendPrintf("Avg. keys per section: %d\n", avgLeavesPerSection);
        text.appendPrintf("Data to primitive ratio: %f\n", (double)((float)m_primitiveDataRuns.getSize() / (float)m_primitives.getSize()));
        text.appendPrintf("Bits per key: %d\n", m_bitsPerKey);
        text.appendPrintf("Max key value: %u\n", m_maxKeyValue);

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        int totalPrims = m_primitives.getSize();
        int numInvalids = 0;
        int numQuads = 0;
        int numTris = 0;
        int numCustoms = 0;
        for (int i = 0; i < totalPrims; ++i)
        {
            switch (m_primitives[i].getType())
            {
            case hkcdStaticMeshTreeBase::Primitive::INVALID:
                ++numInvalids;
                break;
            case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
                ++numTris;
                break;
            case hkcdStaticMeshTreeBase::Primitive::QUAD:
                ++numQuads;
                break;
            case hkcdStaticMeshTreeBase::Primitive::CUSTOM:
                ++numCustoms;
                break;
            }
        }
        text.appendPrintf("Quads: %d(%d%%) Triangles: %d(%d%%) Customs: %d(%d%%) Invalids: %d(%d%%)\n",
            numQuads, (numQuads * 100 + 50) / totalPrims,
            numTris, (numTris * 100 + 50) / totalPrims,
            numCustoms, (numCustoms * 100 + 50) / totalPrims,
            numInvalids, (numInvalids * 100 + 50) / totalPrims);

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "=====================";
            hkError::messageReport(0, reportBuf, 0, 0);
        }
    }

    return true;
}
}   // namespace ns_hkcdStaticMeshTree_build
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
