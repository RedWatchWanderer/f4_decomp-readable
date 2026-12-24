// Functions of Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416e0050
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpScaledConvexShapeBase_calcMinAngleBetweenFaces {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hknpShapeSignals;
class hkcdVertex;
struct hknpShapeType
{
    enum Enum { INVALID };
};

namespace hkcdGsk
{
struct Cache;
}

class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(hkVector4fParameter surfacePoint, hkVector4fParameter direction,
                                  const hkcdGsk::Cache* cache, bool useB, unsigned int previousFace,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;

private:
    hkUint8 m_shapeState[0x20];
};

class hknpDecoratorShape : public hknpShape
{
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual hkReal calcMinAngleBetweenFaces() const;

private:
    hkVector4f m_scale;
};

// src: PC_PDB_2019 0x1416e0050
hkReal hknpScaledConvexShapeBase::calcMinAngleBetweenFaces() const
{
    const hkReal childAngle = m_childShape->calcMinAngleBetweenFaces();
    hkVector4f scale = m_scale;
    scale.normalize<3>();
    scale.setAbs(scale);
    return scale.horizontalMin<3>().getReal() * childAngle;
}
}   // namespace ns_hknpScaledConvexShapeBase_calcMinAngleBetweenFaces
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416e0100
namespace ns_hknpScaledConvexShapeBase_getLeafShapes {
// src: PC_PDB_2019 0x1416e0100

// Collects the leaf shapes a shape hands out. Only the flag word and the
// object the collector was started on are written here.
struct hknpShapeCollector
{
    unsigned char m_reserved00[0x50];
    unsigned int  m_flags;     // 0x50
    const void*   m_shape;     // 0x58
};

class hknpScaledConvexShapeBase
{
public:
    virtual int getLeafShapes(const int* shapes, int numShapes, hknpShapeCollector* collector) const;
};

int hknpScaledConvexShapeBase::getLeafShapes(const int* shapes, int numShapes,
                                             hknpShapeCollector* collector) const
{
    collector->m_flags &= ~8u;
    collector->m_shape = this;
    return 1;
}
}   // namespace ns_hknpScaledConvexShapeBase_getLeafShapes
