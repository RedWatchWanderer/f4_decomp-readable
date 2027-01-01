// Functions of Havok/cloth/cloth/buffer/hclBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "types/hclTriangleBuffer.h"

// @f4 0x141e18a80  Havok/cloth/cloth/buffer/hclBuffer.cpp:13
// hclBuffer::hclBuffer (src: RTTI vtable name stored). Clears the element descriptors and
// resets both transforms to identity.

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;



struct Matrix4 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

class hclBuffer : public hkReferencedObject {
public:
    hclBuffer();
    virtual ~hclBuffer();

    void* m_positions_m_bufferStart;        // +0x10
    int32_t m_positions_m_numElements; // +0x18
    uint8_t m_positions_m_stride;   // +0x1c
    int32_t m_positions_m_flags;   // +0x20
    void* m_triangles_m_bufferStart;        // +0x28
    int32_t m_triangles_m_numElements;  // +0x30
    uint8_t m_triangles_m_stride;   // +0x34
    uint8_t m_triangles_m_use16BitsIndices;  // +0x35
    void* m_normals_m_bufferStart;          // +0x38
    int32_t m_normals_m_numElements;   // +0x40
    uint8_t m_normals_m_stride;     // +0x44
    int32_t m_normals_m_flags;     // +0x48
    void* m_tangents_m_bufferStart;         // +0x50
    int32_t m_tangents_m_numElements;  // +0x58
    uint8_t m_tangents_m_stride;    // +0x5c
    int32_t m_tangents_m_flags;    // +0x60
    void* m_biTangents_m_bufferStart;       // +0x68
    int32_t m_biTangents_m_numElements;// +0x70
    uint8_t m_biTangents_m_stride;  // +0x74
    int32_t m_biTangents_m_flags;  // +0x78
    Matrix4 m_worldFromMesh;     // +0x80
    Matrix4 m_meshFromWorld;     // +0xc0
};

hclBuffer::hclBuffer()
{
    m_positions_m_bufferStart = 0;
    m_positions_m_numElements = 0;
    m_positions_m_stride = 0;
    m_positions_m_flags = 0;
    m_triangles_m_bufferStart = 0;
    m_triangles_m_numElements = 0;
    m_triangles_m_stride = 0;
    m_triangles_m_use16BitsIndices = 0;
    m_normals_m_bufferStart = 0;
    m_normals_m_numElements = 0;
    m_normals_m_stride = 0;
    m_normals_m_flags = 0;
    m_tangents_m_bufferStart = 0;
    m_tangents_m_numElements = 0;
    m_tangents_m_stride = 0;
    m_tangents_m_flags = 0;
    m_biTangents_m_bufferStart = 0;
    m_biTangents_m_numElements = 0;
    m_biTangents_m_stride = 0;
    m_biTangents_m_flags = 0;
    m_worldFromMesh.m_col0 = g_vectorfConstants_29_m128_f32_0;
    m_worldFromMesh.m_col1 = g_vectorfConstants_30_m128_f32_0;
    m_worldFromMesh.m_col2 = g_vectorfConstants_31_m128_f32_0;
    m_worldFromMesh.m_col3 = g_vectorfConstants_32_m128_f32_0;
    m_meshFromWorld.m_col0 = g_vectorfConstants_29_m128_f32_0;
    m_meshFromWorld.m_col1 = g_vectorfConstants_30_m128_f32_0;
    m_meshFromWorld.m_col2 = g_vectorfConstants_31_m128_f32_0;
    m_meshFromWorld.m_col3 = g_vectorfConstants_32_m128_f32_0;
}

// @f4 0x141e18b50  Havok/cloth/cloth/buffer/hclBuffer.cpp:19
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hclBuffer_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}

// @f4 0x141e18b60  Havok/cloth/cloth/buffer/hclTriangleBuffer.inl:11
// src: PDB 1.10.155 name hclTriangleBuffer::hclTriangleBuffer; description (ours): initializes the selected object fields to their observed default values.
uint8_t* hclTriangleBuffer_ctor(uint8_t* fields) {
    reinterpret_cast<uint64_t&>(reinterpret_cast<hclTriangleBuffer*>(fields)->m_bufferStart) = 0;
    reinterpret_cast<hclTriangleBuffer*>(fields)->m_numElements = 0;
    *reinterpret_cast<uint16_t*>(fields + 12) = 0;
    return fields;
}

// @f4 0x141e18b70  Havok/cloth/cloth/buffer/hclVectorBuffer.inl:19
namespace ns_hclVectorBuffer_ctor {
// A small state block cleared by its constructor: an object pointer, a count,
// a flag byte and a second count.  src: PDB 1.10.155 (name)
struct hclVectorBuffer {
    void* m_bufferStart;      // 0x00
    uint32_t m_numElements;    // 0x08
    uint8_t m_stride;      // 0x0C
    uint32_t m_flags;    // 0x10

    hclVectorBuffer();
};

hclVectorBuffer::hclVectorBuffer()
    : m_bufferStart(0), m_numElements(0), m_stride(0), m_flags(0)
{
}
}   // namespace ns_hclVectorBuffer_ctor

// @f4 0x141e18b90
namespace ns_hclBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hclBuffer;
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    hkMemoryAllocator* temporary;
    hkMemoryAllocator* heap;
    hkMemoryAllocator* debug;
    hkMemoryAllocator* solver;
    void* userData;
    uint64_t stackAllocatorState[6];
    hkMemoryAllocator* objectAllocator;
};

struct hclBuffer
{
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;

    hclBuffer* hclBuffer_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void hclBuffer_dtor(hclBuffer* object);

hclBuffer* hclBuffer::hclBuffer_scalar_deleting_dtor(uint32_t flags)
{
    hclBuffer_dtor(this);
    if (flags & 1)
    {
        const uint16_t storedSize = allocationSize;
        int32_t size = 0x110;
        if (storedSize != 0xffff)
            size = storedSize;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->objectAllocator->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hclBuffer_scalar_deleting_dtor

// @f4 0x141e18bf0  Havok/cloth/cloth/buffer/hclBuffer.h:40
namespace ns_hclBuffer_notifyBeginAccess {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct hclBuffer
{
    Result hclBuffer_notifyBeginAccess();
};

// Always returns 0.
Result hclBuffer::hclBuffer_notifyBeginAccess()
{
    return Result(0);
}
}   // namespace ns_hclBuffer_notifyBeginAccess

// @f4 0x141e18c00  Havok/cloth/cloth/buffer/hclBuffer.h:44
namespace ns_hclBuffer_notifyEndAccess {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct hclBuffer
{
    Result hclBuffer_notifyEndAccess();
};

// Always returns 0.
Result hclBuffer::hclBuffer_notifyEndAccess()
{
    return Result(0);
}
}   // namespace ns_hclBuffer_notifyEndAccess
