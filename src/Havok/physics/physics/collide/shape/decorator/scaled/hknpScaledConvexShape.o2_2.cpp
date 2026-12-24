// Functions of Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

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

// @f4 0x1416df650
namespace ns_hknpScaledConvexShapeBase_getSupportVertices {
class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    int getSize() const
    {
        return m_size;
    }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
public:
    hkUint32 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkUint8 m_pad17;
    hkReal m_convexRadius;
    hkUint32 m_pad1c;
    hkUint64 m_userData;
    hkUint64 m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape;
    hkUint64 m_pad38;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    hkVector4f m_scale;
    hkVector4f m_translation;

    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
};

// src: PC_PDB_2019 0x1416df650
hkcdVertex const* hknpScaledConvexShapeBase::getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const
{
    const hknpConvexShape* child = static_cast<const hknpConvexShape*>(m_coreShape);
    const hkcdVertex* src = child->m_vertices.begin();
    int numVertices = child->m_vertices.getSize();
    hkcdVertex* __restrict dst = vertexBuffer;

    for (int i = 0; i < numVertices; ++i)
    {
        hkVector4f t = src[i];
        hkVector4f v = m_scale;
        v.mul(t);
        v.add(m_translation);
        dst[i].setXYZ_W(v, t);
    }
    return vertexBuffer;
}
}   // namespace ns_hknpScaledConvexShapeBase_getSupportVertices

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

// @f4 0x1416dfaf0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpScaledConvexShapeBase_getFaceVertices {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdVertex : public hkVector4f {};
class hknpShapeSignals;
struct hknpShapeType {
    enum Enum : int;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* const vertices) const;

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
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* const vertices) const;

private:
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfaf0
int hknpScaledConvexShapeBase::getFaceVertices(int index, hkVector4f& planeOut, hkcdVertex* const vertices) const
{
    const int numVertices = m_childShape->getFaceVertices(index, planeOut, vertices);
    hkVector4f plane = planeOut;
    for (int i = 0; i < numVertices; ++i) {
        hkcdVertex& vertex = vertices[i];
        hkVector4f scaled;
        scaled.setAddMul(m_translation, m_scale, vertex);
        vertex.setXYZ_W(scaled, vertex);
    }

    if (m_scale.getInt24W()) {
        hkVector4f scaledPlane;
        scaledPlane.setMul(m_scale.getComponent<0>(), plane);
        plane.setXYZ_W(plane, scaledPlane);
    } else {
        hkVector4f inverseScale;
        inverseScale.setReciprocal(m_scale);
        const hkSimdFloat32 distance = plane.getComponent<3>();
        plane.mul(inverseScale);
        const hkSimdFloat32 inverseLength = plane.lengthInverse<3, HK_ACC_MID, HK_SQRT_IGNORE>();
        plane.setXYZ_W(plane, distance);
        plane.mul(inverseLength);
    }
    const hkSimdFloat32 translatedDistance = plane.getComponent<3>() - m_translation.dot<3>(plane);
    plane.setXYZ_W(plane, translatedDistance);
    planeOut = plane;
    return numVertices;
}
}   // namespace ns_hknpScaledConvexShapeBase_getFaceVertices
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
