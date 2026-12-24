// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14164dac0
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpConvexShape_createFromIndexedVertices {
#define g_vectorfConstants g_vectorfConstants_2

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
  class hkRefCountedProperties *m_properties;
  hkUint8 m_padding[8];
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
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int,
                           GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int,
                            struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *,
                           const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &,
                           const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *,
                              const class hknpPointQuery &,
                              const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *,
                             const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &,
                                  const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &,
                                   struct hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &,
                                        struct hkGeometry *) const;
  virtual void checkConsistency() const;
};

struct hknpShape::MassConfig {
  int m_quality;
  float m_inertiaFactor, m_massOrNegativeDensity;
};
struct hkDiagonalizedMassProperties {
  float m_volume, m_mass;
  hkVector4f m_centerOfMass, m_inertiaTensor;
  hkQuaternionf m_majorAxisSpace;
};
class hkCompressedMassProperties {
  unsigned short m_centerOfMass[4], m_inertia[4], m_majorAxisSpace[4];
  float m_mass, m_volume;

public:
  void pack(const hkDiagonalizedMassProperties &);
};
class hknpShapeMassProperties : public hkReferencedObject {
public:
  hkCompressedMassProperties m_compressedMassProperties;
};
class hkRefCountedProperties {
  struct Entry {
    hkReferencedObject *m_object;
    unsigned short m_key;
  };
  hkArray<Entry> m_entries;

public:
  enum ReferenceCountHandling { INCREMENT_REFERENCE_COUNT };
  hkRefCountedProperties();
  hkReferencedObject *accessProperty(unsigned short) const;

protected:
  friend class hknpConvexShape;
  void addPropertyInternal(unsigned short, hkReferencedObject *,
                           ReferenceCountHandling);

public:
  void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)n);
  }
  void operator delete(void *p) {
    hkMemoryRouter::getInstance().heap().blockFree(
        p, sizeof(hkRefCountedProperties));
  }
};
class hkcdVertex : public hkVector4f {};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
};
class hknpConvexShape : public hknpShape {
  hkRelArray<hkcdVertex> m_vertices;
  hknpConvexShape(int vertexCount, float radius, unsigned baseSize) {
    m_properties = 0;
    m_flags = 1;
    m_dispatchType = 1;
    m_numShapeKeyBits = 0;
    m_convexRadius = radius;
    m_userData = 0;
    m_vertices.m_size = static_cast<unsigned short>(vertexCount);
    m_vertices.m_offset = static_cast<unsigned short>(
        ((baseSize + 15) & ~15) - offsetof(hknpConvexShape, m_vertices));
  }

public:
  hknpShapeMassProperties *getMassProperties() const {
    if (!m_properties)
      return 0;
    return static_cast<hknpShapeMassProperties *>(
        m_properties->accessProperty(0xf100));
  }
  struct BuildConfig {
    float m_simplificationTolerance;
    hkBool m_shrinkByRadius;
    float m_featurePreservationFactor;
    hkBool m_buildFaces, m_buildMassProperties;
    MassConfig m_massConfig;
    hkTransformf *m_extraTransform;
    unsigned m_sizeOfBaseClass, m_maxNumVertices;
    hkBool m_checkForDegenerateFaces, m_verbose;
  };
  static hknpConvexShape *
  createFromIndexedVertices(const hkVector4f *__restrict,
                            const unsigned short *__restrict, int, float,
                            const BuildConfig &);
};
// src: PC_PDB_2019 0x14164dac0
hknpConvexShape *hknpConvexShape::createFromIndexedVertices(
    const hkVector4f *__restrict vertexBuffer,
    const unsigned short *__restrict indexBuffer, int numVertices, float radius,
    const BuildConfig &config0) {
  if (config0.m_buildFaces)
    return 0;
  BuildConfig config = config0;
  config.m_sizeOfBaseClass = sizeof(hknpConvexShape);
  int count = (numVertices + 3) & ~3;
  int vertexBytes = ((count >> 2) * 64 + 15) & ~15;
  int size = (int(config.m_sizeOfBaseClass) + vertexBytes + 15) & ~15;
  void *storage = hkMemoryRouter::getInstance().heap().blockAlloc(size);
  hknpConvexShape *shape =
      new (storage) hknpConvexShape(count, radius, config.m_sizeOfBaseClass);
  shape->setMemorySizeAndFlags(size);
  hkVector4f *vertices = shape->m_vertices.begin();
  for (int i = 0; i < numVertices; i++) {
    hkVector4f v;
    __m128 loaded = _mm_load_ps(&vertexBuffer[indexBuffer[i]](0));
    *reinterpret_cast<__m128i *>(&v) = _mm_castps_si128(loaded);
    v.setInt24W(i);
    vertices[i] = v;
  }
  hkVector4f v;
  __m128 loaded = _mm_load_ps(&vertexBuffer[indexBuffer[numVertices - 1]](0));
  *reinterpret_cast<__m128i *>(&v) = _mm_castps_si128(loaded);
  v.setInt24W(numVertices - 1);
  for (int i = numVertices; i < count; i++)
    vertices[i] = v;
  if (config.m_buildMassProperties) {
    hkDiagonalizedMassProperties mass;
    shape->buildMassProperties(config.m_massConfig, mass);
    hknpShapeMassProperties *old = shape->getMassProperties();
    hknpShapeMassProperties *property = old ? old : new hknpShapeMassProperties;
    property->m_compressedMassProperties.pack(mass);
    if (!shape->m_properties)
      shape->m_properties = new hkRefCountedProperties;
    shape->m_properties->addPropertyInternal(
        0xf100, property, hkRefCountedProperties::INCREMENT_REFERENCE_COUNT);
    if (!old)
      property->removeReference();
  }
  return shape;
}
}   // namespace ns_hknpConvexShape_createFromIndexedVertices
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141653df0
namespace ns_hknpShape_setMassProperties_hknpShape_MassConfig {
struct hkDiagonalizedMassProperties {
    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties {
    void pack(const hkDiagonalizedMassProperties& massProperties);

    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertiaTensor;
    hkPackedUnitVector<4> m_majorAxisSpace;
    hkReal m_volume;
    hkReal m_mass;
};

struct hknpShapeMassProperties : hkReferencedObject {
    virtual ~hknpShapeMassProperties();
    virtual const hkClass* getClassType() const;

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

    using hkReferencedObject::operator delete;

    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties
{
public:
    hkRefCountedProperties();
    hkReferencedObject* accessProperty(hkUint16 key) const;

    enum ReferenceCountHandling { ADD_REFERENCE };

    void addProperty(hkUint16 key, hkReferencedObject* object)
    {
        addPropertyInternal(key, object, ADD_REFERENCE);
    }

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

protected:
    void addPropertyInternal(hkUint16 key, hkReferencedObject* object, ReferenceCountHandling handling);

private:
    struct Entry;
    hkArray<Entry> m_entries;
};

struct hknpShapeType { enum Enum : int; };
struct hknpCollisionDispatchType { enum Enum : unsigned char; };
class hknpShapeSignals;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpSolverInfo;
struct hkGeometry;
class hkcdGsk { public: struct Cache; };
class hkcdVertex;
template <typename T> class hkBlockStream { public: class Writer; };

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int face, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfaceNormal,
                                  const hkcdGsk::Cache* cache, bool useCache, hkUint32 flags,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexId,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int capacity, hkUint32 previousKey, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint32* keys, int keyCount, hknpShapeCollector* collectors) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* aabb) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetInfo, hkArray<hkUint32>* keys, hkAabb* aabb) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int detail) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;

    void setMassProperties(const MassConfig& config);

private:
    enum FlagsEnum : unsigned short;
    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

// src: PC_PDB_2019 0x141653df0
void hknpShape::setMassProperties(const MassConfig& config)
{
    hkDiagonalizedMassProperties massProperties;
    buildMassProperties(config, massProperties);

    const hkUint16 massPropertiesKey = 0xf100;
    hknpShapeMassProperties* existing;
    if (!m_properties) {
        existing = nullptr;
    } else {
        existing = static_cast<hknpShapeMassProperties*>(m_properties->accessProperty(massPropertiesKey));
    }
    hknpShapeMassProperties* property = existing ? existing : new hknpShapeMassProperties;
    property->m_massProperties.pack(massProperties);

    if (!m_properties) {
        m_properties = new hkRefCountedProperties;
    }
    m_properties->addProperty(massPropertiesKey, property);
    if (!existing) {
        property->removeReference();
    }
}
}   // namespace ns_hknpShape_setMassProperties_hknpShape_MassConfig

// @f4 0x141653f20
namespace ns_hknpShape_setMassProperties_hkDiagonalizedMassProperties {
struct hkDiagonalizedMassProperties {
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties {
    void pack(const hkDiagonalizedMassProperties& massProperties);

    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertiaTensor;
    hkPackedUnitVector<4> m_majorAxisSpace;
    float m_volume;
    float m_mass;
};

struct hknpShapeMassProperties : hkReferencedObject {
    virtual ~hknpShapeMassProperties();
    virtual const hkClass* getClassType() const;

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

    using hkReferencedObject::operator delete;

    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties {
public:
    hkRefCountedProperties();
    hkReferencedObject* accessProperty(unsigned short key) const;

    enum ReferenceCountHandling { ADD_REFERENCE };

    void addProperty(unsigned short key, hkReferencedObject* object)
    {
        addPropertyInternal(key, object, ADD_REFERENCE);
    }

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

protected:
    void addPropertyInternal(unsigned short key, hkReferencedObject* object, ReferenceCountHandling handling);

private:
    struct Entry;
    hkArray<Entry> m_entries;
};

class hknpShape : public hkReferencedObject {
public:
    void setMassProperties(const hkDiagonalizedMassProperties& massProperties);

private:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x141653f20
void hknpShape::setMassProperties(const hkDiagonalizedMassProperties& massProperties)
{
    const unsigned short massPropertiesKey = 0xf100;
    hknpShapeMassProperties* existing;
    if (!m_properties) {
        existing = 0;
    } else {
        existing = static_cast<hknpShapeMassProperties*>(m_properties->accessProperty(massPropertiesKey));
    }
    hknpShapeMassProperties* property = existing ? existing : new hknpShapeMassProperties;
    property->m_massProperties.pack(massProperties);

    if (!m_properties) {
        m_properties = new hkRefCountedProperties;
    }
    m_properties->addProperty(massPropertiesKey, property);
    if (!existing) {
        property->removeReference();
    }
}
}   // namespace ns_hknpShape_setMassProperties_hkDiagonalizedMassProperties
