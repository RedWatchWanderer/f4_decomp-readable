// Functions of Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f84b50
namespace ns_hclConvexPlanesShape_ctor_hclConvexPlanesShape_2 {
class Allocator_141f8cb90;

extern Allocator_141f8cb90 hkContainerHeapAllocator_s_alloc;
extern uint8_t hclConvexPlanesShape_vftable[];

class Allocator_141f84b50 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t& byteCount);
    virtual void unk20(void* block, uint32_t byteCount);
};

struct Source {
    __m128* data;
    int32_t count;
};

struct Plane4 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Object {
    void* vptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    __m128* data;
    int32_t size;
    int32_t capacity;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    Plane4 plane0;
    Plane4 plane1;
    Plane4 plane2;
};

Object* hclConvexPlanesShape_ctor_hclConvexPlanesShape(Object* object, Source* source, const __m128* first, const __m128* second)
{
    object->unk08 = 0xffff0001;
    object->unk10 = 0xb;
    (&object->vptr)[0] = hclConvexPlanesShape_vftable;
    object->capacity = 0x80000000;
    object->data = 0;
    object->size = 0;

    _mm_storeu_ps(&object->plane0.unk00, first[0]);
    _mm_storeu_ps(&object->plane1.unk00, first[1]);
    _mm_storeu_ps(&object->plane2.unk00, second[0]);

    Allocator_141f84b50* allocator = reinterpret_cast<Allocator_141f84b50*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
    uint32_t cap = (uint32_t)object->capacity & 0x3fffffff;
    if ((int32_t)cap < source->count)
    {
        if (object->capacity >= 0)
            allocator->unk20(object->data, cap * 16);
        int32_t byteCount = source->count * 16;
        object->data = static_cast<__m128*>(allocator->unk18(byteCount));
        object->capacity = byteCount / 16;
    }

    int32_t count = source->count;
    __m128* destination = object->data;
    object->size = count;
    __m128* origin = source->data;
    for (int i = 0; i < count; ++i)
        destination[i] = origin[i];

    return object;
}
}   // namespace ns_hclConvexPlanesShape_ctor_hclConvexPlanesShape_2

// @f4 0x141f84c60
namespace ns_hclConvexPlanesShape_dtor {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Plane { float v[4]; };

struct PlaneArray
{
    ~PlaneArray() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(planes, (capacity & 0x3fffffff) * sizeof(Plane));
        }
        planes = 0;
        capacityAndFlags = 0x80000000;
    }

    Plane* planes;    // 0x18
    int count;                  // 0x20
    uint32_t capacityAndFlags;  // 0x24
};

// src: RTTI (class name)
class hclConvexPlanesShape : public hkBaseObject
{
public:
    virtual ~hclConvexPlanesShape() throw() {}

    char pad08[0x10];
    PlaneArray planes;
};

void hclConvexPlanesShape_dtor(hclConvexPlanesShape* shape)
{
    shape->hclConvexPlanesShape::~hclConvexPlanesShape();
}
}   // namespace ns_hclConvexPlanesShape_dtor

// @f4 0x141f84f10
namespace ns_hclConvexPlanesShape_createTransformedShape {
struct Transform
{
    float values[4];
};

struct Node
{
    uint8_t unk00[0x30];
    uint8_t unk30[0x40];
    Transform unk70;
    Transform unk80;
    Transform unk90;
    Transform unkA0;
};

void hkString_memCpy(Node* self, void* arg, uint32_t size);
void hkTransformf_setInverse(void* target, const void* source);

Node* hclConvexPlanesShape_createTransformedShape(void* arg1, const Transform* source, Node* node)
{
    hkString_memCpy(node, arg1, 0xe0);
    __m128* dst = (__m128*)&node->unk70;
    const __m128* src = (const __m128*)source;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    hkTransformf_setInverse(&node->unk30, source);
    return node;
}
}   // namespace ns_hclConvexPlanesShape_createTransformedShape
