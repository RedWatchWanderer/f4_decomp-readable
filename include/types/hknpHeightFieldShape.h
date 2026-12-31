// hknpHeightFieldShape: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkAabb;
class hkClass;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkResult;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
struct hknpAabbQuery;
struct hknpCdBody;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
struct hknpSolverInfo;
namespace hkcdGsk { struct Cache; }

class hknpHeightFieldShape
{
public:
    virtual ~hknpHeightFieldShape();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(const unsigned char *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(void *, void *) const;   // const hknpShape::SdfQuery &; hknpShape::SdfContactPoint *
    virtual int getSignedDistanceContacts(const hknpCdBody &, float, int, void *) const;   // hkBlockStream<hknpShape::SdfContactPoint>::Writer &
    virtual hknpShapeKeyMask *createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, void *) const;   // const hknpShape::GetShapeKeysConfig &
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, void *, hkAabb *) const;   // hkArray<unsigned int,hkContainerHeapAllocator> *
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(void *, hkDiagonalizedMassProperties &) const;   // const hknpShape::MassConfig &
    virtual hkResult buildSurfaceGeometry(void *, hkGeometry *) const;   // const hknpShape::BuildSurfaceGeometryConfig &
    virtual void checkConsistency() const;
    virtual void getQuadInfoAt(int, int, hkVector4f *, unsigned short *, unsigned int *) const;
    virtual void getCoarseMinMax(int, int, int, hkVector4f *, hkVector4f *) const;
};
