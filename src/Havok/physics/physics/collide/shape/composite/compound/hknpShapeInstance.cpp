// Functions of Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141659a30
namespace ns_hknpShapeInstance_setShape {
// src: PC_PDB_2019 0x141659a30
// void hknpShapeInstance::setShape(hknpShape const* shape) (Havok/Physics/.../Compound/hknpShapeInstance.cpp):
// takes a reference on the new shape, releases the old one, and keeps the value the shape reports (virtual slot 5)
// in the w lane of the transform's third column, encoded as a 24-bit int (| 0x3f000000).

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;   // slot 3

    void addReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hknpShape, reduced)
class hknpShape : public hkReferencedObject
{
public:
    // Reasoned: the per-instance value a compound shape keeps for this shape (virtual slot 5).
    virtual void calcSize() const;
    virtual int getInstanceValue() const;
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline hkRefPtr& operator=(T* p)
    {
        if (p)
            p->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = p;
        return *this;
    }

    T* m_pntr;
};

// src: Havok (hkVector4f, reduced)
struct hkVector4f
{
    void setInt24W(int value)
    {
        reinterpret_cast<int*>(m_quad)[3] = value | 0x3f000000;
    }

    float m_quad[4];
};

// src: Havok (hkTransformf, reduced)
struct hkTransformf
{
    hkVector4f& getColumn(int i) { return m_rotation[i]; }

    hkVector4f m_rotation[3];   // 00
    hkVector4f m_translation;   // 30
};

// src: PC_PDB_2019 (hknpShapeInstance)
struct hknpShapeInstance
{
    void setShape(const hknpShape* shape);

    hkTransformf m_transform;           // 00
    hkVector4f m_scale;                 // 40
    hkRefPtr<const hknpShape> m_shape;  // 50
};

void hknpShapeInstance::setShape(const hknpShape* shape)
{
    m_shape = shape;
    if (shape)
        m_transform.getColumn(2).setInt24W(shape->getInstanceValue());
    else
        m_transform.getColumn(2).setInt24W(0);
}
}   // namespace ns_hknpShapeInstance_setShape

// @f4 0x141659af0
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpShapeInstance_setTransform {
#define g_vectorfConstants g_vectorfConstants_2
struct hknpShapeInstance {
 hkTransformf m_transform;hkVector4f m_scale;void* m_shape;
 unsigned short m_shapeTag,m_destructionTag;unsigned char m_padding[30];
 void setTransform(hkTransformf const&);
};
// src: PC_PDB_2019 0x141659af0
void hknpShapeInstance::setTransform(hkTransformf const& transform){
 int flags=m_transform.getRotation().getColumn<0>().getInt24W();
 int metadata=m_transform.getRotation().getColumn<2>().getInt24W();
 int userData=m_transform.getTranslation().getInt24W();
 m_transform=transform;
 flags&=~6;
 if(!transform.getTranslation().equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) flags|=2;
 if(!transform.getRotation().isApproximatelyEqual(hkMatrix3f::getIdentity(),0.001f)) flags|=4;
 m_transform.getRotation().getColumn<0>().setInt24W(flags);
 m_transform.getRotation().getColumn<2>().setInt24W(metadata);
 m_transform.getTranslation().setInt24W(userData);
}
}   // namespace ns_hknpShapeInstance_setTransform
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141659bc0
namespace ns_hknpShapeInstance_setScale {
// src: PC_PDB_2019 0x141659bc0

extern "C" const __m128 g_vectorfConstants_3_m128_f32_0;

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void setXYZ_W(const hkVector4f& xyz, const hkVector4f& w) {
        __m128 unpck = _mm_unpackhi_ps(xyz.m_quad, w.m_quad);
        m_quad = _mm_shuffle_ps(xyz.m_quad, unpck, 0xc4);
    }

    __forceinline int getInt24W() const {
        return (reinterpret_cast<const unsigned int*>(this))[3] & 0xc0ffffff;
    }

    __forceinline void setInt24W(int value) {
        (reinterpret_cast<unsigned int*>(this))[3] = value | 0x3f000000;
    }
};

class hknpShape {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1,
    };
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    char pad[0x30];

    void setScale(const hkVector4f& scale, hknpShape::ScaleMode mode);
};

void hknpShapeInstance::setScale(const hkVector4f& scale, hknpShape::ScaleMode mode) {
    int flags = m_transform.m_rotation.m_col0.getInt24W();
    flags &= ~0x38;

    hkVector4f one;
    one.m_quad = g_vectorfConstants_3_m128_f32_0;

    __m128 cmp1 = _mm_cmpneq_ps(scale.m_quad, one.m_quad);
    if (_mm_movemask_ps(cmp1) & 7) {
        flags |= 8;
    }

    __m128 zero = _mm_setzero_ps();
    __m128 cmp2 = _mm_cmplt_ps(scale.m_quad, zero);
    int mask = _mm_movemask_ps(cmp2) & 7;

    switch (mask) {
    case 1:
    case 2:
    case 4:
    case 7:
        flags |= 0x10;
        break;
    }

    if (mode == hknpShape::SCALE_SURFACE) {
        flags |= 0x20;
    }

    m_scale.setXYZ_W(scale, one);
    m_transform.m_rotation.m_col0.setInt24W(flags);
}
}   // namespace ns_hknpShapeInstance_setScale

// @f4 0x141659c40
namespace ns_hknpShapeInstance_getFullTransform {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkTransformf {
    __m128 unknown000;
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
};

struct hknpShapeInstance {
    __m128 unknown000;
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void hknpShapeInstance_getFullTransform(const hknpShapeInstance* object, hkTransformf& transform)
{
    transform.unknown000 = _mm_mul_ps(_mm_shuffle_ps(object->unknown040, object->unknown040, 0), object->unknown000);
    transform.unknown010 = _mm_mul_ps(_mm_shuffle_ps(object->unknown040, object->unknown040, 0x55), object->unknown010);
    transform.unknown020 = _mm_mul_ps(_mm_shuffle_ps(object->unknown040, object->unknown040, 0xaa), object->unknown020);
    transform.unknown030 = object->unknown030;
}
}   // namespace ns_hknpShapeInstance_getFullTransform

// @f4 0x141659c80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShapeInstance_getFullTransformInverse {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    void getFullTransformInverse(hkTransformf& transformOut) const;
};
// src: PC_PDB_2019 0x141659c80
void hknpShapeInstance::getFullTransformInverse(hkTransformf& transformOut) const {
    hkVector4f inverseScale; inverseScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(m_scale);
    hkMatrix3f inverseRotation; inverseRotation._setTranspose(m_transform.getRotation());
    transformOut.getRotation().getColumn<0>().setMul(inverseScale, inverseRotation.getColumn<0>());
    transformOut.getRotation().getColumn<1>().setMul(inverseScale, inverseRotation.getColumn<1>());
    transformOut.getRotation().getColumn<2>().setMul(inverseScale, inverseRotation.getColumn<2>());
    hkVector4f translation; translation._setRotatedDir(transformOut.getRotation(), m_transform.getTranslation());
    transformOut.getTranslation().setNeg<3>(translation);
}

}   // namespace ns_hknpShapeInstance_getFullTransformInverse
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141659d20
namespace ns_hknpShapeInstance_calculateAabb {
struct hknpShapeType
{
    enum Enum : int;
};

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;
class hknpShapeSignals;
class hknpConvexShape;

template <class T>
class hkRelArray
{
public:
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
    hkUint16 getSize() const { return m_size; }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
public:
    enum ScaleMode : int;
    enum DispatchType { DISPATCH_CONVEX = 1 };
    enum FlagsEnum { IS_CONVEX = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;

    hkReal getConvexRadius() const { return m_convexRadius; }
    DispatchType getDispatchType() const { return m_dispatchType; }
    const hkFlags<FlagsEnum, hkUint16>& getFlags() const { return m_flags; }

private:
    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<DispatchType, hkUint8> m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_remainingShapeState[8];
};

class hknpConvexShape : public hknpShape
{
public:
    const hkcdVertex* getVertices() const { return m_vertices.begin(); }
    hkUint16 getVertexCount() const { return m_vertices.getSize(); }

private:
    hkRelArray<hkcdVertex> m_vertices;
};

struct hknpShapeUtil
{
    static void calcScalingParameters(hknpShapeType::Enum type, const hkcdVertex* __restrict vertices, int vertexCount,
                                      hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scale,
                                      hkReal* __restrict convexRadius, hkVector4f* __restrict offset);
};

struct hknpShapeInstance
{
    void calculateAabb(hkAabb& aabb) const;

private:
    enum Flags { HAS_SCALE = 8 };

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
};

// src: PC_PDB_2019 0x141659d20
void hknpShapeInstance::calculateAabb(hkAabb& aabb) const
{
    const hkUint32 flags = m_transform.getColumn<0>().getQuad().m128_u32[3];
    hkReal convexRadius = m_shape->getConvexRadius();
    hkVector4f scale = m_scale;
    hkTransformf transform;
    transform.setTranslation(m_transform.getTranslation());

    if ((flags & HAS_SCALE) && m_shape->getDispatchType() == hknpShape::DISPATCH_CONVEX)
    {
        const hknpConvexShape* convexShape = m_shape->getFlags().get(hknpShape::IS_CONVEX)
                                                ? static_cast<const hknpConvexShape*>(m_shape)
                                                : 0;
        const hknpShape::ScaleMode scaleMode = static_cast<hknpShape::ScaleMode>(~(flags >> 5) & 1);
        hkVector4f translationOffset;
        hknpShapeUtil::calcScalingParameters(convexShape->getType(), convexShape->getVertices(),
                                             convexShape->getVertexCount(), scaleMode, &scale, &convexRadius,
                                             &translationOffset);
        translationOffset.setRotatedDir(m_transform.getRotation(), translationOffset);
        transform.getTranslation().add(translationOffset);
    }

    transform.getColumn(0).setMul(scale.getComponent<0>(), m_transform.getColumn<0>());
    transform.getColumn(1).setMul(scale.getComponent<1>(), m_transform.getColumn<1>());
    transform.getColumn(2).setMul(scale.getComponent<2>(), m_transform.getColumn<2>());
    m_shape->calcAabb(transform, aabb);
    convexRadius -= m_shape->getConvexRadius();
    aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
}
}   // namespace ns_hknpShapeInstance_calculateAabb

// @f4 0x141659ea0
namespace ns_hkRefPtr_hknpShape_operator_assign_hknpShapeInstance {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141659ea0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpShape_operator_assign_hknpShapeInstance
