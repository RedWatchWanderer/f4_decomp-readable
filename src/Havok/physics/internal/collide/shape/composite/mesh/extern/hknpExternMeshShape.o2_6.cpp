// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x141680470
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_5 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141680470
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_3(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_5

// @f4 0x1416807a0
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_6 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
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

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf_hkVector4f(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void
hknpExternMeshShapeInternals::RayCastQuery::processLeaf(const LeafContext &leaf,
                                                        const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = real_7f7fffee;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos_hkTransformf_hkVector4f(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Query> struct RayCastWrapperExternal {
    Query *m_query;
    hkcdRay m_ray;
    template <class Context>
    __forceinline void processLeaf(const Context &leaf) const {
      m_query->processLeaf(leaf, m_ray);
    }
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>
        RayWrapper;

template <class Storage>
template <class Query>
void hkcdStaticTree::Tree<Storage>::processLeaf(Query &query,
                                                const NodeContext &leaf) const {
  query.processLeaf(leaf);
}
// src: SYMBOL 0x1416807a0
template void
hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<RayWrapper>(
    RayWrapper &, const LeafContext &) const;
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpExternMeshShape_6

// @f4 0x141680c60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processLeaf_hknpExternMeshShape {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = m_query->m_shape;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141680c60
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>
//     ::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void hkcdTreeQueries_AabbCastWrapperExternal_processLeaf(const hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>* self, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    self->processLeaf(leaf);
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processLeaf_hknpExternMeshShape
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141692300
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpExternMeshShape_2 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb);

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141692300
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeafNmp(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb)
{
    return processLeaf(leaf);
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpExternMeshShape_2

// @f4 0x141692840
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaf_hknpExternMeshShape_2 {
// Mask of the shape-key bits a key path of the given length has already used.
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;
class hknpShapeKeyMask;

// src: PDB 1.10.155
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
};

// src: PDB 1.10.155
struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

// src: PDB 1.10.155
struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

// src: PDB 1.10.155
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyId;

// The body members this query reads; the rest of the layout is not needed here.
// src: PDB 1.10.155
class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

// src: PDB 1.10.155
class hknpCollisionFilter : public hkReferencedObject
{
public:
    // Both filter inputs sit on 16-byte stack slots.
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

// src: PDB 1.10.155
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo,
        hknpMaterialId* materialId, hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

// src: PDB 1.10.155
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

// src: PDB 1.10.155
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155
struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

// src: PDB 1.10.155
struct hknpCollisionResult
{
    // src: PDB 1.10.155
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult* hit) = 0;
    virtual bool hasHit() = 0;
    virtual int getNumHits() = 0;
    virtual const hknpCollisionResult* getHits() = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155
template <typename TYPE>
struct hknpSparseCompactMap;

// src: PDB 1.10.155
template <>
struct hknpSparseCompactMap<hkUint16>
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
    virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    virtual bool isMutable() const = 0;
};

// src: PDB 1.10.155
class hknpExternMeshShape : public hknpCompositeShape
{
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const void* m_boundingVolumeData;
};

namespace hknpExternMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseQuery
{
    const hknpExternMeshShape* m_targetShape;
};

// src: PDB 1.10.155
template <typename COLLECTOR>
struct AabbOverlaps : BaseQuery
{
    void processSimdTreeLeaf(hkUint32 leafData);

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(&hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(&hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141692840
template <>
void hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processSimdTreeLeaf(hkUint32 leafData)
{
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafData, m_targetShape->m_numShapeKeyBits);

    if (m_queryContext->m_shapeTagCodec)
    {
        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
        const hkUint16 shapeTag = m_targetShape->m_geometry->getTriangleShapeTag(leafData);
        m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
            m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryFilterInput;
            queryFilterInput.m_filterData = m_query->m_filterData;
            queryFilterInput.m_body = m_queryShapeInfo->m_body;
            queryFilterInput.m_rootShape = m_queryShapeInfo->m_rootShape;
            queryFilterInput.m_parentShape = m_queryShapeInfo->m_parentShape;
            queryFilterInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryFilterInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetFilterInput;
            targetFilterInput.m_filterData = targetShapeFilterData;
            targetFilterInput.m_body = m_targetShapeInfo->m_body;
            targetFilterInput.m_rootShape = m_targetShapeInfo->m_rootShape;
            targetFilterInput.m_parentShape = m_targetShape;
            targetFilterInput.m_shapeKey = shapeKey;
            targetFilterInput.m_shape = 0;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                    queryFilterInput, targetFilterInput))
            {
                return;
            }
        }

        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
            targetShapeFilterData, m_collector);
    }
    else
    {
        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
    }
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaf_hknpExternMeshShape_2

// @f4 0x141692b10
namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processSimdTreeLeaf {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    // The triangle normal, as hkVector4Util::setNormalOfTriangle computes it; the game's cross product multiplies
    // the shuffled second edge by the first (the shared header has the operands the other way round).
    hkVector4f ba; ba.setSub(b, a);
    hkVector4f ca; ca.setSub(c, a);
    {
      const hkQuadFloat32 cross0 = _mm_mul_ps(_mm_shuffle_ps(ca.m_quad, ca.m_quad, 0xc9), ba.m_quad);
      const hkQuadFloat32 cross1 = _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(ba.m_quad, ba.m_quad, 0xc9));
      const hkQuadFloat32 diff = _mm_sub_ps(cross0, cross1);
      normal.m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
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

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos_hkTransformf_hkVector4f(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float real_7f7fffee;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(int leafShapeKey, const hkcdRay &ray);
  bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(int leafShapeKey,
                                                             const hkcdRay &ray) {
  const unsigned leafData = leafShapeKey;
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = real_7f7fffee;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos_hkTransformf_hkVector4f(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}


// src: PC_PDB_2019 0x141692b10
bool hknpExternMeshShapeInternals::RayCastQuery::processSimdTreeLeaf(unsigned int leafData, const hkcdRay &ray) {
  processLeaf(leafData, ray);
  return m_collector->hasHit();
}
}   // namespace ns_hknpExternMeshShapeInternals_RayCastQuery_processSimdTreeLeaf

// @f4 0x141692fc0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled_processSimdTreeLeaf {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1416918b0
class hknpBody;
class hknpShapeKeyMask;
class hkRefCountedProperties;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionDispatchType { enum Enum { CONVEX = 0 }; };
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

template<class T> class hkRelArray {
public:
    unsigned short m_size;
    unsigned short m_offset;
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum { IS_CONVEX = 1 };
    hkFlags<FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};
class hknpConvexShape : public hknpShape {
public: __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face;
    __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:

};
template<class T> class hknpSparseCompactMap {
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual bool isMutable() const;
    virtual void getTriangleVertices(int key,hkVector4f* vertices) const = 0;
    virtual unsigned short getTriangleShapeTag(int key) const = 0;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};
struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(0xffffffff),m_size(0) {}
    unsigned int makeKey(unsigned int key,int bits) const {
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | (((key+1) << (sizeof(unsigned int)*8-(m_size+bits)))-1);
    }
    void appendSubKey(unsigned int key,int bits) {
        m_key = makeKey(key,bits);
        m_size += bits;
    }
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
    void operator=(const hknpShapeQueryInfo& other) {
        m_body=other.m_body; m_rootShape=other.m_rootShape; m_parentShape=other.m_parentShape;
        m_shapeKeyPath=other.m_shapeKeyPath; m_shapeToWorld=other.m_shapeToWorld;
        m_shapeKeyMask=0; m_shapeIsScaled=other.m_shapeIsScaled; m_shapeScaleMode=other.m_shapeScaleMode;
        m_shapeScale=other.m_shapeScale; m_shapeScaleOffset=other.m_shapeScaleOffset;
        m_shapeConvexRadius=other.m_shapeConvexRadius;
    }
};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() : hkHandle(65535) {} };
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
    void operator=(const hknpQueryFilterData& x) {
        m_materialId=x.m_materialId; m_collisionFilterInfo=x.m_collisionFilterInfo; m_userData=x.m_userData;
    }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const class hknpWorld&,struct hknpBodyIdPair*,int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const = 0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
    virtual void decode(unsigned short,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,const hknpShape*,unsigned int,const hknpShape*,hknpQueryFilterData*) const = 0;
};
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase {
public:
    void castShape(hknpCollisionQueryContext*,const hknpShapeCastQuery&,const hknpShapeQueryInfo&,const hknpShape*,const hknpQueryFilterData&,const hknpShapeQueryInfo&,const hkTransformf&,bool,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};
namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
struct ShapeCastQueryBase : BaseQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
    void processLeaf(int leafShapeKey);
};
}
__forceinline void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(int leafShapeKey) {
    unsigned int targetShapeKey=m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hkVector4f vertices[3];
    m_targetShape->getGeometry()->getTriangleVertices(leafShapeKey,vertices);
    vertices[0].setInt24W(0); vertices[1].setInt24W(1); vertices[2].setInt24W(2);
    hknpTriangleShape* targetTriangleShape=m_queryContext->m_targetTriangle;
    {
        hkcdVertex* storedVertices = targetTriangleShape->m_vertices.begin();
        hkVector4f* planes = targetTriangleShape->m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1],vertices[0]);
        ac.setSub(vertices[2],vertices[0]);
        plane.setCross(ab,ac);
        hkSimdFloat32 inverseLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(inverseLength);
        static_cast<hkVector4f&>(storedVertices[0]) = vertices[0];
        static_cast<hkVector4f&>(storedVertices[1]) = vertices[1];
        static_cast<hkVector4f&>(storedVertices[2]) = vertices[2];
        static_cast<hkVector4f&>(storedVertices[3]) = vertices[0];
        storedVertices[0].setInt24W(0);
        storedVertices[1].setInt24W(1);
        storedVertices[2].setInt24W(2);
        storedVertices[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
    targetTriangleShape->m_convexRadius=m_targetShape->m_convexRadius;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo=*m_targetShapeInfo;
    targetShapeInfo.m_parentShape=m_targetShape;
    targetShapeInfo.m_shapeKeyPath.appendSubKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hknpQueryFilterData targetChildShapeFilterData=*m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
        unsigned short targetShapeTag=m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);
        m_targetShapeTagCodec->decode(targetShapeTag,hknpCollisionQueryType::SHAPE_CAST,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,m_targetShape,targetShapeKey,targetTriangleShape,&targetChildShapeFilterData);
        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData=m_query->m_filterData;
            shapeFilterInputA.m_body=m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape=m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape=m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape=m_query->m_shape;
            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData=targetChildShapeFilterData;
            shapeFilterInputB.m_body=m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape=m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape=m_targetShape;
            shapeFilterInputB.m_shapeKey=targetShapeKey;
            shapeFilterInputB.m_shape=targetTriangleShape;
            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,!m_queryAndTargetSwapped,shapeFilterInputA,shapeFilterInputB)) return;
        }
    }
    m_queryContext->m_dispatcher->castShape(m_queryContext,*m_query,*m_queryShapeInfo,targetTriangleShape,targetChildShapeFilterData,targetShapeInfo,m_queryToMesh,m_queryAndTargetSwapped,m_collector,m_startCollector);
}

struct hkcdRay;
class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual void addHit(const void* hit);
    virtual bool hasHit() const;
    virtual bool getEarlyOut() const;
};
namespace hknpExternMeshShapeInternals {
struct ShapeCastQueryUnscaled : ShapeCastQueryBase {
    bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay& ray, const hkVector4f& halfExtents);
};
}
// src: PC_PDB_2019 0x141692fc0
bool hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processSimdTreeLeaf(unsigned int leafData, const hkcdRay&, const hkVector4f&) {
    processLeaf(leafData);
    return m_collector->getEarlyOut();
}

static_assert(sizeof(hknpShape)==48,"Shape size");
static_assert(sizeof(hknpConvexShape)==64,"Convex shape size");
static_assert(sizeof(hknpConvexPolytopeShape)==80,"Polytope shape size");
static_assert(sizeof(hknpTriangleShape)==80,"Triangle shape size");
static_assert(offsetof(hknpConvexShape,m_vertices)==48,"Vertices offset");
static_assert(offsetof(hknpConvexPolytopeShape,m_planes)==64,"Planes offset");
static_assert(sizeof(hknpCompositeShape)==96,"Composite shape size");
static_assert(sizeof(hknpExternMeshShape)==112,"Mesh shape size");
static_assert(offsetof(hknpExternMeshShape,m_geometry)==96,"Geometry offset");
static_assert(sizeof(hknpShapeKeyPath)==8,"Key path size");
static_assert(sizeof(hknpShapeQueryInfo)==96,"Shape query info size");
static_assert(sizeof(hknpQueryFilterData)==16,"Query filter data size");
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56,"Filter input size");
static_assert(sizeof(hknpCollisionQueryContext)==40,"Query context size");
static_assert(offsetof(hknpShapeCastQuery,m_shape)==32,"Query shape offset");
static_assert(sizeof(hknpExternMeshShapeInternals::ShapeCastQueryBase)==160,"Leaf query size");
}   // namespace ns_hknpExternMeshShapeInternals_ShapeCastQueryUnscaled_processSimdTreeLeaf
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
