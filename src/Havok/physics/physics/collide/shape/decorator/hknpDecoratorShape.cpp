// Functions of Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"
#include "shared/ConstructedObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpQueryFilterData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418976d0
namespace ns_hknpDecoratorShape_ctor_hknpShape {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x13];
    unsigned char m13; // +0x13
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned short m10; // +0x10
    unsigned char m12; // +0x12
    unsigned char m13; // +0x13
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

extern unsigned char hknpDecoratorShape_vftable[];

Object2* hknpDecoratorShape_ctor_hknpShape(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m13;
    apArg1->m8 = 0xffff0001;
    apArg1->m13 = value;
    apArg1->m20 = 0;
    apArg1->m0 = hknpDecoratorShape_vftable;
    apArg1->m12 = 0;
    apArg1->m18 = 0;
    apArg1->m14 = 0;
    apArg1->m10 = 0;
    apArg1->m30 = apArg2;
    return apArg1;
}
}   // namespace ns_hknpDecoratorShape_ctor_hknpShape

// @f4 0x141897710
// Base constructor of the object.
void hknpShape_ctor(ConstructedObject* object);

extern const char hknpDecoratorShape_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hknpShape_ctor(object);
    object->vtable = &hknpDecoratorShape_vftable;
    return object;
}

// @f4 0x141897740
namespace ns_hknpDecoratorShape_calcAabb {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpDecoratorShape_calcAabb(Object* apArg1)
{
    apArg1->m30->vf6();
}
}   // namespace ns_hknpDecoratorShape_calcAabb

// @f4 0x141897760
namespace ns_hknpDecoratorShape_getMutationSignals {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
};


void hknpDecoratorShape_getMutationSignals(Object* apArg1)
{
    apArg1->m30->vf7();
}
}   // namespace ns_hknpDecoratorShape_getMutationSignals

// @f4 0x141897780
namespace ns_hknpDecoratorShape_getNumberOfSupportVertices {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
};


void hknpDecoratorShape_getNumberOfSupportVertices(Object* apArg1)
{
    apArg1->m30->vf8();
}
}   // namespace ns_hknpDecoratorShape_getNumberOfSupportVertices

// @f4 0x1418977a0
namespace ns_hknpDecoratorShape_getSupportVertices {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
};


void hknpDecoratorShape_getSupportVertices(Object* apArg1)
{
    apArg1->m30->vf9();
}
}   // namespace ns_hknpDecoratorShape_getSupportVertices

// @f4 0x1418977c0
namespace ns_hknpDecoratorShape_getSupportingVertex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void hknpDecoratorShape_getSupportingVertex(Object* apArg1)
{
    apArg1->m30->vf10();
}
}   // namespace ns_hknpDecoratorShape_getSupportingVertex

// @f4 0x1418977e0
namespace ns_hknpDecoratorShape_convertVertexIdsToVertices {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
};


void hknpDecoratorShape_convertVertexIdsToVertices(Object* apArg1)
{
    apArg1->m30->vf11();
}
}   // namespace ns_hknpDecoratorShape_convertVertexIdsToVertices

// @f4 0x141897800
namespace ns_hknpDecoratorShape_getNumberOfFaces {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
};


void hknpDecoratorShape_getNumberOfFaces(Object* apArg1)
{
    apArg1->m30->vf12();
}
}   // namespace ns_hknpDecoratorShape_getNumberOfFaces

// @f4 0x141897820
namespace ns_hknpDecoratorShape_getFaceInfo {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void hknpDecoratorShape_getFaceInfo(Object* apArg1)
{
    apArg1->m30->vf13();
}
}   // namespace ns_hknpDecoratorShape_getFaceInfo

// @f4 0x141897840
namespace ns_hknpDecoratorShape_getFaceVertices {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
};


void hknpDecoratorShape_getFaceVertices(Object* apArg1)
{
    apArg1->m30->vf14();
}
}   // namespace ns_hknpDecoratorShape_getFaceVertices

// @f4 0x141897860
namespace ns_hknpDecoratorShape_getSupportingFace {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f;

namespace hkcdGsk
{
    struct Cache;
}

class DecoratedShape
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual int unknown078(const hkVector4f& direction, const hkVector4f& direction2, const hkcdGsk::Cache* cache, bool enabled, unsigned int count, hkVector4f& result, int& index);
};

class hknpDecoratorShape
{
public:
    uint8_t unknown000[0x30];
    DecoratedShape* decorated;
};

int hknpDecoratorShape_getSupportingFace(const hknpDecoratorShape* object, const hkVector4f& direction, const hkVector4f& direction2, const hkcdGsk::Cache* cache, bool enabled, unsigned int count, hkVector4f& result, int& index)
{
    DecoratedShape* shape = object->decorated;
    return shape->unknown078(direction, direction2, cache, enabled, count, result, index);
}
}   // namespace ns_hknpDecoratorShape_getSupportingFace

// @f4 0x141897880
namespace ns_hknpDecoratorShape_calcMinAngleBetweenFaces {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};


void hknpDecoratorShape_calcMinAngleBetweenFaces(Object* apArg1)
{
    apArg1->m30->vf16();
}
}   // namespace ns_hknpDecoratorShape_calcMinAngleBetweenFaces

// @f4 0x1418978a0
namespace ns_hknpDecoratorShape_getSignedDistances {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void hknpDecoratorShape_getSignedDistances(Object* apArg1)
{
    apArg1->m30->vf17();
}
}   // namespace ns_hknpDecoratorShape_getSignedDistances

// @f4 0x1418978c0
namespace ns_hknpDecoratorShape_getSignedDistanceContacts {
// addr: 0x1418978c0
// src: reasoned from the virtual table layout

// Collision shape base: the key-mask factory is slot 18 of its virtual table, at 0x90.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void hknpDecoratorShape_getSignedDistanceContacts(int a_key, float a_x, float a_y, int a_flags);   // 0x90

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it decide what its key mask looks like.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void hknpDecoratorShape_getSignedDistanceContacts(int a_key, float a_x, float a_y, int a_flags);

    hknpShape* m_coreShape;          // 0x30
};

void hknpDecoratorShape::hknpDecoratorShape_getSignedDistanceContacts(int a_key, float a_x, float a_y, int a_flags)
{
    m_coreShape->hknpDecoratorShape_getSignedDistanceContacts(a_key, a_x, a_y, a_flags);
}
}   // namespace ns_hknpDecoratorShape_getSignedDistanceContacts

// @f4 0x1418978e0
namespace ns_hknpDecoratorShape_createShapeKeyMask {
// Havok shape types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x1418978e0

class hknpShapeKeyMask;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const void* transform, void* aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int numVertices) const;
    virtual void getSupportingVertex(const void* direction, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, void* plane, int& index) const;
    virtual int getFaceVertices(int face, int numVertices, void* plane, void* vertices) const;
    virtual int getSupportingFace(const void* direction, const void* point, int face, bool accept, int numVertices,
                                  void* vertices, int& index) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int flags, void* writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;

private:
    void* m_shapeData[4]; // 0x10
};

class hknpDecoratorShape : public hknpShape
{
public:
    virtual hknpShapeKeyMask* createShapeKeyMask() const;

private:
    const hknpShape* m_coreShape; // 0x30
    int m_coreShapeSize;          // 0x38
};

hknpShapeKeyMask* hknpDecoratorShape::createShapeKeyMask() const
{
    return m_coreShape->createShapeKeyMask();
}
}   // namespace ns_hknpDecoratorShape_createShapeKeyMask

// @f4 0x141897900
namespace ns_hknpDecoratorShape_getShapeKeys {
// Havok shape types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x141897900

class hknpShapeKeyMask;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    unsigned int m_memSizeAndRefCount; // 0x08
};

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig;

    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const void* transform, void* aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int numVertices) const;
    virtual void getSupportingVertex(const void* direction, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, void* plane, int& index) const;
    virtual int getFaceVertices(int face, int numVertices, void* plane, void* vertices) const;
    virtual int getSupportingFace(const void* direction, const void* point, int face, bool accept, int numVertices,
                                  void* vertices, int& index) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int flags, void* writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int numShapeKeys, int flags, const GetShapeKeysConfig& config) const;

private:
    void* m_shapeData[4]; // 0x10
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape; // 0x30
    int m_coreShapeSize;          // 0x38
};

extern "C" int hknpDecoratorShape_getShapeKeys(const hknpDecoratorShape* self, unsigned int* shapeKeys, int numShapeKeys, int flags,
                             const hknpShape::GetShapeKeysConfig& config)
{
    return self->m_coreShape->getShapeKeys(shapeKeys, numShapeKeys, flags, config);
}
}   // namespace ns_hknpDecoratorShape_getShapeKeys

// @f4 0x141897920
namespace ns_hknpDecoratorShape_getLeafShapes {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
};


void hknpDecoratorShape_getLeafShapes(Object* apArg1)
{
    apArg1->m30->vf21();
}
}   // namespace ns_hknpDecoratorShape_getLeafShapes

// @f4 0x141897940
namespace ns_hknpDecoratorShape_selectLevelOfDetail {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
};


void hknpDecoratorShape_selectLevelOfDetail(Object* apArg1)
{
    apArg1->m30->vf26();
}
}   // namespace ns_hknpDecoratorShape_selectLevelOfDetail

// @f4 0x141897960
namespace ns_hknpDecoratorShape_castRayImpl {
// src: PC_PDB_2019 0x141897960

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through, so the names
// are all the declaration needs.

class hknpCollisionQueryContext;
class hknpRayCastQuery;
class hknpQueryFilterData;
class hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The ray cast is slot 22 of that table, at 0xb0.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual void getShapeKeys();
    virtual void getLeafShapes();

    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;   // 0xb0

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                                     const hknpQueryFilterData& targetShapeFilterData,
                                     const hknpShapeQueryInfo& targetShapeInfo,
                                     hknpCollisionQueryCollector* collector) const
{
    m_coreShape->castRayImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace ns_hknpDecoratorShape_castRayImpl

// @f4 0x141897980
namespace ns_hknpDecoratorShape_queryPointImpl {
// src: PC_PDB_2019 0x141897980

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through.

class hknpAabbQuery;


// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The box query is slot 23 of that table, at 0xb8.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual void getShapeKeys();
    virtual void getLeafShapes();
    virtual void castRayImpl();

    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;   // 0xb8

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo,
                                       hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    m_coreShape->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, hits,
                               nmpInOut);
}
}   // namespace ns_hknpDecoratorShape_queryPointImpl

// @f4 0x1418979a0
namespace ns_hknpDecoratorShape_queryAabbImpl_hkArray {
// src: PC_PDB_2019 0x1418979a0

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through.

class hknpCollisionQueryContext;
class hknpAabbQuery;
class hknpShapeQueryInfo;
class hknpQueryFilterData;
class hkAabb;
class hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The box query override this decorator answers is slot 25, at 0xc8.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual void getShapeKeys();
    virtual void getLeafShapes();
    virtual void castRayImpl();
    virtual void queryPointImpl();
    virtual void Unk_c0();

    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;   // 0xc8

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo,
                                       hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    m_coreShape->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, hits,
                               nmpInOut);
}
}   // namespace ns_hknpDecoratorShape_queryAabbImpl_hkArray

// @f4 0x1418979c0
namespace ns_hknpDecoratorShape_queryAabbImpl_hknpCollisionQueryCollector {
struct Target {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24(int,int,int,int,int) = 0;
};
struct DecoratorShape {
    long long unk00, unk08, unk10, unk18, unk20, unk28;
    Target* target;
};
void hknpDecoratorShape_queryAabbImpl_hknpCollisionQueryCollector(DecoratorShape* shape,int a,int b,int c,int d,int e) { shape->target->vf24(a,b,c,d,e); }
}   // namespace ns_hknpDecoratorShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x1418979e0
namespace ns_hknpDecoratorShape_buildMassProperties {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
};


void hknpDecoratorShape_buildMassProperties(Object* apArg1)
{
    apArg1->m30->vf27();
}
}   // namespace ns_hknpDecoratorShape_buildMassProperties

// @f4 0x141897a00
namespace ns_hknpDecoratorShape_buildSurfaceGeometry {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void vf28(void*);
};


void* hknpDecoratorShape_buildSurfaceGeometry(Object* apArg1, void* apArg2)
{
    apArg1->m30->vf28(apArg2);
    return apArg2;
}
}   // namespace ns_hknpDecoratorShape_buildSurfaceGeometry

// @f4 0x141897a20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpDecoratorShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141897a70
namespace ns_hknpDecoratorShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// The base of every physics shape; its destructor lives elsewhere.
class hknpShape : public hkReferencedObject {
public:
    hknpShape();
    virtual ~hknpShape();

    char m_shapeData[0x30 - 0x10];
};

// A shape that wraps another shape.  src: PC_PDB_2019 (64 bytes)
class hknpDecoratorShape : public hknpShape {
public:
    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hknpDecoratorShape* object = static_cast<hknpDecoratorShape*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hknpDecoratorShape) : object->m_memSize);
    }

    const hknpShape* m_coreShape;
    int m_coreShapeSize;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x141897a70
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hknpDecoratorShape>(void*);
}   // namespace ns_hknpDecoratorShape_scalar_deleting_dtor
