// Functions of Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <Windows.h>
#include <emmintrin.h>

// @f4 0x1416df480
namespace ns_hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object);

extern const char hknpScaledConvexShapeBase_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(object);
    object->vtable = &hknpScaledConvexShapeBase_vftable;
    return object;
}
}   // namespace ns_hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag

// @f4 0x1416df4b0
namespace ns_hknpScaledConvexShapeBase_calcSize {
struct Obj
{
    int hknpScaledConvexShapeBase_calcSize();
};

int Obj::hknpScaledConvexShapeBase_calcSize()
{
    return 0x60;
}
}   // namespace ns_hknpScaledConvexShapeBase_calcSize

// @f4 0x1416df4c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpScaledConvexShapeBase_calcAabb {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties *m_properties;
  char m_padding[8];
};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  hkRelArray<hkcdVertex> m_vertices;
  const hkcdVertex *getVertices() const { return m_vertices.begin(); }
  int getNumberOfVertices() const { return m_vertices.m_size; }
};
class hknpDecoratorShape : public hknpShape {
protected:
  const hknpShape *m_coreShape;
  int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
  hkVector4f m_scale, m_translation;

public:
  virtual void calcAabb(const hkTransformf &transform, hkAabb &bounds) const;
};

// src: PC_PDB_2019 0x1416df4c0
void hknpScaledConvexShapeBase::calcAabb(const hkTransformf &transform, hkAabb &bounds) const {
  hkVector4f localMin;
  localMin.setConstant<HK_QUADREAL_MAX>();
  hkVector4f localMax;
  localMax.setNeg<4>(localMin);
  const hknpConvexShape *convex = static_cast<const hknpConvexShape *>(m_coreShape);
  const hkcdVertex *vertices = convex->getVertices();
  for (int remaining = convex->getNumberOfVertices(); remaining > 0; remaining -= 4) {
    localMin.setMin(localMin, vertices[0]);
    localMax.setMax(localMax, vertices[0]);
    localMin.setMin(localMin, vertices[1]);
    localMax.setMax(localMax, vertices[1]);
    localMin.setMin(localMin, vertices[2]);
    localMax.setMax(localMax, vertices[2]);
    localMin.setMin(localMin, vertices[3]);
    localMax.setMax(localMax, vertices[3]);
    vertices += 4;
  }

  hkVector4f center, halfExtents;
  hkVector4f centerSum;
  centerSum.setAdd(localMin, localMax);
  center.setMul(centerSum, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
  hkVector4f extentSub;
  extentSub.setSub(localMax, localMin);
  halfExtents.setMul(extentSub, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
  center.mul(m_scale);
  center.add(m_translation);
  halfExtents.mul(m_scale);

  hkVector4f axis0;
  axis0.setBroadcast<0>(halfExtents);
  hkVector4f axis1;
  axis1.setBroadcast<1>(halfExtents);
  hkVector4f axis2;
  axis2.setBroadcast<2>(halfExtents);
  axis0.mul(transform.getRotation().getColumn<0>());
  axis1.mul(transform.getRotation().getColumn<1>());
  axis2.mul(transform.getRotation().getColumn<2>());
  axis0.setAbs(axis0);
  axis1.setAbs(axis1);
  axis2.setAbs(axis2);
  hkVector4f positive;
  positive.setAdd(axis0, axis1);
  positive.add(axis2);
  hkVector4f worldCenter;
  worldCenter._setTransformedPos(transform, center);
  hkVector4f negative;
  negative.setNeg<4>(positive);
  hkVector4f maximum = worldCenter;
  maximum.add(positive);
  negative.add(worldCenter);
  bounds.m_max = maximum;
  bounds.m_min = negative;
  bounds.expandBy(hkSimdFloat32::fromFloat(m_convexRadius));
}
}   // namespace ns_hknpScaledConvexShapeBase_calcAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416df630
namespace ns_hknpScaledConvexShapeBase_getNumberOfSupportVertices {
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


void hknpScaledConvexShapeBase_getNumberOfSupportVertices(Object* apArg1)
{
    apArg1->m30->vf8();
}
}   // namespace ns_hknpScaledConvexShapeBase_getNumberOfSupportVertices

// @f4 0x1416df6c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpScaledConvexShapeBase_getSupportingVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties *m_properties;
  char m_padding[8];
};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) +
                                       m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  hkRelArray<hkcdVertex> m_vertices;
  const hkcdVertex *getVertices() const { return m_vertices.begin(); }
  int getNumberOfVertices() const { return m_vertices.m_size; }
};
class hknpDecoratorShape : public hknpShape {
protected:
  const hknpShape *m_coreShape;
  int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
  hkVector4f m_scale, m_translation;

public:
  virtual void getSupportingVertex(const hkVector4f &direction,
                                   hkcdVertex *svOut) const;
};

static __forceinline void selectSupportingVertex(const hkcdVertex *vertices,
                                                 int numVertices,
                                                 const hkVector4f &direction,
                                                 hkcdVertex *result) {
  const hkVector4f *cursor = vertices;
  hkMxVectorf<4> bestVertices;
  bestVertices.moveLoad(cursor);
  hkMxSinglef<4> broadcastDirection;
  broadcastDirection.setVector(direction);
  cursor += 4;
  int remaining = numVertices - 4;
  hkMxRealf<4> bestDots;
  bestDots.setDot<3>(broadcastDirection, bestVertices);
  while (remaining > 0) {
    hkMxVectorf<4> batch;
    batch.moveLoad(cursor);
    hkMxRealf<4> batchDots;
    batchDots.setDot<3>(broadcastDirection, batch);
    hkMxMaskf<4> better;
    hkMxVectorf<4> batchDotVectors;
    batchDotVectors.setBroadcast(batchDots);
    bestDots.less(batchDotVectors, better);
    bestDots.setSelect(better, batchDots, bestDots);
    bestVertices.setSelect(better, batch, bestVertices);
    cursor += 4;
    remaining -= 4;
  }
  hkVector4f winner;
  {
    hkVector4fComparison secondWins = bestDots.getReal<1>().greater(bestDots.getReal<0>());
    hkVector4fComparison fourthWins = bestDots.getReal<3>().greater(bestDots.getReal<2>());
    hkSimdFloat32 dot01;
    dot01.setSelect(secondWins, bestDots.getReal<1>(), bestDots.getReal<0>());
    hkVector4f vertex01;
    vertex01.setSelect(secondWins, bestVertices.getVector<1>(), bestVertices.getVector<0>());
    hkSimdFloat32 dot23;
    dot23.setSelect(fourthWins, bestDots.getReal<3>(), bestDots.getReal<2>());
    hkVector4f vertex23;
    vertex23.setSelect(fourthWins, bestVertices.getVector<3>(), bestVertices.getVector<2>());
    hkVector4fComparison firstPairWins = dot01.greater(dot23);
    winner.setSelect(firstPairWins, vertex01, vertex23);
  }
  *static_cast<hkVector4f *>(result) = winner;
}

// src: PC_PDB_2019 0x1416df6c0
void hknpScaledConvexShapeBase::getSupportingVertex(const hkVector4f &direction,
                                                    hkcdVertex *svOut) const {
  hkVector4f scaledDirection = direction;
  scaledDirection.mul(m_scale);
  const hknpConvexShape *convex = static_cast<const hknpConvexShape *>(m_coreShape);
  hkcdVertex vertex;
  selectSupportingVertex(convex->getVertices(), convex->getNumberOfVertices(), scaledDirection, &vertex);
  hkVector4f transformed;
  transformed.setAddMul(m_translation, m_scale, vertex);
  svOut->setXYZ_W(transformed, vertex);
}
}   // namespace ns_hknpScaledConvexShapeBase_getSupportingVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416dfa20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpScaledConvexShapeBase_convertVertexIdsToVertices {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?convertVertexIdsToVertices@hknpScaledConvexShapeBase@@UEBAXPEBEHPEAVhkcdVertex@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Decorator/Scaled/hknpScaledConvexShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
class hkcdVertex;
struct hknpCollisionDispatchType;
class hknpDecoratorShape;
class hknpScaledConvexShapeBase;
class hknpShape;
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpDecoratorShape : public hknpShape
{
public:
	const hknpShape* m_coreShape;
	int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numVerts, hkcdVertex * verticesOut) const;
	hkVector4f m_scale;
	hkVector4f m_translation;
};
class hkcdVertex : public hkVector4f
{
public:
};
extern const unsigned char hknpConvexShape_convertVertexIdsToVertices_mask[];
void hknpScaledConvexShapeBase::convertVertexIdsToVertices(unsigned char const * ids, int numVerts, hkcdVertex * verticesOut) const
{
    const char* rel = (const char*)m_coreShape + 0x30;
    const hkcdVertex* vertices = (const hkcdVertex*)(rel + *(const unsigned short*)(rel + 2));
    long long n = numVerts;
    hkVector4f v0 = vertices[ids[0]];
    hkVector4f v1 = vertices[ids[1] & hknpConvexShape_convertVertexIdsToVertices_mask[n + 1]];
    hkVector4f v2 = vertices[ids[2] & hknpConvexShape_convertVertexIdsToVertices_mask[n]];
    verticesOut[0] = (const hkcdVertex&)v0;
    verticesOut[1] = (const hkcdVertex&)v1;
    verticesOut[2] = (const hkcdVertex&)v2;
    hkcdVertex* p = verticesOut;
    if (n > 0)
    {
        do
        {
            hkVector4f v;
            v.setAddMul(m_translation, m_scale, *p);
            p->setXYZ_W(v, *p);
            ++p;
        } while (--n != 0);
    }
}
}   // namespace ns_hknpScaledConvexShapeBase_convertVertexIdsToVertices
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416dfad0
namespace ns_hknpScaledConvexShapeBase_getNumberOfFaces {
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


void hknpScaledConvexShapeBase_getNumberOfFaces(Object* apArg1)
{
    apArg1->m30->vf12();
}
}   // namespace ns_hknpScaledConvexShapeBase_getNumberOfFaces

// @f4 0x1416dfc20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpScaledConvexShapeBase_getFaceInfo {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkRefCountedProperties;

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleInOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 m_pad28;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_coreShape;
    hkUint32 m_coreShapeSize;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleInOut) const;

    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfc20
void hknpScaledConvexShapeBase::getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleInOut) const
{
    m_coreShape->getFaceInfo(faceId, planeOut, minAngleInOut);

    if (m_scale.getInt24W() != 0) {
        planeOut.setW(m_scale.getComponent<0>() * planeOut.getComponent<3>());
        { hkVector4f p = planeOut; p.setW(p.getComponent<3>() - m_translation.dot<3>(p)); planeOut = p; }
    } else {
        hkVector4f plane = planeOut;
        hkSimdFloat32 d = plane.getComponent<3>();
        hkVector4f invScale;
        invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(m_scale);
        plane.mul(invScale);
        hkSimdFloat32 invLen = plane.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        plane.setW(d);
        plane.mul(invLen);
        planeOut = plane;
        { hkVector4f p = planeOut; p.setW(p.getComponent<3>() - m_translation.dot<3>(p)); planeOut = p; }

        float fOrigAngle = static_cast<float>(minAngleInOut) * 0.006159985903650522f;
        hkVector4f normScale;
        normScale.setMul(m_scale.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(), m_scale);
        normScale.setAbs(normScale);
        float fMinScale = normScale.horizontalMin<3>().getReal();
        int iAngle = static_cast<int>(((fMinScale * fOrigAngle) * 510.0f) * 0.31830987334251404f + 0.5f);
        if (iAngle < 0)
            iAngle = 0;
        else if (iAngle > 255)
            iAngle = 255;
        minAngleInOut = iAngle;
    }
}
}   // namespace ns_hknpScaledConvexShapeBase_getFaceInfo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416dfe50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpScaledConvexShapeBase_getSupportingFace {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: Reciprocal refinement constants used by the scaled shape.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkcdGsk
{
public:
    struct Cache;
};

class hkcdVertex;
class hkRefCountedProperties;
class hknpShapeSignals;

struct hknpShapeType
{
    enum Enum { Invalid };
};

// src: PC_PDB_2019 shape hierarchy and virtual method names
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint,
        const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId,
        hkVector4f& planeOut, int& minAngleOut) const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

// src: PC_PDB_2019 base class and decorator child shape
class hknpDecoratorShape : public hknpShape
{
protected:
    __declspec(align(16)) hkRefPtr<const hknpShape> m_childShape;
};

// src: PC_PDB_2019 0x1416dfe50
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint,
        const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId,
        hkVector4f& planeOut, int& minAngleOut) const;

protected:
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfe50
int hknpScaledConvexShapeBase::getSupportingFace(const hkVector4f& direction,
    const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB,
    unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const
{
    hkVector4f inverseScale;
    inverseScale.setReciprocal(m_scale);

    hkVector4f surfacePointLocal;
    surfacePointLocal.setSub(surfacePoint, m_translation);
    surfacePointLocal.mul(inverseScale);

    hkVector4f directionLocal;
    if (m_scale.getInt24W() == 0) {
        directionLocal = direction;
        hkVector4Util::scalePlane(inverseScale, directionLocal);
    } else {
        directionLocal.setMul(inverseScale, direction);
    }

    hkVector4f planeOutLocal = directionLocal;
    const int faceId = m_childShape->getSupportingFace(directionLocal, surfacePointLocal,
        gskCache, useB, prevFaceId, planeOutLocal, minAngleOut);

    if (m_scale.getInt24W() == 0) {
        minAngleOut = 0;
        hkVector4Util::scalePlane(m_scale, planeOutLocal);
    } else {
        planeOutLocal.setW(planeOutLocal.getW() * m_scale.getComponent<0>());
    }

    hkVector4Util::translatePlane(m_translation, planeOutLocal);
    planeOut = planeOutLocal;
    return faceId;
}
}   // namespace ns_hknpScaledConvexShapeBase_getSupportingFace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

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

// @f4 0x1416e24c0
namespace ns_hknpScaledConvexShapeBase_queryPointImpl {
// src: PC_PDB_2019 0x1416e24c0

// The shape query types are not part of the shared headers, so only what this forwarder needs is
// declared here.

struct hknpCollisionQueryContext
{
};

struct hknpPointQuery
{
};

struct hknpQueryFilterData
{
};

struct hknpShapeQueryInfo
{
};

class hknpCollisionQueryCollector
{
};

class hknpShape
{
public:
    virtual ~hknpShape();
};

class hknpShapeUtil
{
public:
    static void queryPointUsingSphereShape(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                           const hknpShape* shape, const hknpQueryFilterData& filterData,
                                           const hknpShapeQueryInfo& queryInfo,
                                           hknpCollisionQueryCollector* collector);
};

class hknpScaledConvexShapeBase : public hknpShape
{
public:
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& queryInfo,
                                hknpCollisionQueryCollector* collector) const;
};

void hknpScaledConvexShapeBase::queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                               const hknpQueryFilterData& filterData,
                                               const hknpShapeQueryInfo& queryInfo,
                                               hknpCollisionQueryCollector* collector) const
{
    hknpShapeUtil::queryPointUsingSphereShape(context, query, this, filterData, queryInfo, collector);
}
}   // namespace ns_hknpScaledConvexShapeBase_queryPointImpl

// @f4 0x1416e24e0
namespace ns_hknpScaledConvexShapeBase_queryAabbImpl_hkArray {
struct hknpCollisionQuery { unsigned char pad[0x20]; };
struct hknpAabbQuery : hknpCollisionQuery { hkAabb m_aabb; };
struct hknpShapeQueryInfo { unsigned char pad[0x18]; unsigned int m_key; };
struct hknpQueryFilterData {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpCollisionQueryContext { void* m_dispatcher; };

struct FilterInput {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
    hkUint64 m_body;
    hkUint64 m_rootShape;
    hkUint64 m_parentShape;
    hkUint32 m_shapeKeyPath;
    unsigned char pad2c[4];
    const void* m_shape;
};

struct Dispatcher {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual bool queryAabb(unsigned int type, bool aabbOnly,
        const FilterInput& queryInput, const FilterInput& targetInput) { return false; }
};
struct ShapeBase {
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}
    virtual void s7() {}
    virtual void s8() {}
};

struct hknpScaledConvexShapeBase : ShapeBase {
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
};

extern hkTransformf g_vectorfConstants_29_m128_f32_0;
extern "C" void hknpQueryAabbNmpUtil_checkOverlapWithNmp(const hkAabb&, const hkAabb&, hkAabb*);

// src: PC_PDB_2019 0x1416e24e0
void hknpScaledConvexShapeBase::queryAabbImpl(hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    FilterInput targetSide;
    FilterInput querySide;
    hkAabb targetAabb;
    calcAabb(g_vectorfConstants_29_m128_f32_0, targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut) hknpQueryAabbNmpUtil_checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        return;
    }

    Dispatcher* dispatcher = *(Dispatcher**)&query;
    if (!dispatcher) goto appendHit;

    querySide.m_materialId = *(const hkUint16*)((const char*)&query + 8);
    querySide.m_collisionFilterInfo = *(const hkUint32*)((const char*)&query + 0xc);
    querySide.m_userData = *(const hkUint64*)((const char*)&query + 0x10);
    querySide.m_body = *(const hkUint64*)&queryShapeInfo;
    querySide.m_rootShape = *(const hkUint64*)((const char*)&queryShapeInfo + 8);
    querySide.m_parentShape = *(const hkUint64*)((const char*)&queryShapeInfo + 0x10);
    querySide.m_shapeKeyPath = *(const hkUint32*)((const char*)&queryShapeInfo + 0x18);
    querySide.m_shape = 0;

    targetSide.m_materialId = targetShapeFilterData.m_materialId;
    targetSide.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    targetSide.m_userData = targetShapeFilterData.m_userData;
    targetSide.m_body = *(const hkUint64*)&targetShapeInfo;
    targetSide.m_rootShape = *(const hkUint64*)((const char*)&targetShapeInfo + 8);
    targetSide.m_parentShape = *(const hkUint64*)((const char*)&targetShapeInfo + 0x10);
    targetSide.m_shapeKeyPath = *(const hkUint32*)((const char*)&targetShapeInfo + 0x18);
    targetSide.m_shape = this;

    if (!dispatcher->queryAabb(5, true, querySide, targetSide))
        return;

appendHit:
    hkUint32 key = targetShapeInfo.m_key;
    hits->pushBack(key);
}
}   // namespace ns_hknpScaledConvexShapeBase_queryAabbImpl_hkArray

// @f4 0x1416e26a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpScaledConvexShapeBase_queryAabbImpl_hknpCollisionQueryCollector {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    static __forceinline hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    hkUint32 m_serialAndIndex;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkVector4f m_unknown40;
    hkVector4f m_unknown50;
    hknpBodyId m_id;
};

class hknpShape;
class hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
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

struct hknpCollisionQueryType
{
    enum Enum { QUERY_AABB = 5 };
};

class hknpCollisionFilter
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
    virtual ~hknpCollisionFilter();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint64 m_unknown18;
};

struct hknpAabbQuery : public hknpCollisionQuery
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
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_queryType;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown08();
    virtual void unknown10();
    virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpCollisionQueryContext;

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
};

extern unsigned char g_vectorfConstants_29_m128_f32_0[];
extern "C" void hknpQueryAabbNmpUtil_checkOverlapWithNmp(const hkAabb&, const hkAabb&, hkAabb*);

static __forceinline void hknpScaledConvexShapeBase_queryAabbImpl_addHit(const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                               const hknpQueryFilterData& targetShapeFilterData,
                                               const hknpShapeQueryInfo& targetShapeInfo,
                                               hknpCollisionQueryCollector* collector)
{
    const hkUint32 targetShapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    const hknpBody* targetBody = targetShapeInfo.m_body;
    hknpCollisionResult hit;
    hit.m_position.setZero();
    hit.m_normal.setZero();
    hit.m_fraction = 3.40282e+38f;
    hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
}

void hknpScaledConvexShapeBase_queryAabbImpl(hknpShape* apThis, hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                   const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                   const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut)
{
    hkAabb targetAabb;
    apThis->calcAabb(hkTransformf::getIdentity(), targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut)
        {
            hknpQueryAabbNmpUtil_checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        }
        return;
    }

    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
        shapeFilterInputA.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = 0;

        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
        shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        shapeFilterInputB.m_filterData.m_userData = targetShapeFilterData.m_userData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = apThis;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
        {
            return;
        }
    }

    hknpScaledConvexShapeBase_queryAabbImpl_addHit(query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace ns_hknpScaledConvexShapeBase_queryAabbImpl_hknpCollisionQueryCollector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e28a0
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpScaledConvexShapeBase_buildMassProperties {
#define g_vectorfConstants g_vectorfConstants_2

struct hkDiagonalizedMassProperties;
class hkRefCountedProperties;
class hknpShapeSignals;
struct hknpShapeType { enum Enum : int; };
class hkcdVertex : public hkVector4f {};

class hknpShape : public hkReferencedObject {
public:
    struct MassConfig {
        enum Quality { QUALITY_LOW, QUALITY_MEDIUM, QUALITY_HIGH };
        Quality m_quality;
        hkReal m_massOrNegativeDensity;
        hkReal m_inertiaFactor;
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

class hknpConvexShape : public hknpShape {};
class hknpDecoratorShape : public hknpShape {
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;
};

struct hknpConvexShapeUtil {
    static int getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

struct hknpShapeUtil {
    static hkResult buildHullMassProperties(const hknpShape::MassConfig& config, const hkVector4f* vertices,
                                            int numVertices, hkReal radius, hkDiagonalizedMassProperties& massProperties);
    static hkResult buildAabbMassProperties(const hknpShape::MassConfig& config, const hkAabb& aabb,
                                            hkDiagonalizedMassProperties& massProperties);
};

// src: PC_PDB_2019 0x1416e28a0
void hknpScaledConvexShapeBase::buildMassProperties(const MassConfig& config,
                                                    hkDiagonalizedMassProperties& massProperties) const
{
    const hknpConvexShape* child = static_cast<const hknpConvexShape*>(m_childShape);
    const int capacity = getNumberOfSupportVertices();
    hkcdVertex* buffer = hkAllocateStack<hkcdVertex>(capacity);
    const hkcdVertex* vertices = getSupportVertices(buffer, getNumberOfSupportVertices());
    const int numVertices = hknpConvexShapeUtil::getNumberOfUniqueVertices(child);
    hkAabb aabb;
    if (config.m_quality == MassConfig::QUALITY_HIGH) {
        hknpShapeUtil::buildHullMassProperties(config, vertices, numVertices, m_convexRadius, massProperties);
    } else {
        aabb.setEmpty();
        for (int i = 0; i < numVertices; ++i) {
            aabb.includePoint(buffer[i]);
        }
        hkSimdFloat32 radius;
        radius.setFromFloat(m_convexRadius);
        aabb.expandBy(radius);
        hknpShapeUtil::buildAabbMassProperties(config, aabb, massProperties);
    }
    hkDeallocateStack(buffer, capacity);
}
}   // namespace ns_hknpScaledConvexShapeBase_buildMassProperties
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416e2a40
namespace ns_hknpScaledConvexShapeBase_buildSurfaceGeometry {
struct BuildConfig {
    unsigned int flags;
};

struct Geometry {
    unsigned int version;
};

struct SurfaceShape {
    unsigned int unused;
};

extern int hknpShapeUtil_createConvexHullGeometry(const BuildConfig* config, const SurfaceShape* shape,
                         unsigned int version, unsigned int extra, int sentinel);

// src: PC_PDB_2019 0x1416e2a40
BuildConfig* hknpScaledConvexShapeBase_buildSurfaceGeometry(SurfaceShape* self, const BuildConfig* config,
                           const Geometry* geometryOut, unsigned int extra)
{
    hknpShapeUtil_createConvexHullGeometry(config, self, geometryOut->version, extra, 0xffff);
    return (BuildConfig*)config;
}
}   // namespace ns_hknpScaledConvexShapeBase_buildSurfaceGeometry

// @f4 0x1416e2a70
namespace ns_hknpScaledConvexShape_ctor_hknpConvexShape {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_MODE_UNKNOWN = 0
    };
};

class hknpConvexShape
{
public:
    virtual ~hknpConvexShape();
    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void addReference()
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
};

class hknpShapeSignals
{
public:
    void* m_first;
    void* m_second;

    hknpShapeSignals() : m_first(0), m_second(0) {}
};

class hknpScaledConvexShapeBase
{
public:
    virtual ~hknpScaledConvexShapeBase();
    hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    hknpConvexShape* m_childShape;
    int64_t unk38;
    int64_t unk40;
    int64_t unk48;
    int64_t unk50;
    int64_t unk58;
};

class hknpScaledConvexShape : public hknpScaledConvexShapeBase
{
public:
    hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

    hknpShapeSignals m_mutationSignals;
};

// src: PC_PDB_2019 0x1416e2a70
hknpScaledConvexShape::hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode)
    : hknpScaledConvexShapeBase(childShape, scale, mode)
    , m_mutationSignals()
{
    m_childShape->addReference();
}
}   // namespace ns_hknpScaledConvexShape_ctor_hknpConvexShape

// @f4 0x1416e2ad0
namespace ns_hknpScaledConvexShape_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char hknpScaledConvexShape_vftable[];
void hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag(void*);

void* hknpScaledConvexShape_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hknpScaledConvexShape_vftable;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace ns_hknpScaledConvexShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x1416e2b10
namespace ns_hknpScaledConvexShape_getMutationSignals {
// src: PC_PDB_2019 0x1416e2b10
class hknpShapeSignals;
class hknpScaledConvexShape {
public:
    virtual class hknpShapeSignals * getMutationSignals();
};

class hknpShapeSignals * hknpScaledConvexShape::getMutationSignals()
{
    return reinterpret_cast<class hknpShapeSignals *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace ns_hknpScaledConvexShape_getMutationSignals

// @f4 0x1416e2ba0
namespace ns_hkcdPointSegmentDistanceSquared_hknpScaledConvexShape {
// Same point-segment projection as the verified Havok twin.
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hknpScaledConvexShape(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace ns_hkcdPointSegmentDistanceSquared_hknpScaledConvexShape

// @f4 0x1416e2c90
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_boundMinAngle {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace {
// src: PC_PDB_2019 0x1416e2c90
float _boundMinAngle(const hkVector4f& scale, float minAngle)
{
	hkVector4f dir = scale;
	dir.normalize<3>();
	dir.setAbs(dir);
	return dir.horizontalMin<3>().getReal() * minAngle;
}
}
}   // namespace ns_boundMinAngle
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416e2d90
namespace ns_hkLocalBuffer_hkcdVertex_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks are carved off the current slab in order.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

template <typename TYPE>
inline TYPE* hkAllocateStack(int n, const char* what)
{
    return static_cast<TYPE*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(TYPE))));
}

struct hkcdVertex {
    float m_quad[4];
};

template <typename T>
class hkFixedArray {
public:
    hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}

    T* m_data;
    int m_size;
};

// A scratch array on the thread's stack allocator.
template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x1416e2d90
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
    : hkFixedArray<T>(hkAllocateStack<T>(capacity, what), capacity)
{
}

template hkLocalBuffer<hkcdVertex>::hkLocalBuffer(int capacity, const char* what);
}   // namespace ns_hkLocalBuffer_hkcdVertex_ctor

// @f4 0x1416e2e70
namespace ns_hkInplaceArray_hkVector4f_64_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray();
    T m_storage[N];
};

// src: PC_PDB_2019 0x1416e2e70
template <>
hkInplaceArray<hkVector4f, 64, hkContainerHeapAllocator>::~hkInplaceArray() {
}
}   // namespace ns_hkInplaceArray_hkVector4f_64_hkContainerHeapAllocator_dtor

// @f4 0x1416e2ed0
namespace ns_hkLocalBuffer_hkcdVertex_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};
class hkcdVertex { float m_position[4]; };

// src: PC_PDB_2019 0x1416e2ed0
template <>
hkLocalBuffer<hkcdVertex>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hkcdVertex_dtor

// @f4 0x1416e2f50
namespace ns_hknpScaledConvexShape_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpScaledConvexShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpScaledConvexShape_operator_delete

// @f4 0x1416e2fa0
namespace ns_hknpScaledConvexShapeBase_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpScaledConvexShapeBase_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpScaledConvexShapeBase_operator_delete

// @f4 0x1416e2ff0
namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpScaledConvexShapeScaleAndTransformCollector_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_operator_delete

// @f4 0x1416e3060
namespace ns_hknpScaledConvexShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpScaledConvexShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpScaledConvexShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpScaledConvexShape_scalar_deleting_dtor

// @f4 0x1416e30c0
namespace ns_hknpScaledConvexShapeBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpScaledConvexShapeBase_scalar_deleting_dtor

// @f4 0x1416e3120
namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpScaledConvexShapeScaleAndTransformCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return argument1;
}
}   // namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_scalar_deleting_dtor

// @f4 0x1416e3160
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_addHit {
// the unit was built with HK_DISABLE_MATH_CONSTRUCTORS (the shared prelude's documented switch)
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (function name, parameter name, the local hit; class, member and virtual names and layouts of the
// stand-in types below); hknp is not in the Havok 2014.1.0 SDK we hold; the vector and transform code is the SDK's
// (the shared prelude)

// src: PDB 1.10.155 (members m_position, m_normal); the fraction, body infos, query type and hit result are copied only
struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    unsigned char unknown020[0x40];
};

// src: PDB 1.10.155 (class, base, members, virtual slots 2 to 6)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace
{
    // src: PDB 1.10.155 (class, base, members, the overrides of slots 2 to 6)
    class hknpScaledConvexShapeScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        virtual void reset();
        virtual void addHit(const hknpCollisionResult& flippedHit);
        virtual bool hasHit() const;
        virtual int getNumHits() const;
        virtual const hknpCollisionResult* getHits() const;

        hkVector4f m_translation;
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf* m_transform;
        hknpCollisionQueryCollector* m_childCollector;
    };
}

// a hit against the unscaled child shape, taken back into the scaled shape's space (position scaled, offset and
// transformed; normal scaled by the inverse scale, rotated and normalized) and passed to the child collector, whose
// early-out threshold this collector then takes over
void hknpScaledConvexShapeScaleAndTransformCollector::addHit(const hknpCollisionResult& flippedHit)
{
    hknpCollisionResult hit = flippedHit;

    hit.m_position.mul(m_scale);
    hit.m_position.add(m_translation);
    hit.m_position._setTransformedPos(*m_transform, hit.m_position);

    hit.m_normal.mul(m_invScale);
    hit.m_normal._setRotatedDir(m_transform->getRotation(), hit.m_normal);
    hit.m_normal.normalize<3, HK_ACC_MID, HK_SQRT_IGNORE>();

    m_childCollector->addHit(hit);
    m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
}   // namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_addHit
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e3290
namespace ns_hkAabbUtil_calcAabb_hkTransformf_hkVector4f {
class hkVector4f
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    template<int I>
    __forceinline void setBroadcast(const hkVector4f& v) { m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    __forceinline void mul(const hkVector4f& a) { m_quad = _mm_mul_ps(m_quad, a.m_quad); }
    __forceinline void setAbs(const hkVector4f& v) { m_quad = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v.m_quad), 1), 1)); }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        mask = _mm_shuffle_epi32(mask, 0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

class hkMatrix3f
{
public:
    template<int I>
    const hkVector4f& getColumn() const { return (&m_col0)[I]; }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    template<int I>
    const hkVector4f& getColumn() const { return I < 3 ? m_rotation.getColumn<I>() : m_translation; }
    const hkVector4f& getTranslation() const { return m_translation; }

    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center, hkAabb& aabbOut);
}

// World AABB of a box with the given local center and half extents.
// src: PC_PDB_2019 0x1416e3290
void hkAabbUtil::calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center, hkAabb& aabbOut)
{
    hkVector4f he0; he0.setBroadcast<0>(halfExtents);
    hkVector4f he1; he1.setBroadcast<1>(halfExtents);
    hkVector4f he2; he2.setBroadcast<2>(halfExtents);
    he0.mul(localToWorld.m_rotation.getColumn<0>());
    he1.mul(localToWorld.m_rotation.getColumn<1>());
    he2.mul(localToWorld.m_rotation.getColumn<2>());
    he0.setAbs(he0);
    he1.setAbs(he1);
    he2.setAbs(he2);
    hkVector4f max; max.setAdd(he0, he1);
    max.add(he2);

    hkVector4f c0; c0.setBroadcast<0>(center);
    hkVector4f c1; c1.setBroadcast<1>(center);
    hkVector4f c2; c2.setBroadcast<2>(center);
    c0.mul(localToWorld.m_rotation.getColumn<0>());
    c1.mul(localToWorld.m_rotation.getColumn<1>());
    c2.mul(localToWorld.m_rotation.getColumn<2>());
    hkVector4f transformedCenter; transformedCenter.setAdd(c0, c1);
    transformedCenter.add(c2);
    transformedCenter.add(localToWorld.getTranslation());

    hkVector4f min; min.setNeg4(max);
    aabbOut.m_max.setAdd(transformedCenter, max);
    aabbOut.m_min.setAdd(min, transformedCenter);
}
}   // namespace ns_hkAabbUtil_calcAabb_hkTransformf_hkVector4f

// @f4 0x1416e33b0
namespace ns_hknpScaledConvexShapeBase_createShapeKeyMask {
struct hknpShapeKeyMask;

class hknpScaledConvexShapeBase
{
public:
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
};

// src: PC_PDB_2019 0x1416e33b0
hknpShapeKeyMask* hknpScaledConvexShapeBase::createShapeKeyMask() const
{
    return 0;
}
}   // namespace ns_hknpScaledConvexShapeBase_createShapeKeyMask

// @f4 0x1416e33c0
namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_getHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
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


void hknpScaledConvexShapeScaleAndTransformCollector_getHits(Object* apArg1)
{
    apArg1->m58->vf6();
}
}   // namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_getHits

// @f4 0x1416e33d0
namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_getNumHits {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpScaledConvexShapeScaleAndTransformCollector_getNumHits(Object* apArg1)
{
    apArg1->m58->vf5();
}
}   // namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_getNumHits

// @f4 0x1416e33e0
namespace ns_hknpScaledConvexShapeBase_getType {
struct Obj
{
    int hknpScaledConvexShapeBase_getType();
};

int Obj::hknpScaledConvexShapeBase_getType()
{
    return 0xb;
}
}   // namespace ns_hknpScaledConvexShapeBase_getType

// @f4 0x1416e33f0
namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_hasHit {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hknpScaledConvexShapeScaleAndTransformCollector_hasHit(Object* apArg1)
{
    apArg1->m58->vf4();
}
}   // namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_hasHit

// @f4 0x1416e3400
namespace ns_hknpScaledConvexShapeBase_init {
struct hknpShapeType
{
    enum Enum : int
    {
        ENUM_PLACEHOLDER
    };
};

class hkcdVertex;

struct hknpShape
{
    enum ScaleMode : int
    {
        SCALE_MODE_PLACEHOLDER
    };

    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual hknpShapeType::Enum getType() const = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void* getMutationSignals() = 0;

    unsigned __int64 field08;
    unsigned short m_flags;
    unsigned short field12;
    float m_convexRadius;
    unsigned __int64 field18;
    unsigned __int64 field20;
    unsigned __int64 field28;
};

struct hknpRelArrayVertex
{
    unsigned short m_size;
    unsigned short m_offset;

    hkcdVertex const* begin() const
    {
        return reinterpret_cast<hkcdVertex const*>(reinterpret_cast<unsigned char const*>(this) + m_offset);
    }
};

struct hknpConvexShape : hknpShape
{
    hknpRelArrayVertex m_vertices;
};

struct hknpDecoratorShape : hknpShape
{
    hknpConvexShape* m_coreShape;
    unsigned int m_coreShapeSize;
};

struct hknpScaledConvexShapeBase : hknpDecoratorShape
{
    hkVector4f m_scale;
    hkVector4f m_translation;

protected:
    void init(hknpConvexShape const* childShape, hkVector4f const& scale, hknpShape::ScaleMode mode);
};

template <typename T>
struct hkSignal1
{
    void fire(T value);
};

struct hknpShapeUtil
{
    static void calcScalingParameters(hknpShapeType::Enum shapeType, hkcdVertex const* __restrict vertices,
        int vertexCount, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut,
        float* __restrict radiusInOut, hkVector4f* __restrict translationOut);
};

// src: PC_PDB_2019 0x1416e3400
void hknpScaledConvexShapeBase::init(hknpConvexShape const* childShape, hkVector4f const& scale, hknpShape::ScaleMode mode)
{
    this->m_coreShape = const_cast<hknpConvexShape*>(childShape);
    this->m_coreShapeSize = 0;

    this->m_flags = static_cast<unsigned short>(this->m_flags | (childShape->m_flags & 0x110));

    float* radiusInOut = &this->m_convexRadius;
    hkVector4f* scaleInOut = &this->m_scale;

    *scaleInOut = scale;
    *radiusInOut = childShape->m_convexRadius;

    hkcdVertex const* vertices = childShape->m_vertices.begin();
    int vertexCount = childShape->m_vertices.m_size;

    hknpShapeUtil::calcScalingParameters(childShape->getType(), vertices, vertexCount, mode, scaleInOut,
        radiusInOut, &this->m_translation);

    __m128 quad = scaleInOut->m_quad;
    __m128 broadcast = _mm_shuffle_ps(quad, quad, 0);
    __m128 equal = _mm_cmpeq_ps(broadcast, quad);
    int mask = _mm_movemask_ps(equal) & 7;
    unsigned int uniform = (mask == 7) ? 1u : 0u;
    this->m_scale.m_quad.m128_i32[3] = uniform | 0x3F000000u;

    if (this->getMutationSignals() != nullptr)
    {
        hkSignal1<unsigned char>* signals = static_cast<hkSignal1<unsigned char>*>(this->getMutationSignals());
        signals->fire(3);
    }
}
}   // namespace ns_hknpScaledConvexShapeBase_init

// @f4 0x1416e3510
namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_reset {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpScaledConvexShapeScaleAndTransformCollector_reset(Object* apArg1)
{
    apArg1->m58->vf2();
}
}   // namespace ns_hknpScaledConvexShapeScaleAndTransformCollector_reset

// @f4 0x1416e35a0
namespace ns_hknpScaledConvexShapeBase_setScale {
struct ItemHeader
{
    uint16_t count;
    uint16_t offset;

    const void* GetItems() const { return reinterpret_cast<const uint8_t*>(this) + offset; }
};

class ShapeData
{
public:
    virtual ~ShapeData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int GetType();

    void* unk08;
    uint32_t unk10;
    float radius;
    void* unk18;
    void* unk20;
    void* unk28;
    ItemHeader header;
};

struct Body;

void hknpShapeUtil_calcScalingParameters(int type, const void* data, uint32_t count, uint32_t mode, __m128* scale, float* radius, void* aabb);
void hkSignal1_unsigned_char_fire(Body* body, uint8_t flags);

class ScaledShape
{
public:
    virtual ~ScaledShape();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual Body* GetBody();

    void* unk08;
    uint32_t unk10;
    float radius;
    void* unk18;
    void* unk20;
    void* unk28;
    ShapeData* data;
    void* unk38;
    __m128 scale;
    void* unk50;
    void* unk58;

    void hknpScaledConvexShapeBase_setScale(const __m128& newScale, uint32_t mode);
};

static inline bool AllEqualXYZ(const __m128& v)
{
    __m128 x = _mm_shuffle_ps(v, v, 0);
    return (_mm_movemask_ps(_mm_cmpeq_ps(x, v)) & 7) == 7;
}

// Sets the shape's scale, recomputes its radius and bounds, and marks a uniform scale in the scale's w.
void ScaledShape::hknpScaledConvexShapeBase_setScale(const __m128& newScale, uint32_t mode)
{
    ShapeData* source = data;
    scale = newScale;
    radius = source->radius;
    __m128* scaleOut = &scale;
    float* radiusOut = &radius;
    uint32_t count = source->header.count;
    const void* items = source->header.GetItems();
    hknpShapeUtil_calcScalingParameters(source->GetType(), items, count, mode, scaleOut, radiusOut, &unk50);
    uint32_t uniform = AllEqualXYZ(scale) ? 1 : 0;
    reinterpret_cast<uint32_t*>(&scale)[3] = uniform | 0x3f000000;
    if (GetBody())
        hkSignal1_unsigned_char_fire(GetBody(), 3);
}
}   // namespace ns_hknpScaledConvexShapeBase_setScale
