// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409e5100
namespace ns_hknpShapeQueryInterface_castRay_ViewCaster {
// src: PC_PDB_2019 0x1409e5100
// static void hknpShapeQueryInterface::castRay(const hknpRayCastQuery&, const hknpShape&, const hkTransformf&,
// hknpCollisionQueryCollector*) (Game/AI/ViewCaster.cpp): casts a ray against a single shape.


class hkMonitorStream;
// hkMonitorStream__m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerBegin(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: PC_PDB_2019 (hkcdRay)
struct hkcdRay
{
    const hkSimdFloat32 getFraction() const { return m_direction.getW(); }

    hkVector4f m_origin;        // 00
    hkVector4f m_direction;     // 10: the fraction is kept in w
};

struct hknpCollisionQuery
{
    char m_filterAndLevel[0x20];
};

// src: PC_PDB_2019 (hknpRayCastQuery, 0x60 bytes)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;              // 20
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;                            // 08
    hkSimdFloat32 m_earlyOutThreshold;      // 10
};

class hknpTriangleShape;

// src: Havok (hknpCollisionQueryContext)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(true)
    {
    }

    ~hknpCollisionQueryContext();

    const void* m_dispatcher;                   // 00
    const void* m_shapeTagCodec;                // 08
    hknpTriangleShape* m_queryTriangle;         // 10
    hknpTriangleShape* m_targetTriangle;        // 18
    hkBool32 m_externallyAllocatedTriangles;    // 20
};

// src: Havok (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;              // 00
    hkUint32 m_collisionFilterInfo;     // 04
    hkUint64 m_userData;                // 08
};

class hknpShape;
class hknpBody;

// src: Havok (hknpShapeKeyPath)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 m_key;     // 00
    int m_size;         // 04
};

// src: Havok (hknpShapeQueryInfo)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_shapeToWorld(0)
    {
        m_parentShape = 0;
        m_shapeAabb = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleIsNonUniform = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }

    const hknpBody* m_body;                 // 00
    const hknpShape* m_rootShape;           // 08
    const hknpShape* m_parentShape;         // 10
    hknpShapeKeyPath m_shapeKeyPath;        // 18
    const hkTransformf* m_shapeToWorld;     // 20
    const void* m_shapeAabb;                // 28
    float m_shapeConvexRadius;              // 30
    hkUint32 m_shapeIsScaled;               // 34
    hkUint32 m_shapeScaleIsNonUniform;      // 38
    hkVector4f m_shapeScale;                // 40
    hkVector4f m_shapeScaleOffset;          // 50
};

// src: PC_PDB_2019 (hknpShape, 0x30 bytes; virtual slots from its vtable)
class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;                                // 20
    virtual int calcSize() const;                               // 28
    virtual void calcAabb() const;                              // 30
    virtual void* getMutationSignals();                         // 38
    virtual int getNumberOfSupportVertices() const;             // 40
    virtual void getSupportVertices() const;                    // 48
    virtual void getSupportingVertex() const;                   // 50
    virtual void convertVertexIdsToVertices() const;            // 58
    virtual int getNumberOfFaces() const;                       // 60
    virtual void getFaceInfo() const;                           // 68
    virtual int getFaceVertices() const;                        // 70
    virtual int getSupportingFace() const;                      // 78
    virtual float calcMinAngleBetweenFaces() const;             // 80
    virtual void getSignedDistances() const;                    // 88
    virtual int getSignedDistanceContacts() const;              // 90
    virtual void* createShapeKeyMask() const;                   // 98
    virtual int getShapeKeys() const;                           // a0
    virtual int getLeafShapes() const;                          // a8
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData,
                             const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;   // b0

    hkUint16 m_flags;                   // 10
    hkUint8 m_numShapeKeyBits;          // 12
    hkUint8 m_dispatchType;             // 13
    float m_convexRadius;               // 14
    hkUint64 m_userData;                // 18
    void* m_properties;                 // 20
};

// src: PC_PDB_2019 (hknpInplaceTriangleShape: a triangle shape built in a local buffer)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    __declspec(align(16)) char m_buffer[0xf0];
};

inline hknpCollisionQueryContext::~hknpCollisionQueryContext()
{
    if (!m_externallyAllocatedTriangles)
    {
        reinterpret_cast<hkReferencedObject*>(m_queryTriangle)->removeReference();
        reinterpret_cast<hkReferencedObject*>(m_targetTriangle)->removeReference();
    }
}

class hknpShapeQueryInterface
{
public:
    static void castRay(const hknpRayCastQuery& query, const hknpShape& targetShape,
                        const hkTransformf& targetShapeTransform, hknpCollisionQueryCollector* collector);
};

void hknpShapeQueryInterface::castRay(const hknpRayCastQuery& query, const hknpShape& targetShape,
                                      const hkTransformf& targetShapeTransform,
                                      hknpCollisionQueryCollector* collector)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.timerBegin("TtCastRay");

    {
        hknpInplaceTriangleShape targetTriangle(0.0f);
        hknpCollisionQueryContext queryContext(0, targetTriangle.getTriangleShape());

        hknpQueryFilterData targetShapeFilterData;
        hknpShapeQueryInfo targetShapeInfo;
        targetShapeInfo.m_shapeToWorld = &targetShapeTransform;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.getFraction());

        targetShape.castRayImpl(&queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    }

    stream.timerBegin("Et");
}
}   // namespace ns_hknpShapeQueryInterface_castRay_ViewCaster
