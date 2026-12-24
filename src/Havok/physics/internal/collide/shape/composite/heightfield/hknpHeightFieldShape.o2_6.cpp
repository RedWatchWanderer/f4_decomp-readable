// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414e8520
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpHeightFieldShape_getCellMinMax {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape


struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
    struct Cache;
};
template <class T> class hkBlockStream {
  public:
    class Writer;
};
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void *m_properties;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                             const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                             class hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                                const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                               const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                               const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                               hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
  public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo &);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

struct hknpQueryAabbNmpUtil {
    static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child, hkAabb *nmp);
    template <int Mode>
    static __forceinline unsigned overlaps(const hkAabb &query, const hkAabb &child, hkAabb *nmp) {
        if (Mode)
            return checkOverlapWithNmp(query, child, nmp);
        hkVector4fComparison upper = child.m_min.lessEqual(query.m_max);
        hkVector4fComparison lower = query.m_min.lessEqual(child.m_max);
        hkVector4fComparison mask;
        mask.setAnd(lower, upper);
        return mask.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};

template <int Mode>
__forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                                           const hkAabb &aabb, const hkVector4f &minY, const hkVector4f &maxY,
                                           int x, int z, int nextlevel, const hkAabb &intAabb,
                                           hkAabb *nmpInOut) {
    --stackSize;
    hkVector4f center;
    const hkVector4f lower = aabb.m_min;
    const hkVector4f upper = aabb.m_max;
    aabb.getCenter(center);
    hkVector4fComparison masks[4];
    hkAabb aabb0, aabb1, aabb2, aabb3;
    masks[3].set(hkVector4ComparisonMask::MASK_Z);
    masks[2].set(hkVector4ComparisonMask::MASK_XZ);
    masks[1].set(hkVector4ComparisonMask::MASK_X);
    masks[0].set(hkVector4ComparisonMask::MASK_NONE);
    aabb0.m_min.setSelect(masks[0], center, lower);
    aabb0.m_max.setSelect(masks[0], upper, center);
    aabb0.m_min.setComponent<1>(minY.getComponent<0>());
    aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
    aabb1.m_min.setSelect(masks[1], center, lower);
    aabb1.m_max.setSelect(masks[1], upper, center);
    aabb1.m_min.setComponent<1>(minY.getComponent<1>());
    aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
    aabb2.m_min.setSelect(masks[2], center, lower);
    aabb2.m_max.setSelect(masks[2], upper, center);
    aabb2.m_min.setComponent<1>(minY.getComponent<2>());
    aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
    aabb3.m_min.setSelect(masks[3], center, lower);
    aabb3.m_max.setSelect(masks[3], upper, center);
    aabb3.m_min.setComponent<1>(minY.getComponent<3>());
    aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb0;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb1;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb2;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb3;
    }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
template <int Mode, int Cache> struct QuadTreeWalker {
    __forceinline QuadTreeWalkerStackElement *getNextLeafAabb(const hkAabb &queryAabb, hkAabb *nmp);
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape *shape;
        QuadInfo quad;
        inline const QuadInfo &get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

template <>
__forceinline QuadTreeWalkerStackElement *QuadTreeWalker<0, 0>::getNextLeafAabb(const hkAabb &queryAabb,
                                                                                hkAabb *nmp) {
    while (m_stackSize) {
        const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
        if (!node.m_level) {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
                const QuadInfo &quad = m_collector.get(leaf.m_x, leaf.m_z);
                m_quad = quad;
                return &m_stack[--m_stackSize];
            }
            --m_stackSize;
            continue;
        }
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        const QuadTreeWalkerStackElement &current = (m_stack + m_stackSize)[-1];
        if (current.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
            m_shape->getMinMax(current.m_level - 1, current.m_x, current.m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, queryAabb, nmp);
    }
    return 0;
}

extern void QuadTreeWalker_0_0_ctor(QuadTreeWalker<0, 0> *, const hknpHeightFieldShape *, const hkVector4f &,
                          const hkVector4f &);

// src: REASONED height bounds for a height field cell
void hknpHeightFieldShape_getCellMinMax(const hknpHeightFieldShape *shape, int x, int z, int level, int gridSize,
                   hkSimdFloat32 &minHeight, hkSimdFloat32 &maxHeight) {
    QuadTreeWalker<0, 0> walker;
    {
        hkVector4f extent;
        extent.set(float(shape->m_intSizeX), 0.f, float(shape->m_intSizeZ), 0.f);
        QuadTreeWalker_0_0_ctor(&walker, shape, hkVector4f::getConstant<HK_QUADREAL_0>(), extent);
    }
    if (level >= 0) {
        walker.m_stack[walker.m_stackSize - 1].m_x = x;
        walker.m_stack[walker.m_stackSize - 1].m_z = z;
        walker.m_stack[walker.m_stackSize - 1].m_level = level;
        walker.m_stack[walker.m_stackSize - 1].m_aabb.m_min.set(x * float(gridSize), 0.f, z * float(gridSize),
                                                                0.f);
        walker.m_stack[walker.m_stackSize - 1].m_aabb.m_max.set((x + 1) * float(gridSize), 1.f,
                                                                (z + 1) * float(gridSize), 0.f);
    }
    minHeight = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    maxHeight = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkAabb query;
    query.setFull();
    while (walker.getNextLeafAabb(query, 0)) {
        const hkVector4f &heights = walker.m_quad.m_heights;
        minHeight.setMin(minHeight, heights.horizontalMin<4>());
        maxHeight.setMax(maxHeight, heights.horizontalMax<4>());
    }
}
}   // namespace ns_hknpHeightFieldShape_getCellMinMax
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e8c50
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape


struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                unsigned int, hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                              const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
  virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
public:
  hkAabb m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
  int m_numBitsX, m_numBitsZ;
  char m_minMaxTree[48];
  int m_minMaxTreeCoarseness;
  hkBool m_includeShapeKeyInSdfContacts;
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask;
  mask.m_mask =
      _mm_cmplt_ps(_mm_shuffle_ps(left.m_quad, left.m_quad, 0), _mm_shuffle_ps(right.m_quad, right.m_quad, 0));
  hkVector4f hi;
  hi.m_quad = _mm_or_ps(_mm_and_ps(mask.m_mask, right.m_quad), _mm_andnot_ps(mask.m_mask, left.m_quad));
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
                                const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
                                const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
                                const hkTransformf &heightfieldToWorld) {
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  aabb.getCenter(center);
  const hkVector4f scale = intToFloatScale;
  for (int i = 0; i < 4; ++i) {
    hkVector4f childMin, childMax;
    childMin.setSelect(mask[i], center, aabb.m_min);
    childMax.setSelect(mask[i], aabb.m_max, center);
    childMin.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_min = childMin;
    childMax.setComponent<1>(maxY.getComponent(i));
    subAabb[i].m_max = childMax;
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, scale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, scale);
    scaledAabb.m_min.sub(cvxHalfExtent);
    hkVector4f upper;
    upper.m_quad = _mm_add_ps(cvxHalfExtent.m_quad, scaledAabb.m_max.m_quad);
    hkVector4f nearest;
    nearest.setMin(upper, cvxCenter);
    nearest.setMax(scaledAabb.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  // Push the nearest child last so the next pop visits it first.
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
namespace {
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA, const hkVector4f &posB);
  QuadTreeWalkerStackElement m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  struct QuadInfo {
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
  } m_quad;
  struct QuadCollector {
    const hknpHeightFieldShape *shape;
    QuadInfo quad;
    inline void get(int x, int z) {
      shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
    }
  } m_collector;
  enum NodeType { Outside, Internal, Leaf };
  __forceinline NodeType classify(const QuadTreeWalkerStackElement &node) {
    if (node.m_level == 0) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        m_collector.get(node.m_x, node.m_z);
        m_quad.m_heights = m_collector.quad.m_heights;
        m_quad.m_shapeTag = m_collector.quad.m_shapeTag;
        m_quad.m_flip = m_collector.quad.m_flip;
        return Leaf;
      } else {
        return Outside;
      }
    }
    return Internal;
  }

  __forceinline bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                                             const hkTransformf &heightfieldToWorld,
                                                             int minLevel, const hkVector4f &center,
                                                             const hkVector4f &halfExtent,
                                                             const hkSimdFloat32 &maxSquaredDist,
                                                             hkSimdFloat32 &distanceOut) {
    hkSimdFloat32 best = maxSquaredDist;
    bool found = false;
    while (m_stackSize) {
      const QuadTreeWalkerStackElement &node = m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1];
      const QuadTreeWalker::NodeType type = classify(node);
      if (type == QuadTreeWalker::Leaf || node.m_level <= minLevel) {
        hkAabb box = (m_stack + m_stackSize)[-1].m_aabb;
        if (type == QuadTreeWalker::Leaf) {
          box.m_min.setComponent<1>(m_quad.m_heights.horizontalMin<4>());
          box.m_max.setComponent<1>(m_quad.m_heights.horizontalMax<4>());
        }

        box.m_min.mul(intToFloatScale);
        box.m_max.mul(intToFloatScale);
        hkAabb world;
        if (Mode)
          hkAabbUtil::calcAabb(heightfieldToWorld, box, world);
        const hkAabb &chosen = Mode ? world : box;
        hkAabb expanded;
        expanded.m_min.setSub(chosen.m_min, halfExtent);
        expanded.m_max.setAdd(halfExtent, chosen.m_max);
        hkVector4f nearest;
        nearest.m_quad = _mm_min_ps(expanded.m_max.m_quad, center.m_quad);
        nearest.m_quad = _mm_max_ps(expanded.m_min.m_quad, nearest.m_quad);
        nearest.m_quad = _mm_sub_ps(nearest.m_quad, center.m_quad);
        hkSimdFloat32 distance = nearest.lengthSquared<3>();
        if (distance < best) {
          best = distance;
          found = true;
          if (distance.isLessEqualZero())
            break;
        }
        --m_stackSize;
      } else if (type == QuadTreeWalker::Outside) {
        --m_stackSize;
      } else {
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        if (node.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
          m_shape->getMinMax(node.m_level - 1, m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_x,
                             m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<Mode>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, best, halfExtent, center, intToFloatScale, heightfieldToWorld);
      }
    }
    distanceOut = best;
    return found;
  }
};

} // namespace
// src: REASONED height-field distance estimate with an identity transform
unsigned hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0(const hknpHeightFieldShape *shape, const hkTransformf &heightfieldToWorld,
                       const hkAabb &bounds, int minLevel, const hkVector4f &center,
                       const hkVector4f &halfExtent, const hkSimdFloat32 &maxSquaredDist,
                       hkSimdFloat32 *distanceOut) {
  QuadTreeWalker<0, 0> walker(shape, bounds.m_min, bounds.m_max);
  return walker.calcClosestDistanceSquaredLowerEstimate(shape->m_intToFloatScale, heightfieldToWorld, minLevel,
                                                        center, halfExtent, maxSquaredDist, *distanceOut);
}
}   // namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414e9330
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_1 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpHeightFieldShape
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;

class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();

    hkUint64 m_unk08, m_unk10, m_unk18, m_unk20, m_unk28, m_unk30, m_unk38, m_unk40, m_unk48, m_unk50, m_unk58;
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

    hkVector4 m_aabbMin;
    hkVector4 m_aabbMax;
    hkVector4 m_floatToIntScale;
    hkVector4 m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hkUint64 m_minMaxTree[6];
    int m_minMaxTreeCoarseness;
};

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minDistSq;
    };
}

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

namespace hknpHeightFieldShapeUtils
{
    __forceinline void pushChildren(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb* children, const hkVector4* distances,
        const hkSimdReal& maxDistSq, int level, int x, int z)
    {
        for (int i = 0; i < 4; i++)
        {
            hkSimdReal d; d = distances[i].getComponent<0>();
            if (d <= maxDistSq)
            {
                const int index = distances[i].getInt16W();
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                d.store<1, HK_IO_NATIVE_ALIGNED>(&e.m_minDistSq);
                e.m_level = level;

                const int offsetX = ((index + 1) >> 1) & 1;
                const int offsetZ = (index >> 1) & 1;
                e.m_x = x * 2 + offsetX;
                e.m_z = z * 2 + offsetZ;
                e.m_aabb.m_min = children[index].m_min;
                e.m_aabb.m_max = children[index].m_max;
            }
        }
    }

    __forceinline hkVector4Comparison lessX(const hkVector4& a, const hkVector4& b)
    {
        hkVector4Comparison mask;
        mask = a.getComponent<0>().less(b.getComponent<0>());
        return mask;
    }

    // Puts the vector with the larger x component first.
    __forceinline void sortPair(hkVector4& a, hkVector4& b)
    {
        const hkVector4 oldA = a;
        const hkVector4 oldB = b;
        hkVector4Comparison mask;
        mask = lessX(oldA, oldB);
        a.setSelect(mask, oldB, oldA);
        b.setSelect(mask, oldA, oldB);
    }

    // Sorts four vectors by their x component, largest first.
    __forceinline void sortDescending(hkVector4& a, hkVector4& b, hkVector4& c, hkVector4& d)
    {
        sortPair(a, c);
        sortPair(b, d);
        sortPair(a, b);
        sortPair(c, d);
        sortPair(b, c);
    }

    template <int N>
    __forceinline void descendQuadTreeWithClosestPoint(
        QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& parent,
        const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
        hkSimdRealParameter maxDistSq, hkVector4Parameter center, hkVector4Parameter halfExtents,
        const hkVector4& intToFloatScale, const hkTransform& shapeToWorld)
    {
        hkVector4Comparison mask[4];
        mask[0].set(hkVector4ComparisonMask::MASK_NONE);
        mask[1].set(hkVector4ComparisonMask::MASK_X);
        mask[2].set(hkVector4ComparisonMask::MASK_XZ);
        mask[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4 mid; mid.setAdd(parent.m_max, parent.m_min);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkAabb children[4];
        hkVector4 distances[4];
        for (int i = 0; i < 4; i++)
        {
            children[i].m_min.setSelect(mask[i], mid, parent.m_min);
            children[i].m_max.setSelect(mask[i], parent.m_max, mid);
            children[i].m_min.setComponent<1>(minY.getComponent(i));
            children[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaled;
            scaled.m_min = children[i].m_min;
            scaled.m_max = children[i].m_max;
            scaled.m_min.mul(intToFloatScale);
            scaled.m_max.mul(intToFloatScale);
            hkAabb transformed;
            hkAabbUtil::calcAabb(shapeToWorld, scaled, transformed);

            transformed.m_max.add(halfExtents);
            transformed.m_min.sub(halfExtents);
            hkVector4 closest;
            closest.setMin(transformed.m_max, center);
            closest.setMax(transformed.m_min, closest);
            closest.sub(center);

            distances[i].setAll(closest.lengthSquared<3>());
            distances[i].setInt24W(i);
        }

        // Farthest child first, so that the nearest one is on top of the stack.
        sortDescending(distances[0], distances[1], distances[2], distances[3]);

        pushChildren(stack, stackSize, children, distances, maxDistSq, level, x, z);
    }
}

namespace
{
    struct QuadEvaluator
    {
        void getQuadInfoAt(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_quadHeights, &m_quadShapeTag, &m_quadTriangleFlip);
        }

        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
    };

    template <int A, int B>
    class QuadTreeWalker
    {
    public:
        typedef hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement Element;

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);

        __forceinline void descend(const hkAabb& parent, const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
            const hkSimdReal& maxDistSq, const hkVector4& center, const hkVector4& halfExtents, const hkVector4& intToFloatScale,
            const hkTransform& shapeToWorld)
        {
            hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
                m_stack, m_stackSize, parent, minY, maxY, level, x, z,
                maxDistSq, center, halfExtents, intToFloatScale, shapeToWorld);
        }

        void pop() { m_stackSize--; }
        Element& top() { return m_stack[m_stackSize - 1]; }

        int evalTop(hkLong offset, int& level)
        {
            level = hkAddByteOffsetConst(m_stack, offset)->m_level;
            if (level == 0)
            {
                if (hkAddByteOffsetConst(m_stack, offset)->m_x < m_shape->m_intSizeX && hkAddByteOffsetConst(m_stack, offset)->m_z < m_shape->m_intSizeZ)
                {
                    m_evaluator.getQuadInfoAt(hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z);
                    m_quadHeights = m_evaluator.m_quadHeights;
                    m_quadShapeTag = m_evaluator.m_quadShapeTag;
                    m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
                    return 2;
                }
                return 0;
            }
            return 1;
        }

        void calcNextMinMax(int level, hkLong offset, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z, &minY, &maxY);
            }
        }

        // Byte offset of the top element in the stack.
        hkLong topOffset() const { return m_stackSize * sizeof(Element) - sizeof(Element); }

        __forceinline hkBool32 calcClosestDistanceSquaredLowerEstimate(const hkTransform& heightfieldToWorld, const hkVector4& intToFloatScale, int level,
            const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut)
        {
            hkSimdReal maxCurrentSquaredDist = maxSquaredDist;
            bool res = false;

            while (m_stackSize)
            {
                int nodeLevel;
                const int nodeEval = evalTop(topOffset(), nodeLevel);
                hkAabb scaledAabb;
                hkAabb scaledAabbWs;
                if (nodeEval == 2 || nodeLevel <= level)
                {
                    scaledAabb.m_min = top().m_aabb.m_min;
                    scaledAabb.m_max = top().m_aabb.m_max;
                    if (nodeEval == 2)
                    {
                        scaledAabb.m_min.setComponent<1>(m_quadHeights.horizontalMin<4>());
                        scaledAabb.m_max.setComponent<1>(m_quadHeights.horizontalMax<4>());
                    }
                    scaledAabb.m_min.mul(intToFloatScale);
                    scaledAabb.m_max.mul(intToFloatScale);
                    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWs);
                    scaledAabbWs.m_max.add(queryHalfExtents);
                    scaledAabbWs.m_min.sub(queryHalfExtents);
                    hkVector4 closest;
                    closest.setMin(scaledAabbWs.m_max, queryCenter);
                    closest.setMax(scaledAabbWs.m_min, closest);
                    closest.sub(queryCenter);
                    const hkSimdReal dist = closest.lengthSquared<3>();
                    if (dist < maxCurrentSquaredDist)
                    {
                        maxCurrentSquaredDist = dist;
                        res = true;
                        if (dist.isLessEqualZero())
                        {
                            break;
                        }
                    }
                    pop();
                }
                else if (nodeEval == 0)
                {
                    pop();
                }
                else
                {
                    hkVector4 minY; minY.setBroadcast<1>(top().m_aabb.m_min);
                    hkVector4 maxY; maxY.setBroadcast<1>(top().m_aabb.m_max);

                    const int childLevel = nodeLevel - 1;
                    calcNextMinMax(childLevel, topOffset(), minY, maxY);

                    const int nextLevel = top().m_level - 1;
                    const int z = top().m_z;
                    const int x = top().m_x;
                    const hkAabb& parent = top().m_aabb;
                    pop();

                    descend(parent, minY, maxY, nextLevel, x, z, maxCurrentSquaredDist, queryCenter, queryHalfExtents,
                        intToFloatScale, heightfieldToWorld);
                }
            }
            *distSquaredOut = maxCurrentSquaredDist;
            return res;
        }

        Element m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
        QuadEvaluator m_evaluator;
    };
}

// src: PC_PDB_2019 0x1414e9330
template <int QUAD_TYPE>
static unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate(const hknpHeightFieldShape* heightfield, const hkTransform& heightfieldToWorld,
    const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist,
    hkSimdReal* distSquaredOut)
{
    QuadTreeWalker<QUAD_TYPE, 0> quadTreeWalker(heightfield, intAabb.m_min, intAabb.m_max);
    return quadTreeWalker.calcClosestDistanceSquaredLowerEstimate(heightfieldToWorld, heightfield->m_intToFloatScale, level, queryCenter, queryHalfExtents,
        maxSquaredDist, distSquaredOut);
}

template unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate<1>(const hknpHeightFieldShape* heightfield,
    const hkTransform& heightfieldToWorld, const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut);
}   // namespace ns_hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_1
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
