// Functions of Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <atomic>
#include <windows.h>
#include <string.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141659f80
namespace ns_hknpCompoundShapeCinfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object* hknpCompoundShapeCinfo_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace ns_hknpCompoundShapeCinfo_ctor

// @f4 0x141659fa0
namespace ns_hknpCompoundShapeCinfo_ctor_hknpShapeInstance {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object* hknpCompoundShapeCinfo_ctor_hknpShapeInstance(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->mc = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m18 = apArg4;
    return apArg1;
}
}   // namespace ns_hknpCompoundShapeCinfo_ctor_hknpShapeInstance

// @f4 0x141659fd0
namespace ns_hknpCompoundShape_setInstanceEnabled {
typedef uint64_t vfunc_t(...);

void hkSignal1_unsigned_char_fire(uint8_t *, uint8_t);

void hknpCompoundShape_setInstanceEnabled(uint8_t *self,short a2,uint8_t a3)
{
    char v1;
    struct { uint8_t v; } w_v2;
    uint32_t v3;
    int64_t v4;

    v4 = (int64_t)a2 * 0x80 + *(int64_t *)(self + 0x60);
    v3 = *(uint32_t *)(v4 + 0xc);
    if (((uint8_t)(v3 >> 6) & 1) != a3) {
        if (a3 != 0) {
            v3 = v3 & 0xc0ffffff | 0x40;
        }
        else {
            v3 = v3 & 0xc0ffffbf;
        }
        *(uint32_t *)(v4 + 0xc) = v3 | 0x3f000000;
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0xf0)))(self));
        w_v2.v = '\x02';
        if (v1 != '\0') {
            w_v2.v = '\x03';
        }
        hkSignal1_unsigned_char_fire((uint8_t *)(self + 0xa8),w_v2.v);
    }
    return;
}
}   // namespace ns_hknpCompoundShape_setInstanceEnabled

// @f4 0x14165a050
namespace ns_hknpCompoundShape_setInstanceShapeTag {
// src: PC_PDB_2019 0x14165a050

struct hknpShapeInstanceIdDiscriminant
{
};

template <typename T, int MAXIMUM, typename DISCRIMINANT>
struct hkHandle
{
    T m_value;
};

struct hkVector4
{
    float m_quad[4];
};

struct hkAabb
{
    hkVector4 m_min;
    hkVector4 m_max;
};

struct hkBool
{
    char m_value;
};

template <typename T>
class hkSignal1
{
public:
    void fire(T value);

    void* m_slots;
    int m_size;
    int m_capacity;
};

class hknpShapeInstance
{
public:
    unsigned char m_padding0[88];
    unsigned short m_shapeTag;
    unsigned char m_padding1[38];
};

struct hkFreeListArray
{
    hknpShapeInstance* m_data;
    int m_size;
    int m_capacityAllocated;
    long long m_freeList[2];
};

class hknpCompositeShape
{
public:
    unsigned char m_compositeShapeData[96];
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    void setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag);

    hkFreeListArray m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hkSignal1<unsigned char> m_mutationSignals;
};

void hknpCompoundShape::setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag)
{
    hknpShapeInstance& instance = m_instances.m_data[instanceId.m_value];
    if (instance.m_shapeTag != tag)
    {
        instance.m_shapeTag = tag;
        m_mutationSignals.fire(4);
    }
}
}   // namespace ns_hknpCompoundShape_setInstanceShapeTag

// @f4 0x14165a300
namespace ns_hknpCompoundShape_postFinish {
struct Object;

struct Object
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
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void hknpCompoundShape_postFinish(Object* apArg1)
{
    apArg1->vf30();
}
}   // namespace ns_hknpCompoundShape_postFinish

// @f4 0x14165a310
namespace ns_hknpCompoundShape_calcAabb {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void hkAabbUtil_calcAabb_hkTransformf(void*, void*);

void hknpCompoundShape_calcAabb(Object* apArg1, void* apArg2)
{
    hkAabbUtil_calcAabb_hkTransformf(apArg2, &apArg1->m80);
}
}   // namespace ns_hknpCompoundShape_calcAabb

// @f4 0x14165a330
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompoundShape_getLeafShapes {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
struct hknpShapeCollector;
// The constructor clears two pointer-sized slots. The destructor calls hkSignal::destroy
// for each slot, and the deleting destructor frees a 16-byte object.
class hknpShapeSignals
{
public:
    hknpShapeSignals();
    ~hknpShapeSignals();
private:
    void* m_slotHeads[2];
};
struct hknpShapeKeyMask;
struct hknpCdBody;
class hknpShapeProperties;
class hkcdVertex;
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};
struct hknpShapeType
{
    enum Enum : int;
};
struct hkcdGsk
{
    struct Cache;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES
    };
    enum DispatchType
    {
        DISPATCH_CONVEX = 1,
        DISPATCH_COMPOSITE = 2
    };
    enum Flags
    {
        IS_CONVEX_SHAPE = 1
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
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
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool,
        unsigned int, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hknpShapeProperties> m_properties;
};
class hknpCompositeShape : public hknpShape
{
    hkPointerMap<unsigned int, unsigned char> m_edgeWeldingMap;
    hkArray<unsigned char, hkContainerHeapAllocator> m_edgeWeldingInfo;
    hkArray<unsigned int, hkContainerHeapAllocator> m_shapeTagTable;
    unsigned int m_shapeTagCodecInfo;
};
struct hknpShapeInstance
{
    enum Flags
    {
        HAS_TRANSLATION = 2,
        HAS_ROTATION = 4,
        SCALE_SURFACE = 32
    };
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    hkAabb m_aabb;
};
template <typename T, typename Handle, int BlockSize, typename FreeListOps>
class hkFreeListArray
{
public:
    const T& operator[](Handle handle) const
    {
        return m_elements[handle.value()];
    }
private:
    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
    int m_peakIndex;
};
struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape
{
public:
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
class hknpConvexShape : public hknpShape
{
};
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    hknpScaledConvexShapeBase(const hknpConvexShape*, const hkVector4f&, hknpShape::ScaleMode) throw();
    virtual ~hknpScaledConvexShapeBase();
};
class hknpTriangleShape;
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
struct hknpShapeKeyPath
{
    void appendSubKey(unsigned int instanceIndex, int numSubKeyBits)
    {
        // The mask keeps the high bits of the path. The new suffix ends in all ones.
        // Q14: Saving both fields before composing the child keeps the width loads in order.
        const unsigned int oldKey = m_key;
        const int oldLen = m_numBits;
        const unsigned char shift = static_cast<unsigned char>(sizeof(unsigned int) * 8 - (numSubKeyBits + oldLen));
        const unsigned int child = ((instanceIndex + 1) << shift) - 1;
        m_key = (oldKey & hknpShapeKeyPath_usedBitsMaskTable[oldLen]) | child;
        m_numBits = numSubKeyBits + oldLen;
    }
    unsigned int m_key;
    int m_numBits;
};
struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    const hknpShape* m_shape;
};
template <typename T, int Capacity>
class hkFixedInplaceArray
{
public:
    T& expandOne()
    {
        return m_elements[m_size++];
    }
private:
    T m_elements[Capacity];
    int m_size;
};
struct hknpShapeCollector
{
    enum Flags
    {
        TRANSFORM_IS_IDENTITY = 1,
        TRANSFORM_MODIFIED = 2,
        ROTATION_IS_IDENTITY = 4,
        COLLECTOR_HAS_BEEN_RESET = 8
    };
    __forceinline void transformBy(const hkTransformf& transform)
    {
        const unsigned int flags = m_flags;
        if (flags & TRANSFORM_IS_IDENTITY)
        {
            m_transformOut = transform;
        }
        else if (flags & ROTATION_IS_IDENTITY)
        {
            m_transformOut.setRotation(transform.getRotation());
            m_transformOut.getTranslation().add(transform.getTranslation());
        }
        else
        {
            hkTransformf instanceToWorld;
            hkVector4Util::rotatePoints(m_transformOut.getRotation(),
                &transform.getColumn<0>(), 4, &instanceToWorld.getColumn(0));
            instanceToWorld.getTranslation().add(m_transformOut.getTranslation());
            m_transformOut = instanceToWorld;
        }
    }
    __forceinline void translateBy(const hkVector4f& translation)
    {
        if (m_flags & ROTATION_IS_IDENTITY)
        {
            m_transformOut.getTranslation().add(translation);
        }
        else
        {
            hkVector4f rotated;
            rotated._setRotatedDir(m_transformOut.getRotation(), translation);
            m_transformOut.getTranslation().add(rotated);
        }
    }
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};
// src: PC_PDB_2019 0x14165a330
int hknpCompoundShape::getLeafShapes(
    const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
    unsigned int subKeys[10];
    // Q14: The width is promoted to int before the size_t shift calculation.
    const int keyWidth = m_numShapeKeyBits;
    const size_t instanceKeyShift = static_cast<size_t>(sizeof(unsigned int) * 8 - keyWidth);
    const unsigned int index = keys[0] >> instanceKeyShift;
    const hknpShapeInstanceId instanceId(static_cast<short>(index));
    const hknpShapeInstance* instance = &m_instances[instanceId];
    const int flags = instance->m_transform.getColumn<0>().getInt24W();
    const hknpShape* shape = instance->m_shape;
    unsigned char* const shapeBuffer = collector->m_shapeBuffer;
    bool transformed = true;
    unsigned int transformFlags;
    if (flags & hknpShapeInstance::HAS_ROTATION)
    {
        hkTransformf instanceToCompound;
        instanceToCompound.setRotation(instance->m_transform.getRotation());
        instanceToCompound.getTranslation().setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        collector->transformBy(instanceToCompound);
        transformFlags = collector->m_flags & ~(hknpShapeCollector::TRANSFORM_IS_IDENTITY | hknpShapeCollector::ROTATION_IS_IDENTITY);
    }
    else if (flags & hknpShapeInstance::HAS_TRANSLATION)
    {
        hkVector4f translation;
        translation.setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        collector->translateBy(translation);
        transformFlags = collector->m_flags & ~hknpShapeCollector::TRANSFORM_IS_IDENTITY;
    }
    else
    {
        transformed = false;
    }
    if (transformed)
    {
        collector->m_flags = transformFlags | hknpShapeCollector::TRANSFORM_MODIFIED;
    }
    hkVector4f scale;
    scale.setMul(instance->m_scale, collector->m_scaleOut);
    collector->m_parentShape = this;
    collector->m_scaleOut = scale;
    if (shape->m_dispatchType == hknpShape::DISPATCH_COMPOSITE)
    {
        int numSubKeys = 1;
        hknpShapeKeyPath& path = collector->m_parentShapeKeyPath;
        path.appendSubKey(static_cast<unsigned int>(instanceId.value()), m_numShapeKeyBits);
        hkFixedInplaceArray<hknpShapeTagPathEntry, 8>& tagPath = collector->m_shapeTagPath;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        hknpShapeTagPathEntry& entry = tagPath.expandOne();
        const size_t numShapeKeyBits = m_numShapeKeyBits;
        entry.m_shapeTag = instance->m_shapeTag;
        entry.m_shapeKey = path.m_key;
        const unsigned int firstSubKey = keys[0] << numShapeKeyBits;
        entry.m_parentShape = this;
        entry.m_shape = shape;
        subKeys[0] = firstSubKey;
        const int maxKeys = hkMath::min2(numKeys, 10);
        for (int i = numSubKeys; i < maxKeys; ++i)
        {
            const unsigned int key = keys[i];
            if (hknpShapeInstanceId(key >> (static_cast<size_t>(32) - numShapeKeyBits)) != instanceId)
            {
                break;
            }
            subKeys[numSubKeys++] = key << static_cast<unsigned int>(numShapeKeyBits);
        }
        return shape->getLeafShapes(subKeys, numSubKeys, collector);
    }
    if (!collector->m_scaleOut.equal(hkVector4f::getConstant<HK_QUADREAL_1>())
            .allAreSet<hkVector4ComparisonMask::MASK_XYZ>() &&
        shape->m_dispatchType == hknpShape::DISPATCH_CONVEX)
    {
        const hknpShape::ScaleMode scaleMode = (flags & hknpShapeInstance::SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
        collector->m_shapeOut = reinterpret_cast<hknpScaledConvexShapeBase*>(shapeBuffer);
        // Q14: Initialize the optional convex view before the placement constructor.
        const hknpConvexShape* convex = 0;
        if (shape->m_flags & hknpShape::IS_CONVEX_SHAPE)
            convex = static_cast<const hknpConvexShape*>(shape);
        hknpScaledConvexShapeBase* scaled = new (shapeBuffer)
            hknpScaledConvexShapeBase(convex, collector->m_scaleOut, scaleMode);
        scaled->setMemorySizeAndFlags(0);
        collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    }
    else
    {
        collector->m_shapeOut = shape;
    }
    collector->m_shapeTags[0] = instance->m_shapeTag;
    collector->m_flags &= ~hknpShapeCollector::COLLECTOR_HAS_BEEN_RESET;
    return 1;
}
static_assert(sizeof(hknpCompoundShape) == 192, "compound size");
static_assert(sizeof(hknpShapeCollector) == 3152, "collector size");
static_assert(sizeof(hknpShapeSignals) == 0x10, "mutation signals");
static_assert(offsetof(hknpCompoundShape, m_aabb) == 0x80, "compound bounds");
static_assert(offsetof(hknpCompoundShape, m_isMutable) == 0xa0, "mutable");
static_assert(offsetof(hknpCompoundShape, m_mutationSignals) == 0xa8, "signals");
static_assert(offsetof(hknpShapeCollector, m_debugNumShapesStored) == 0xc40, "stored count");
static_assert(offsetof(hknpShape, m_dispatchType)==0x13, "dispatch");
static_assert(offsetof(hknpShape, m_numShapeKeyBits)==0x12, "key width");
static_assert(offsetof(hknpCompoundShape, m_instances)==0x60, "instances");
static_assert(sizeof(hknpShapeInstance)==0x80, "instance stride");
static_assert(offsetof(hknpShapeInstance, m_scale)==0x40, "instance scale");
static_assert(offsetof(hknpShapeInstance, m_shape)==0x50, "instance shape");
static_assert(offsetof(hknpShapeInstance, m_shapeTag)==0x58, "instance tag");
static_assert(offsetof(hknpShapeCollector, m_scaleOut)==0x40, "scale");
static_assert(offsetof(hknpShapeCollector, m_flags)==0x50, "collector flags");
static_assert(offsetof(hknpShapeCollector, m_shapeOut)==0x58, "leaf");
static_assert(offsetof(hknpShapeCollector, m_parentShape)==0x70, "parent");
static_assert(offsetof(hknpShapeCollector, m_parentShapeKeyPath)==0x78, "key path");
static_assert(offsetof(hknpShapeCollector, m_shapeTagPath)==0x80, "tag path");
static_assert(offsetof(hknpShapeCollector, m_shapeTags)==0x410, "shape tags");
static_assert(offsetof(hknpShapeCollector, m_shapeBuffer)==0x440, "shape buffer");
static_assert(sizeof(hknpShapeTagPathEntry)==0x20, "tag stride");
}   // namespace ns_hknpCompoundShape_getLeafShapes
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14165a6c0
namespace ns_hknpCompoundShape_getMutationSignals {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
};


void* hknpCompoundShape_getMutationSignals(Object* apArg1)
{
    if (apArg1->ma0 != 0)
    {
        return &apArg1->ma8;
    }
    return 0;
}
}   // namespace ns_hknpCompoundShape_getMutationSignals

// @f4 0x14165a6e0
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCompoundShape_getShapeKeys {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};

struct hknpShapeKeyMask : hkBaseObject {
    virtual void setShapeKeyEnabled(unsigned, bool);
    virtual bool commitChanges();
    virtual bool isShapeKeyEnabled(unsigned) const;
    virtual int calcSize() const;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {
    virtual unsigned isInstanceEnabled(hknpShapeInstanceId) const;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag, m_destructionTag;
    unsigned char m_padding[30];
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    void append(unsigned key, int bits) {
        unsigned suffix = ((key + 1) << (hkUlong(32) - (m_size + bits))) - 1;
        m_key = (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | suffix;
        m_size += bits;
    }
};
struct hknpShape::GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
};
class hknpCompoundShape : public hknpCompositeShape {
    struct Instances {
        hkArray<hknpShapeInstance> m_elements;
        int m_firstFree;
        int getSize() const { return m_elements.getSize(); }
        const hknpShapeInstance &operator[](short id) const { return m_elements[id]; }
    } m_instances;
public:
    virtual int getShapeKeys(unsigned *, int, unsigned, const GetShapeKeysConfig &) const;
};

// src: 0x14165a6e0 compound shape virtual method symbol
int hknpCompoundShape::getShapeKeys(unsigned *keys, int maxKeys, unsigned previousKey,
                                    const GetShapeKeysConfig &config) const {
    GetShapeKeysConfig child = config;
    int numKeys = 0;
    int i;
    if (previousKey == ~0u) {
        i = 0;
    } else {
        i = previousKey >> (hkUlong(32) - m_numShapeKeyBits);
        previousKey <<= m_numShapeKeyBits;
    }
    const int count = m_instances.getSize();
    for (; i < count; ++i, previousKey = ~0u) {
        hknpShapeInstanceId id(i);
        if (m_instances[id.m_value].m_padding[4])
            continue;
        const hknpShapeInstance &instance = m_instances[id.m_value];
        if (!(instance.m_transform.getColumn<0>().getInt16W() & 64))
            continue;
        if (config.m_mask && !static_cast<const hknpCompoundShapeKeyMask *>(config.m_mask)->isInstanceEnabled(id))
            continue;
        child.m_parentShapeKeyPath = config.m_parentShapeKeyPath;
        child.m_parentShapeKeyPath.append(i, m_numShapeKeyBits);
        child.m_mask = 0;
        numKeys += instance.m_shape->getShapeKeys(keys + numKeys, maxKeys - numKeys, previousKey, child);
        if (numKeys == maxKeys)
            return maxKeys;
    }
    return numKeys;
}
}   // namespace ns_hknpCompoundShape_getShapeKeys
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ae70
namespace ns_hknpCompoundShape_checkConsistency {
// src: PC_PDB_2019 (hknpCompoundShape), 192 bytes
class hknpCompoundShape {
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x14165ae70
void hknpCompoundShape::checkConsistency() const
{
}
}   // namespace ns_hknpCompoundShape_checkConsistency

// @f4 0x14165ae80
namespace ns_hknpCompoundShape_getClassType {
extern unsigned char hknpCompoundShapeClass[];

void* hknpCompoundShape_getClassType()
{
    return hknpCompoundShapeClass;
}
}   // namespace ns_hknpCompoundShape_getClassType

// @f4 0x14165b090
namespace ns_hknpCompoundShape_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    unsigned char m_padding08_10[0x10 - 0x08];
    unsigned short m_flags;
    unsigned char m_padding12_60[0x60 - 0x12];
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpCompositeShape();
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 4;
}

struct hknpShapeSignals
{
    void* m_a;
    void* m_b;

    hknpShapeSignals()
        : m_a(nullptr)
        , m_b(nullptr)
    {
    }
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hknpCompoundShape(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding60_A8[0xa8 - 0x60];
    hknpShapeSignals m_mutationSignals;
};

// src: PC_PDB_2019 0x14165b090
hknpCompoundShape::hknpCompoundShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
}
}   // namespace ns_hknpCompoundShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x14165b0e0
namespace ns_hknpCompoundShape_selectLevelOfDetail {
struct hkSimdFloat32
{
    __m128 m_real;
};

struct hknpSolverInfo
{
    char pad00[0x70];
    hkSimdFloat32 m_linearTimToDistance;
};

struct hknpShapeHeader
{
    char pad00[0x76];
    uint16_t m_value;
};

struct hknpCdBody
{
    const hknpShapeHeader* m_shape;
};

extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0;

class hknpCompoundShape
{
public:
    virtual int selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const;
};

// src: PC_PDB_2019 0x14165b0e0
int hknpCompoundShape::selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const
{
    hkSimdFloat32 factor;
    factor.m_real = _mm_setzero_ps();

    hkSimdFloat32 threshold;
    threshold.m_real = _mm_load_ss((const float*)&(const float&)0.3f);
    threshold.m_real = _mm_shuffle_ps(threshold.m_real, threshold.m_real, 0);

    hkSimdFloat32 comparison;
    comparison.m_real = _mm_load_ss((const float*)&(const float&)0.3f);
    comparison.m_real = _mm_shuffle_ps(comparison.m_real, comparison.m_real, 0);

    factor.m_real = _mm_cvtsi32_ss(factor.m_real, (int)partner.m_shape->m_value);
    factor.m_real = _mm_shuffle_ps(factor.m_real, factor.m_real, 0);
    factor.m_real = _mm_mul_ps(factor.m_real, si.m_linearTimToDistance.m_real);
    factor.m_real = _mm_mul_ps(factor.m_real, threshold.m_real);

    if (previousLevelOfDetail == 1)
        comparison.m_real = _mm_mul_ps(comparison.m_real, g_vectorfConstants_18_m128_f32_0.m_real);

    return _mm_ucomilt_ss(comparison.m_real, factor.m_real) != 0;
}
}   // namespace ns_hknpCompoundShape_selectLevelOfDetail

// @f4 0x14165b2b0
namespace ns_hkAllocateStack_hkMassElement {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    void* allocateStack(int numBytes)
    {
        int bytes = (numBytes + 127) & ~127;
        char* p = cur;
        char* next = p + bytes;
        if (bytes > slabSize || next > end)
            return allocateFromNewSlab(bytes);
        cur = next;
        return p;
    }

protected:
    void* allocateFromNewSlab(int size);

    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

struct hkMassElement
{
    char data[144];
};

template <typename T>
T* hkAllocateStack(int n, const char* what);

// src: PC_PDB_2019 0x14165b2b0
template <>
hkMassElement* hkAllocateStack<hkMassElement>(int n, const char* what)
{
    hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (hkMassElement*)a->allocateStack(n * (int)sizeof(hkMassElement));
}
}   // namespace ns_hkAllocateStack_hkMassElement

// @f4 0x14165b300
namespace ns_hkDeallocateStack_hkMassElement {
struct hkLifoAllocator;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);

struct hkLifoAllocator {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput { char d[144]; };

// src: PC_PDB_2019 0x14165b300
void hkDeallocateStack_hkMassElement(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 144 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace ns_hkDeallocateStack_hkMassElement

// @f4 0x14165b530
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpShapeInstance_ctor_hknpCompoundShape {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
class hknpShape : public hkReferencedObject {
};

// A shape placed with a transform and a scale.  src: PC_PDB_2019 (class name, field names and types of 0x14165b530)
class hknpShapeInstance {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x14165b530
    hknpShapeInstance(const hknpShapeInstance& other);

    hkTransformf m_transform;             // +00
    hkVector4f m_scale;                   // +40
    hkRefPtr<const hknpShape> m_shape;    // +50
    unsigned short m_shapeTag;            // +58
    unsigned short m_destructionTag;      // +5A
    unsigned char m_padding[30];          // +5C
};

// src: PC_PDB_2019 0x14165b530
hknpShapeInstance::hknpShapeInstance(const hknpShapeInstance& other) :
    m_transform(other.m_transform), m_scale(other.m_scale), m_shape(other.m_shape), m_shapeTag(other.m_shapeTag),
    m_destructionTag(other.m_destructionTag)
{
    memcpy(m_padding, other.m_padding, sizeof(m_padding));
}
}   // namespace ns_hknpShapeInstance_ctor_hknpCompoundShape
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165b5e0
namespace ns_hknpShapeSignals_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* hknpShapeSignals_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hknpShapeSignals_ctor

// @f4 0x14165b5f0
namespace ns_hkArray_dtor_hknpShapeInstance {
// src: PC_PDB_2019 0x140060630 (twin 0x14165b5f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpShapeInstance

// @f4 0x14165b660
namespace ns_hkFreeListArray_dtor_hknpShapeInstance {
struct HkAllocator
{
    void** m_vtbl;
};

extern HkAllocator hkContainerHeapAllocator_s_alloc;

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void Release();
    uint32_t m_memSizeAndRefCount;
};

struct hkFreeListArray
{
    uint8_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    int m_firstFree;
};

static inline void HkRemoveReference(hkReferencedObject* object)
{
    if (((object->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&object->m_memSizeAndRefCount;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            uint32_t oldBits = (uint32_t)oldValue;
            uint32_t newBits = (oldBits & 0xffff0000) | (((oldBits - 1) & 0xffff));
            newValue = (long)newBits;
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            object->Release();
        }
    }
}

// src: PC_PDB_2019 0x14165b660
void hkFreeListArray_dtor_hknpShapeInstance(hkFreeListArray* array)
{
    int index = 0;
    if (array->m_size > 0)
    {
        uint64_t offset = 0;
        do
        {
            uint8_t* element = array->m_data + offset;
            if (element[0x60] == 0)
            {
                hkReferencedObject* object = *(hkReferencedObject**)(element + 0x50);
                if (object != 0)
                {
                    HkRemoveReference(object);
                }
                *(void**)(element + 0x50) = 0;
            }
            ++index;
            offset += 0x80;
        } while (index < array->m_size);
    }
    array->m_size = 0;
    uint32_t& capacity = array->m_capacityAndFlags;
    if ((int)capacity >= 0)
    {
        uint32_t byteCount = (capacity & 0x3fffffffu) * 128u;
        void** vtbl = hkContainerHeapAllocator_s_alloc.m_vtbl;
        ((void (__fastcall*)(HkAllocator*, void*, uint32_t))vtbl[4])(
            &hkContainerHeapAllocator_s_alloc, array->m_data, byteCount);
    }
    (&array->m_capacityAndFlags)[0] = 0x80000000;
    array->m_data = 0;
}
}   // namespace ns_hkFreeListArray_dtor_hknpShapeInstance

// @f4 0x14165b840
namespace ns_hknpShapeSignals_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkSignal_destroy(void*);

void hknpShapeSignals_dtor(Object* apArg1)
{
    hkSignal_destroy(&apArg1->m8);
    hkSignal_destroy(apArg1);
}
}   // namespace ns_hknpShapeSignals_dtor

// @f4 0x14165b870
namespace ns_hknpCompoundShape_operator_delete {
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

void hknpCompoundShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpCompoundShape_operator_delete

// @f4 0x14165b8e0
namespace ns_hknpCompoundShape_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14165b8e0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);              // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);   // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

struct hknpShapeInstance;
struct hkAabb { float m_min[4]; float m_max[4]; };
struct hknpShapeSignals { void* m_slots[3]; };

// src: PC_PDB_2019 (hknpCompoundShape: hknpCompositeShape plus the instance array, bounds,
// a mutability flag and the mutation signals; 192 bytes)
class hknpCompoundShape;

// Releases a shape the way the deleting destructor does: tear the object down, then give its
// memory back to the heap allocator of the threading router.
void* hknpCompoundShape_scalar_deleting_dtor(hknpCompoundShape* self, unsigned int flags);

class hknpCompoundShape
{
    friend void* hknpCompoundShape_scalar_deleting_dtor(hknpCompoundShape* self, unsigned int flags);

public:
    // The reference count and, above it, the size the object was allocated with.
    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a

protected:
    virtual ~hknpCompoundShape();

    char m_baseTail[0x54];
    hknpShapeInstance* m_instances[4];   // +0x60
    hkAabb m_aabb;                       // +0x80
    bool m_isMutable;                    // +0xa0
    char m_mutablePad[7];
    hknpShapeSignals m_mutationSignals;  // +0xa8
};

void* hknpCompoundShape_scalar_deleting_dtor(hknpCompoundShape* self, unsigned int flags)
{
    self->hknpCompoundShape::~hknpCompoundShape();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hknpCompoundShape);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hknpCompoundShape_scalar_deleting_dtor

// @f4 0x14165b940
namespace ns_hkFreeListArray_clear_hknpShapeInstance_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_8_hkTrait {
// src: PC_PDB_2019 0x14165b940
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct ShapeEntry
{
	char m_pad0[0x50];
	hkReferencedObject* m_pShape;
	char m_pad1[8];
	bool m_bOwnedShape;
	char m_pad2[0x1f];
};

class ShapeList
{
public:
	ShapeEntry* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clear();
};

// src: PC_PDB_2019 0x14165b940
void ShapeList::_clear()
{
	for (int i = 0; i < m_size; ++i)
	{
		ShapeEntry& entry = m_data[i];
		if (!entry.m_bOwnedShape)
		{
			if (entry.m_pShape != 0)
				entry.m_pShape->removeReference();
			entry.m_pShape = 0;
		}
	}
	m_size = 0;
}
}   // namespace ns_hkFreeListArray_clear_hknpShapeInstance_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_8_hkTrait

// @f4 0x14165ba00
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_clearAndDeallocate {
// src: PC_PDB_2019 0x0x
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem
{
	char m_pad[128];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_clearAndDeallocate

// @f4 0x14165ba60
namespace ns_hkSignal1_unsigned_char_fire_hknpCompoundShape {
class hkSlot {
public:
    enum { FLAGS_MASK = 3 };
    virtual ~hkSlot();
    virtual void v1();
    bool hasFlags() const { return (*reinterpret_cast<const uint8_t*>(&m_next) & FLAGS_MASK) != 0; }
    uintptr_t m_next;   // 08: next slot | flags
};

template <typename P0>
class hkSlot1 : public hkSlot {
public:
    virtual void call(P0 p0) = 0;   // 10 (vslot 2)
};

class hkSignal {
public:
    enum { FIRING = 1, DIRTY = 2, FLAGS_MASK = 3 };
    uintptr_t m_slots;   // slot list | flags
};

template <typename P0>
class hkSignal1 : public hkSignal {
public:
    void _fire(P0 p0);
};

// src: PC_PDB_2019 0x14165ba60
template <>
void hkSignal1<unsigned char>::_fire(unsigned char p0) {
    m_slots &= ~static_cast<uintptr_t>(DIRTY);
    m_slots |= FIRING;
    uintptr_t* prevLink = &m_slots;
    hkSlot1<unsigned char>* slot = reinterpret_cast<hkSlot1<unsigned char>*>(m_slots & ~static_cast<uintptr_t>(FLAGS_MASK));
    while (slot) {
        hkSlot1<unsigned char>* next = reinterpret_cast<hkSlot1<unsigned char>*>(slot->m_next & ~static_cast<uintptr_t>(hkSlot::FLAGS_MASK));
        if (slot->hasFlags()) {
            delete slot;
            *prevLink = (*prevLink & FLAGS_MASK) | reinterpret_cast<uintptr_t>(next);
        } else {
            slot->call(p0);
            if (slot->hasFlags()) {
                delete slot;
                *prevLink = (*prevLink & FLAGS_MASK) | reinterpret_cast<uintptr_t>(next);
            } else {
                prevLink = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~static_cast<uintptr_t>(FLAGS_MASK);
}
}   // namespace ns_hkSignal1_unsigned_char_fire_hknpCompoundShape

// @f4 0x14165bb30
namespace ns_hkSignal0_fire_hknpCompoundShape {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal0_fire_hknpCompoundShape(uint64_t* head)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal0_fire_hknpCompoundShape

// @f4 0x14165bc00
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_reserveExactly {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_reserveExactly(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_reserveExactly

// @f4 0x14165bc50
namespace ns_hkFreeListArray_allocate_hknpCompoundShape {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    int32_t nextFree;
};

struct Pool
{
    Node* nodes;
    uint64_t unk08;
    int32_t freeHead;
};

void hkFreeListArray_grow_hknpShapeInstance(Pool* pool, int32_t size);
void hknpShapeInstance_ctor_hknpCompoundShape(Node* node, void* arg);

uint16_t* hkFreeListArray_allocate_hknpShapeInstance(Pool* pool, uint16_t* outIndex, void* arg)
{
    if (pool->freeHead < 0)
        hkFreeListArray_grow_hknpShapeInstance(pool, 8);

    int32_t index = pool->freeHead;
    Node* node = (Node*)((char*)pool->nodes + ((int64_t)(int16_t)index << 7));
    pool->freeHead = node->nextFree;
    hknpShapeInstance_ctor_hknpCompoundShape(node, arg);
    *outIndex = (uint16_t)index;
    return outIndex;
}
}   // namespace ns_hkFreeListArray_allocate_hknpCompoundShape

// @f4 0x14165bcc0
namespace ns_hkGeometry_appendGeometry_hkTransformf {
struct hkGeometry
{
    hkResult appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform);
    hkResult appendGeometry(const hkGeometry& geometry, const hkTransformf& transform);
};
// src: PC_PDB_2019 0x14165bcc0
hkResult hkGeometry::appendGeometry(const hkGeometry& geometry, const hkTransformf& transform)
{
    hkMatrix4f transformMatrix;
    transformMatrix.set(transform);
    return appendGeometry(geometry, &transformMatrix);
}
}   // namespace ns_hkGeometry_appendGeometry_hkTransformf

// @f4 0x14165bd70
namespace ns_hkFreeListArray_clear_hknpCompoundShape {
// src: PC_PDB_2019 0x14165bd70
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct ShapeEntry
{
	char m_pad0[0x50];
	hkReferencedObject* m_pShape;
	char m_pad1[8];
	bool m_bOwnedShape;
	char m_pad2[0x1f];
};

class ShapeList
{
public:
	ShapeEntry* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14165bd70
void ShapeList::clear()
{
	for (int i = 0; i < m_size; ++i)
	{
		ShapeEntry& entry = m_data[i];
		if (!entry.m_bOwnedShape)
		{
			if (entry.m_pShape != 0)
				entry.m_pShape->removeReference();
			entry.m_pShape = 0;
		}
	}
	m_size = 0;
}
}   // namespace ns_hkFreeListArray_clear_hknpCompoundShape

// @f4 0x14165be30
namespace ns_hkArray_clearAndDeallocate_hknpShapeInstance {
// src: PC_PDB_2019 0x140060630 (twin 0x14165be30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpShapeInstance

// @f4 0x14165be90
namespace ns_hknpScaledConvexShapeBase_createInPlace {
struct Object {
    uint8_t unk00[8];
    uint32_t unk08;
};

Object* hknpScaledConvexShapeBase_ctor_hknpConvexShape(void* first, void* second, void* third, uint32_t fourth);

Object* hknpScaledConvexShapeBase_createInPlace(void* arg1, void* arg2, uint32_t arg3, void* arg4)
{
    Object* obj;
    if (arg4 != 0)
        obj = hknpScaledConvexShapeBase_ctor_hknpConvexShape(arg4, arg1, arg2, arg3);
    else
        obj = 0;

    uint32_t oldValue;
    do {
        oldValue = obj->unk08;
    } while (_InterlockedCompareExchange((long*)&obj->unk08, (uint16_t)oldValue, oldValue) != oldValue);

    return obj;
}
}   // namespace ns_hknpScaledConvexShapeBase_createInPlace

// @f4 0x14165bf20
namespace ns_hkSignal1_unsigned_char_fire_hknpCompoundShape_2 {
struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(bool arg) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(bool arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x14165bf20
void Signal::Fire(bool arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal1_unsigned_char_fire_hknpCompoundShape_2

// @f4 0x14165bff0
namespace ns_hkSignal0_fire_hknpCompoundShape_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal0_fire_hknpCompoundShape_2(uint64_t* head)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal0_fire_hknpCompoundShape_2

// @f4 0x14165c240
namespace ns_hkArray_reserveExactly_hknpShapeInstance {
struct HashSlot;
struct HashTable;

struct SourceStruct
{
    uint64_t unk00;
    uint32_t unk08;
    int field;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

uint32_t* hkArray_reserveExactly_hknpShapeInstance(SourceStruct* src, uint32_t* out, int value)
{
    if ((src->field & 0x3fffffff) < value)
        hkArrayUtil_reserve((HashSlot*)out, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable*)src, value, 0x80);
    else
        *out = 0;
    return out;
}
}   // namespace ns_hkArray_reserveExactly_hknpShapeInstance

// @f4 0x14165c360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShapeInstance_setEmpty {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setEmpty@hknpShapeInstance@@SAXAEAU1@I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Compound/hknpCompoundShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
struct hknpCollisionDispatchType;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstance
{
	static void setEmpty(hknpShapeInstance & shapeInstance, unsigned int next);
	hkTransformf m_transform;
	hkVector4f m_scale;
	hkRefPtr<hknpShape const > m_shape;
	unsigned short m_shapeTag;
	unsigned short m_destructionTag;
	unsigned char m_padding[30];
};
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
extern "C" int hkString_memSet(void const * buf1, void const * buf2, int n);
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_31_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_32_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_3_m128_f32_0;

void hknpShapeInstance::setEmpty(hknpShapeInstance& shapeInstance, unsigned int next)
{
    hknpShapeInstance* p = &shapeInstance;
    if (p)
    {
        _mm_storeu_ps((float*)p, g_vectorfConstants_29_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 4, g_vectorfConstants_30_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 8, g_vectorfConstants_31_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 12, g_vectorfConstants_32_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 16, g_vectorfConstants_3_m128_f32_0.m_quad);
        *(void**)&p->m_shape = 0;
        p->m_shapeTag = 0xffff;
        p->m_destructionTag = 0xffff;
        ((hkVector4f*)p)->m_quad.m128_u32[3] = 0x3f000040;
        hkString_memSet(p->m_padding, 0, 30);
    }
    p->m_padding[4] = 0xff;
    *(unsigned int*)p->m_padding = next;
}
}   // namespace ns_hknpShapeInstance_setEmpty
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
