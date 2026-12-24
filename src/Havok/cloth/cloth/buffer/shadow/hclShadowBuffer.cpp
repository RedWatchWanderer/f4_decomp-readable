// Functions of Havok/cloth/cloth/buffer/shadow/hclShadowBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141fadfa0
namespace ns_hclShadowBuffer_ctor {

class hclShadowBufferDefinition {
public:
    void* vftable;
    mutable union RefAndFlags {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    } m_ref;
    uint32_t pad0c;
    char pad10[0x10];
    uint32_t m_numVertices;
    uint32_t m_numTriangles;
    char pad28[0x20];
    uint16_t* m_triangleIndices;
    uint32_t m_triangleIndicesSize;
    uint32_t m_triangleIndicesCap;
    bool m_shadowPositions;
    bool m_shadowNormals;
    bool m_shadowTangents;
    bool m_shadowBiTangents;
    char pad5c[4];
};

struct hclShadowChannel {
    void* m_data;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint8_t pad0d[3];
    uint32_t m_slot;
    uint32_t pad14;
};

struct hclShadowTriangles {
    uint16_t* m_data;
    uint32_t m_numElements;
    volatile uint8_t m_stride;
    volatile uint8_t m_format;
    uint8_t pad0e[2];
};

class hclBuffer {
public:
    hclBuffer();
    virtual ~hclBuffer();

    uint64_t pad08;
    void* m_positionsData;
    uint32_t m_positionsCount;
    uint8_t m_positionsStride;
    uint8_t pad1d[3];
    uint32_t m_positionsSlot;
    uint32_t pad24;
    hclShadowTriangles m_triangles;
    hclShadowChannel m_normals;
    hclShadowChannel m_tangents;
    hclShadowChannel m_biTangents;
    char pad80[0x90];
};

class hclShadowBuffer : public hclBuffer {
public:
    const hclShadowBufferDefinition* m_definition;
    uint64_t pad118;

    hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition);
};

// src: PC_PDB_2019 0x141fadfa0
hclShadowBuffer::hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition)
    : hclBuffer(), m_definition(bufferDefinition) {
    if (bufferDefinition->m_ref.m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = bufferDefinition->m_ref.m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&bufferDefinition->m_ref.m_memSizeAndRefCount, newVal, oldVal) != oldVal);
    }

    uint32_t numVertices = bufferDefinition->m_numVertices;

    if (bufferDefinition->m_shadowPositions) {
        m_positionsData = 0;
        m_positionsCount = numVertices;
        m_positionsStride = 16;
        m_positionsSlot = 1;
    } else {
        m_positionsData = 0;
        m_positionsCount = 0;
    }

    if (bufferDefinition->m_shadowNormals) {
        m_normals.m_data = 0;
        m_normals.m_numElements = numVertices;
        m_normals.m_stride = 16;
        m_normals.m_slot = 1;
    } else {
        m_normals.m_data = 0;
        m_normals.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowTangents) {
        m_tangents.m_data = 0;
        m_tangents.m_numElements = numVertices;
        m_tangents.m_stride = 16;
        m_tangents.m_slot = 1;
    } else {
        m_tangents.m_data = 0;
        m_tangents.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowBiTangents) {
        m_biTangents.m_data = 0;
        m_biTangents.m_numElements = numVertices;
        m_biTangents.m_stride = 16;
        m_biTangents.m_slot = 1;
    } else {
        m_biTangents.m_data = 0;
        m_biTangents.m_numElements = 0;
    }

    if (bufferDefinition->m_numTriangles > 0) {
        uint16_t* triangleIndices = bufferDefinition->m_triangleIndices;
        m_triangles.m_stride = 6;
        m_triangles.m_data = triangleIndices;
        m_triangles.m_numElements = bufferDefinition->m_numTriangles;
        m_triangles.m_format = 1;
    } else {
        m_triangles.m_numElements = 0;
        m_triangles.m_data = 0;
    }
}
}   // namespace ns_hclShadowBuffer_ctor

// @f4 0x141fae0b0
namespace ns_hclShadowBuffer_dtor {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// Base-class destructor.
void hclBuffer_dtor(void* object);

class hclShadowBuffer
{
public:
    virtual ~hclShadowBuffer();

    char data[0x108];
    hkReferencedObject* m_buffer; // 110
};

// src: RTTI hclShadowBuffer
hclShadowBuffer::~hclShadowBuffer()
{
    m_buffer->removeReference();
    hclBuffer_dtor(this);
}
}   // namespace ns_hclShadowBuffer_dtor

// @f4 0x141fae120
namespace ns_hclShadowBuffer_getRuntimeBufferSize {
struct Layout {
    char pad00[0x20];
    int32_t count;
    char pad24[0x34];
    uint8_t c58; uint8_t c59; uint8_t c5a; uint8_t c5b;
};
struct Owner { char pad00[0x110]; Layout* layout; };
int32_t hclShadowBuffer_getRuntimeBufferSize(Owner* self)
{
    Layout* layout = self->layout;
    uint8_t selected = (layout->c5b != 0) + (layout->c5a != 0) + (layout->c59 != 0) + (layout->c58 != 0);
    uint32_t block = ((layout->count << 4) + 0x7f) & 0xffffff80;
    return (int32_t)(selected * block);
}
}   // namespace ns_hclShadowBuffer_getRuntimeBufferSize

// @f4 0x141fae170
namespace ns_hclShadowBuffer_prepareRuntimeBuffers {
int64_t hclShadowBuffer_prepareRuntimeBuffers(int64_t argument1,int64_t argument2)

{

  int64_t value1;

  uint32_t value2;

  value1 = *(int64_t *)(argument1 + 0x110);

  value2 = *(int *)(value1 + 0x20) * 0x10 + 0x7fU & 0xffffff80;

  if (*(char *)(value1 + 0x58) != '\0') {

    *(int64_t *)(argument1 + 0x10) = argument2;

    argument2 = argument2 + (int)value2;

  }

  if (*(char *)(value1 + 0x59) != '\0') {

    *(int64_t *)(argument1 + 0x38) = argument2;

    argument2 = argument2 + (int)value2;

  }

  if (*(char *)(value1 + 0x5a) != '\0') {

    *(int64_t *)(argument1 + 0x50) = argument2;

    argument2 = argument2 + (int)value2;

  }

  if (*(char *)(value1 + 0x5b) != '\0') {

    *(int64_t *)(argument1 + 0x68) = argument2;

    return (int)value2 + argument2;

  }

  return argument2;

}
}   // namespace ns_hclShadowBuffer_prepareRuntimeBuffers

// @f4 0x141fae1d0
namespace ns_hclShadowBuffer_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclShadowBuffer_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclShadowBuffer_operator_delete

// @f4 0x141fae220
namespace ns_hclShadowBuffer_scalar_deleting_dtor {
void hclShadowBuffer_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclShadowBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclShadowBuffer(void* object, uint32_t flags) {
    hclShadowBuffer_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 288 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclShadowBuffer_scalar_deleting_dtor
