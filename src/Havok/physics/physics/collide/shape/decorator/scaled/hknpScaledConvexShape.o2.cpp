// Functions of Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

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

// @f4 0x1416e3290
namespace ns_hkAabbUtil_calcAabb_hkTransformf_hkVector4f_hkVector4f_hkAabb {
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
}   // namespace ns_hkAabbUtil_calcAabb_hkTransformf_hkVector4f_hkVector4f_hkAabb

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
