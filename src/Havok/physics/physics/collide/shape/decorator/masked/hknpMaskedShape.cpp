// Functions of Havok/physics/physics/collide/shape/decorator/masked/hknpMaskedShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e14310
namespace ns_hknpMaskedShape_ctor_hknpShape {
typedef uint64_t code_t(...);


extern uint64_t PTR_hknpMaskedShape_vftable;
uint32_t * hknpDecoratorShape_ctor_hknpShape(void);
uint64_t * hknpMaskedShape_MaskWrapper_ctor_void(uint64_t *a1);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    uint32_t m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* __restrict o;
    o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

uint64_t * hknpMaskedShape_ctor_hknpShape(uint64_t * __restrict a1)
{

  int64_t l2;
  uint64_t u3;


  hknpDecoratorShape_ctor_hknpShape();
  *a1 = (uint64_t)(&PTR_hknpMaskedShape_vftable);
  hknpMaskedShape_MaskWrapper_ctor_void(a1 + 9);
  a1[0xb] = 0;
  *(0xc + a1) = 0;
  l2 = a1[6];
  HkAddReference((void *)l2);
  *(uint8_t *)(0x12 + (int64_t)a1) = 0;
  auto t1 = *(a1 + 6);
  u3 = (**(code_t **)(*(int64_t *)a1[6] + 0x98))(t1);
  *(a1 + 10) = (uint64_t)(a1);
  *(uint32_t *)(a1 + 7) = 0;
  *(a1 + 8) = u3;
  *(uint32_t *)(0xd + a1) = 0;
  return a1;
}
}   // namespace ns_hknpMaskedShape_ctor_hknpShape

// @f4 0x141e14460
namespace ns_hknpMaskedShape_ctor_hkFinishLoadedObjectFlag {
class hknpShapeKeyMask;
class hknpMaskedShape;

// hknpDecoratorShape: polymorphic base, 64 bytes (the decorated shape is its last member).
class hknpDecoratorShape
{
public:
    hknpDecoratorShape(hkFinishLoadedObjectFlag f);
    virtual void unused0();
    char m_base[56];
};

// hknpShapeSignals: the two handlers of a shape, both null on a freshly constructed one.
struct hknpShapeSignals
{
    void* m_shapeMutated;
    void* m_shapeDestroyed;
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    struct MaskWrapper
    {
        // Q14: noalias says what the constructor does (it writes only through its own object); declared so, the
        // constructor below is the game's register for register (this kept in rdi), otherwise it keeps this in rbx.
        __declspec(noalias) void hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag f);
        void* m_vtable;
        hknpMaskedShape* m_maskedShape;
    };

    hknpMaskedShape(hkFinishLoadedObjectFlag f);

    hknpShapeKeyMask* m_mask;
    MaskWrapper m_maskWrapper;
    hknpShapeSignals m_mutationSignals;
    int m_maskSize;
};

// src: PC_PDB_2019 0x141e14460
// hknpMaskedShape::MaskWrapper::MaskWrapper (0x141e14890) is not bound by its name: it is called as hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag.
hknpMaskedShape::hknpMaskedShape(hkFinishLoadedObjectFlag f)
    : hknpDecoratorShape(f)
{
    m_maskWrapper.hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(f);

    m_mutationSignals.m_shapeMutated = 0;
    m_mutationSignals.m_shapeDestroyed = 0;

    if (f.m_finishing)
    {
        m_maskWrapper.m_maskedShape = this;
    }
}
}   // namespace ns_hknpMaskedShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e144b0
namespace ns_hknpMaskedShape_resetMask {
struct Object
{
    virtual void unk00(int flag);
};

struct ProviderObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual Object* unk98();
};

struct MainObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();

    uint16_t data08;
    uint16_t condition;
    uint32_t data0c;
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    uint64_t data28;
    ProviderObject* provider;
    uint64_t data38;
    Object* ptr;
};

void hknpMaskedShape_resetMask(MainObject* object)
{
    Object* current = object->ptr;
    if (current != 0 && object->condition != 0)
    {
        current->unk00(1);
        object->ptr = 0;
    }

    ProviderObject* provider = object->provider;
    object->ptr = provider->unk98();
    object->unkf8();
}
}   // namespace ns_hknpMaskedShape_resetMask

// @f4 0x141e14510
namespace ns_hknpMaskedShape_commitChanges {
struct Interface
{
    virtual uint8_t unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual uint8_t unk18() = 0;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Interface* interface;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t data[1];
};

void hkSignal1_unsigned_char_fire(void* data, uint8_t value);

uint8_t hknpMaskedShape_commitChanges(Container* container)
{
    Interface* interface = container->interface;
    uint8_t result = interface->unk18();
    hkSignal1_unsigned_char_fire(&container->data, 2);
    return result;
}
}   // namespace ns_hknpMaskedShape_commitChanges

// @f4 0x141e14550
namespace ns_hknpMaskedShape_postFinish {
// Empty stub: returns immediately without touching any state.
void hknpMaskedShape_postFinish() {
}
}   // namespace ns_hknpMaskedShape_postFinish

// @f4 0x141e14560
namespace ns_hknpMaskedShape_calcSize {
class hknpMaskedShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x141e14560
int hknpMaskedShape::calcSize() const { return 112; }
}   // namespace ns_hknpMaskedShape_calcSize

// @f4 0x141e14570
namespace ns_hknpMaskedShape_getShapeKeys {
class hknpShapeKeyMask;
struct hknpShapeKeyPath { unsigned int m_key; unsigned int m_pad; };

class hknpShape
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };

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
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const GetShapeKeysConfig& config) const;
    unsigned char pad08[0x28];
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_child;   // 0x30
    unsigned char pad38[8];
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const GetShapeKeysConfig& config) const;
    hknpShapeKeyMask* m_mask;   // 0x40
};

// src: PC_PDB_2019 0x141e14570
int hknpMaskedShape::getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const GetShapeKeysConfig& config) const
{
    const hknpShape* child = m_child;
    GetShapeKeysConfig childConfig = config;
    childConfig.m_mask = m_mask;
    return child->getShapeKeys(shapeKeysOut, capacity, previousKey, childConfig);
}
}   // namespace ns_hknpMaskedShape_getShapeKeys

// @f4 0x141e145d0
namespace ns_hknpMaskedShape_getLeafShapes {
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


void hknpMaskedShape_getLeafShapes(Object* apArg1)
{
    apArg1->m30->vf21();
}
}   // namespace ns_hknpMaskedShape_getLeafShapes

// @f4 0x141e145f0
namespace ns_hknpMaskedShape_queryAabbImpl_hknpMaskedShape {
extern "C" const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator {};
template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray;

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
    __forceinline void operator=(T v) { m_storage = v; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
    }
};

struct hknpCollisionQuery {
    uint64_t m_word0;
    uint64_t m_word1;
    uint64_t m_word2;
    uint8_t m_levelOfDetail;
    uint8_t m_flagsAndPad[7];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
};

class hknpMaskedShape : public hknpDecoratorShape {
public:
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* out,
        hkAabb* nmpInOut) const;

    hknpShapeKeyMask* m_mask;
};

// src: PC_PDB_2019 0x141e145f0
void hknpMaskedShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<unsigned int, hkContainerHeapAllocator>* out,
    hkAabb* nmpInOut) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo = targetShapeInfo;
    maskedTargetShapeInfo.m_shapeKeyMask = m_mask;
    m_childShape->queryAabbImpl(
        queryContext, query, queryShapeInfo, targetShapeFilterData, maskedTargetShapeInfo, out, nmpInOut);
}
}   // namespace ns_hknpMaskedShape_queryAabbImpl_hknpMaskedShape

// @f4 0x141e146b0
namespace ns_hknpMaskedShape_queryAabbImpl_hknpMaskedShape_2 {
extern "C" const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkContainerHeapAllocator {};
template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray;

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
    __forceinline void operator=(T v) { m_storage = v; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
    }
};

struct hknpCollisionQuery {
    uint64_t m_word0;
    uint64_t m_word1;
    uint64_t m_word2;
    uint8_t m_levelOfDetail;
    uint8_t m_flagsAndPad[7];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

class hknpDecoratorShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
};

class hknpMaskedShape : public hknpDecoratorShape {
public:
    virtual void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* out,
        hkAabb* nmpInOut) const;

    hknpShapeKeyMask* m_mask;
};

// src: PC_PDB_2019 0x141e146b0
void hknpMaskedShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* out,
    hkAabb* nmpInOut) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo = targetShapeInfo;
    maskedTargetShapeInfo.m_shapeKeyMask = m_mask;
    m_childShape->queryAabbImpl(
        queryContext, query, queryShapeInfo, targetShapeFilterData, maskedTargetShapeInfo, out, nmpInOut);
}
}   // namespace ns_hknpMaskedShape_queryAabbImpl_hknpMaskedShape_2

// @f4 0x141e14770
namespace ns_hknpMaskedShape_castRayImpl {
// src: PC_PDB_2019 0x141e14770
class hkVector4f { public: __m128 m_quad; hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {} };

struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;

struct hknpShapeQueryInfo
{
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned __int64 m_shapeKeyPath;
    const void* m_shapeToWorld;
    const void* m_shapeKeyMask;
    unsigned int m_shapeConvexRadius;
    unsigned int m_shapeFraction;
    unsigned int m_shapeIsScaled;
    unsigned int m_pad3c;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld), m_shapeKeyMask(other.m_shapeKeyMask),
          m_shapeFraction(other.m_shapeFraction), m_shapeIsScaled(other.m_shapeIsScaled),
          m_shapeScale(other.m_shapeScale), m_shapeScaleOffset(other.m_shapeScaleOffset)
    {
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21();
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)
};

class hknpDecoratorShape : public hknpShape
{
public:
    char pad08[0x28];
    const hknpShape* m_coreShape; // +0x30
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
    char pad38[8];
    const void* m_maskWrapper; // +0x40
};

void hknpMaskedShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const
{
    hknpShapeQueryInfo maskedTargetShapeInfo(targetShapeInfo);
    maskedTargetShapeInfo.m_shapeKeyMask = m_maskWrapper;
    m_coreShape->castRayImpl(queryContext, query, targetShapeFilterData, maskedTargetShapeInfo, collector);
}
}   // namespace ns_hknpMaskedShape_castRayImpl

// @f4 0x141e14810
namespace ns_hknpMaskedShape_getMutationSignals {
// src: PC_PDB_2019 0x141e14810

class hknpShapeKeyMask;

// Signals other shapes subscribe to when this shape changes.
class hknpShapeSignals
{
public:
    void* m_shapeMutated;    // 0x00
    void* m_shapeDestroyed;  // 0x08
};

class hknpDecoratorShape
{
public:
    virtual ~hknpDecoratorShape();

    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
    int m_unk18;
    int m_unk1C;
    int m_unk20;
    int m_unk24;
    int m_unk28;
    int m_unk2C;
    int m_unk30;
    int m_unk34;
    int m_unk38;
    int m_unk3C;
};

class hknpMaskedShape : public hknpDecoratorShape
{
public:
    struct MaskWrapper
    {
        void* m_shape;  // 0x00
        void* m_mask;   // 0x08
    };

    virtual hknpShapeSignals* getMutationSignals();

    hknpShapeKeyMask* m_mask;            // 0x40
    MaskWrapper m_maskWrapper;           // 0x48
    hknpShapeSignals m_mutationSignals;  // 0x58
    int m_maskSize;                      // 0x68
};

hknpShapeSignals* hknpMaskedShape::getMutationSignals()
{
    return &m_mutationSignals;
}
}   // namespace ns_hknpMaskedShape_getMutationSignals

// @f4 0x141e14820
namespace ns_hknpMaskedShape_buildSurfaceGeometry {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct BuildSurfaceGeometryConfig {
    uint8_t unknown000[0x18];
};

struct hkGeometry {
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct hkResult {
    const void* value;
};

struct hknpShape {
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
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0(const BuildSurfaceGeometryConfig& config, hkGeometry* geometry);
};

struct hknpMaskedShape {
    uint8_t unknown000[0x30];
    hknpShape* unknown030;
    uint8_t unknown038[0x8];
    uint64_t unknown040;
};

hkResult hknpMaskedShape_buildSurfaceGeometry(const hknpMaskedShape* object, const BuildSurfaceGeometryConfig& config, hkGeometry* geometry)
{
    hkGeometry localGeometry = *geometry;
    hkResult result = { &config };
    localGeometry.unknown008 = object->unknown040;
    object->unknown030->unknown0e0(config, &localGeometry);
    return result;
}
}   // namespace ns_hknpMaskedShape_buildSurfaceGeometry

// @f4 0x141e14870
namespace ns_hknpMaskedShape_MaskWrapper_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpMaskedShape_MaskWrapper_vftable[];

Object* hknpMaskedShape_MaskWrapper_ctor_void(Object* apArg1)
{
    apArg1->m0 = hknpMaskedShape_MaskWrapper_vftable;
    return apArg1;
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_ctor_void

// @f4 0x141e14890
namespace ns_hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpMaskedShape_MaskWrapper_vftable[];

Object* hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hknpMaskedShape_MaskWrapper_vftable;
    return apArg1;
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e148b0
namespace ns_hknpMaskedShape_MaskWrapper_setShapeKeyEnabled {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpMaskedShape_MaskWrapper_setShapeKeyEnabled(Object* apArg1)
{
    apArg1->m8->m40->vf2();
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_setShapeKeyEnabled

// @f4 0x141e148d0
namespace ns_hknpMaskedShape_MaskWrapper_commitChanges {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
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
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
};


void hknpMaskedShape_MaskWrapper_commitChanges(Object* apArg1)
{
    apArg1->m8->vf31();
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_commitChanges

// @f4 0x141e148f0
namespace ns_hknpMaskedShape_MaskWrapper_isShapeKeyEnabled {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hknpMaskedShape_MaskWrapper_isShapeKeyEnabled(Object* apArg1)
{
    apArg1->m8->m40->vf4();
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_isShapeKeyEnabled

// @f4 0x141e14910
namespace ns_hknpMaskedShape_MaskWrapper_calcSize {
class hknpMaskedShape { public: class MaskWrapper { public: virtual int calcSize() const; }; };
// src: PC_PDB_2019 0x141e14910
int hknpMaskedShape::MaskWrapper::calcSize() const { return 16; }
}   // namespace ns_hknpMaskedShape_MaskWrapper_calcSize

// @f4 0x141e14920
namespace ns_hknpMaskedShape_MaskWrapper_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpMaskedShape_MaskWrapper_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_dtor

// @f4 0x141e14930
namespace ns_hknpMaskedShape_MaskWrapper_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpMaskedShape_MaskWrapper_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_operator_delete

// @f4 0x141e14970
namespace ns_hknpMaskedShape_operator_delete {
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

void hknpMaskedShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpMaskedShape_operator_delete

// @f4 0x141e149c0
namespace ns_hknpMaskedShape_MaskWrapper_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpMaskedShape_MaskWrapper_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpMaskedShape_MaskWrapper_scalar_deleting_dtor

// @f4 0x141e14a00
namespace ns_hknpMaskedShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMaskedShape_dtor(void* self);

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
    hknpMaskedShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpMaskedShape_scalar_deleting_dtor

// @f4 0x141e14a60
namespace ns_hknpMaskedShape_getType {
// src: PC_PDB_2019 0x141e14a60

class hknpCharacterState {
public:
    enum hknpCharacterStateType {
        STATE_CLIMBING = 12
    };
};

class bhkCharacterStateClimbing : public hknpCharacterState {
public:
    hknpCharacterState::hknpCharacterStateType getType() const;
};

hknpCharacterState::hknpCharacterStateType bhkCharacterStateClimbing::getType() const
{
    return hknpCharacterState::STATE_CLIMBING;
}
}   // namespace ns_hknpMaskedShape_getType
