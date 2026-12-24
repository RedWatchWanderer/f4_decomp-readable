// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x140280010
namespace ns_hknpConvexShape_calcAabbNoRadius {
class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    hkUint16 getSize() const { return m_size; }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    void calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const;

private:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

// src: PC_PDB_2019 0x140280010
void hknpConvexShape::calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabbOut) const
{
    hkAabb bounds;
    bounds.setEmpty();
    const hkcdVertex* vertices = m_vertices.begin();
    const int count = m_vertices.getSize();
    for (int i = 0; i < count; i += 4)
    {
        const hkVector4f col0 = transform.getRotation().getColumn<0>();
        const hkVector4f col1 = transform.getRotation().getColumn<1>();
        const hkVector4f col2 = transform.getRotation().getColumn<2>();
        const hkVector4f p0 = vertices[0];
        const hkVector4f p1 = vertices[1];
        const hkVector4f p2 = vertices[2];
        const hkVector4f p3 = vertices[3];
        vertices += 4;

        hkVector4f v0;
        v0.setMul(p0.getComponent<0>(), col0);
        v0.addMul(p0.getComponent<1>(), col1);
        v0.addMul(p0.getComponent<2>(), col2);
        hkVector4f v1;
        v1.setMul(p1.getComponent<0>(), col0);
        v1.addMul(p1.getComponent<1>(), col1);
        v1.addMul(p1.getComponent<2>(), col2);
        hkVector4f v2;
        v2.setMul(p2.getComponent<0>(), col0);
        v2.addMul(p2.getComponent<1>(), col1);
        v2.addMul(p2.getComponent<2>(), col2);
        hkVector4f v3;
        v3.setMul(p3.getComponent<0>(), col0);
        v3.addMul(p3.getComponent<1>(), col1);
        v3.addMul(p3.getComponent<2>(), col2);
        bounds.includePoint(v0);
        bounds.includePoint(v1);
        bounds.includePoint(v2);
        bounds.includePoint(v3);
    }
    const hkVector4f translation = transform.getTranslation();
    aabbOut.m_min.setAdd(bounds.m_min, translation);
    aabbOut.m_max.setAdd(bounds.m_max, translation);
}
}   // namespace ns_hknpConvexShape_calcAabbNoRadius

// @f4 0x140280270
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_utility {
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern "C" void hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate(Cls* self)
{
    uint32_t cap = self->capacity;
    self->size = 0;
    if (static_cast<int32_t>(cap) >= 0) {
        void* data = self->data;
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&hkContainerHeapAllocator_s_alloc, data, cap & 0x3FFFFFFFU);
    }
    self->data = nullptr;
    self->capacity = 0x80000000U;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_utility

// @f4 0x1402802d0
namespace ns_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_int_hkContainerHeapAllocator_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140280330
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate {
struct HavokAllocator;

struct HavokAllocatorDispatch
{
    void* allocateBlock;
    void* freeBlock;
    void* allocateBuffer;
    void* reallocateBuffer;
    void (*freeBuffer)(HavokAllocator* allocator, void* buffer, int32_t bytes);
};

struct HavokAllocator
{
    const HavokAllocatorDispatch* dispatch;
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct Plane
{
    float x;
    float y;
    float z;
    float distance;
};

struct PlaneArray
{
    Plane* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate();
};

void PlaneArray::hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->dispatch->freeBuffer(allocator, entries,
            (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Plane)));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140280390
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkVector4f_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140280620
namespace ns_hknpShapeCollector_prepareShape {
// Prepares the collector's triangle shape prototype from the indexed quad of vertices: sets the
// prototype's vertices and plane, copies the collector's radius, the triangle flag and the parent
// shape's user data onto it, and publishes it with its shape tag.

// src: PDB 1.10.155 (class, member and method names, the layout: a relative array of the element type); a private stand-in until include/ has the class
template <typename T>
struct hkRelArray
{
    __forceinline T* begin() { return (T*)(hkUlong(this) + m_offset); }
    __forceinline const T* begin() const { return (const T*)(hkUlong(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: PDB 1.10.155 (class, base, the assignment, assign and getId; the layout is the base vector); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    __forceinline void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    __forceinline int getId() const { return getInt24W(); }
};

// src: PDB 1.10.155 (class, bases, members m_flags..m_properties, the layout; the range after m_properties is a gap named by its offset); a private stand-in until include/ has the class
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, base, member m_vertices, the layout; the reserved range is a gap named by its offset); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 (class, base, members m_planes, m_faces and m_indices, the layout); a private stand-in until include/ has the class
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // src: PDB 1.10.155 (nested struct Face and its members); a private stand-in until include/ has the type
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and _setVertices); a private stand-in until include/ has the class
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // __forceinline: measured need; the function differs on both unit flag sets without it
    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        // Restrict-qualified, as in this helper's own stand-alone copy; without it that copy differs.
        // __restrict on both pointers: the game's own stand-alone copy of this helper differs without it (measured)
        hkcdVertex* __restrict verts = m_vertices.begin();
        hkVector4f* __restrict planes = m_planes.begin();
        hkVector4f normal;
        hkVector4UtilImpl<float>::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
        normal.setXYZ_W(normal, -a.dot<3>(normal));
        normal.mul(invNormalLen);
        verts[0].assign(a);
        verts[1].assign(b);
        verts[2].assign(c);
        verts[3].assign(d);
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(3);
        planes[0] = normal;
        planes[1].setNeg<4>(normal);
        planes[2] = normal;
        planes[3] = normal;
    }
};

// src: PDB 1.10.155 (struct, members m_key and m_size, the layout); a private stand-in until include/ has the type
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;
};

// src: PC_PDB_2019 0x140280620 (function name and parameter)
// src: PDB 1.10.155 (struct, members and layout; the shape tag path and the padding before the shape buffer are gaps named by their offsets)
struct hknpShapeCollector
{
    void prepareShape(int index);

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    unsigned char unknown080[0x110];
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char unknown043c[4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

void hknpShapeCollector::prepareShape(int index)
{
    if ((m_flags & 0x10) != 0)
    {
        // The shipped SDK writes restrict on local pointers of this kind; without it the text differs (528 vs 556 bytes).
        hknpTriangleShape* __restrict prototype = m_triangleShapePrototype;
        int vertexIndex = index * 4; // Q14: first vertex of the indexed quad, kept for the bytes (556 B with it, 542 B without, writing the index times four at the call; the PDB lists no such local)
        unsigned short triangleFlags = m_trianglesFlags[index]; // Q14: the indexed triangle's flags, kept for the bytes (556 B with it, 553 B without, reading the flags again at each use; the PDB lists no such local)
        prototype->_setVertices(m_vertices[vertexIndex], m_vertices[vertexIndex + 1], m_vertices[vertexIndex + 2], m_vertices[vertexIndex + 3]);
        prototype->m_flags = triangleFlags;
        prototype->m_convexRadius = m_convexRadius;
        prototype->m_userData = m_parentShape->m_userData;
        if ((triangleFlags & 0x1000) == 0)
        {
            hkcdVertex* verts = prototype->m_vertices.begin();
            verts[3] = verts[0];
        }
        m_shapeOut = prototype;
        m_shapeTagOut = m_shapeTags[index];
    }
    else
    {
        m_shapeTagOut = m_shapeTags[0];
    }
}
}   // namespace ns_hknpShapeCollector_prepareShape

// @f4 0x140280850
namespace ns_hkArray_int_hkContainerHeapAllocator_pushBack {
// src: reasoned name unknown; kept as the placeholder.

class hkMemoryAllocator;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
    template <class T>
    static void constructWithCopy(T* destination, int count, const T& value)
    {
        for (int i = 0; i < count; ++i)
            destination[i] = value;
    }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A Havok array of ints: data, size, capacity with flag bits.
struct IntArray {
    int* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void hkArray_int_hkContainerHeapAllocator_pushBack(const int& e);
};

// Appends one value, growing the storage when it is full.
void IntArray::hkArray_int_hkContainerHeapAllocator_pushBack(const int& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(int));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, e);
    m_size++;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_pushBack

// @f4 0x1402808b0
namespace ns_hknpShapeCollector_reset {
struct Source {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

struct Local {
    __m128 value;
};

struct Object {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint32_t flags;
    uint8_t unk54[4];
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    int32_t unk78;
    int32_t unk7C;
    uint8_t unk80[0x100];
    int32_t unk180;
    uint8_t unk184[0x28c];
    uint16_t entries[1];
};

extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_35_m128_f32_0;
extern uint8_t g_vectorfConstants_29_m128_f32_0;

bool hkMatrix3f_isApproximatelyEqualSimd(const Source* source, const uint8_t* param, Local* local);

void hknpShapeCollector_reset(Object* object, const Source* source, int count)
{
    object->unk58 = 0;
    (&object->unk70)[0] = 0;
    object->unk78 = -1;
    object->unk7C = 0;

    Local local;
    Local* localArg = &local;

    object->unk00 = source->unk00;
    object->unk10 = source->unk10;
    object->unk20 = source->unk20;
    __m128 last = source->unk30;
    const uint8_t* param = &g_vectorfConstants_29_m128_f32_0;
    object->unk30 = last;
    __m128 vec4 = g_vectorfConstants_3_m128_f32_0;
    object->unk180 = 0;
    object->flags = 8;
    object->unk40 = vec4;

    __m128 localValue = g_vectorfConstants_35_m128_f32_0;
    local.value = localValue;

    if (hkMatrix3f_isApproximatelyEqualSimd(source, param, localArg))
    {
        object->flags |= 4;
        __m128 diff = _mm_sub_ps(source->unk30, g_vectorfConstants_2_m128_f32_0);
        __m128 absdiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 mask = _mm_cmple_ps(absdiff, g_vectorfConstants_35_m128_f32_0);
        if ((_mm_movemask_ps(mask) & 7) == 7)
            object->flags |= 1;
    }

    uint16_t fill = 0xffff;
    for (int i = 0; i < count; ++i)
        object->entries[i] = fill;
}
}   // namespace ns_hknpShapeCollector_reset
