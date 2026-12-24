// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>
#include <cstdint>
#include <algorithm>
#include <intrin.h>

// @f4 0x141fdd950
namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_ctor_void {
extern uint8_t hkcdVertexGeometry_VPolygonCollectionBase_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_clear(void);

uint64_t * hkcdVertexGeometry_VPolygonCollectionBase_ctor_void(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(hkcdVertexGeometry_VPolygonCollectionBase_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_clear();
  return argument1;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_ctor_void

// @f4 0x141fdd990
namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_ctor_hkcdVertexGeometry_VPolygonCollectionBase {
extern uint8_t hkcdVertexGeometry_VPolygonCollectionBase_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_copy(void);

uint64_t * hkcdVertexGeometry_VPolygonCollectionBase_ctor_hkcdVertexGeometry_VPolygonCollectionBase(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = reinterpret_cast<uint64_t>(hkcdVertexGeometry_VPolygonCollectionBase_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_copy();
  return argument1;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_ctor_hkcdVertexGeometry_VPolygonCollectionBase

// @f4 0x141fde1a0
namespace ns_hkcdVertexGeometry_createFromPlanarGeometry_hkcdPlanarGeometry {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct TempBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkcdPlanarGeometry_getAllPolygons(void* self, TempBuffer* buffer);
void* hkcdVertexGeometry_createFromPlanarGeometry_hkcdVertexGeometry(void* self, TempBuffer* buffer);

void* hkcdVertexGeometry_createFromPlanarGeometry_hkcdPlanarGeometry(void* self)
{
    TempBuffer buffer;
    buffer.data = 0;
    buffer.unk08 = 0;
    buffer.count = static_cast<int32_t>(0x80000000u);

    hkcdPlanarGeometry_getAllPolygons(self, &buffer);
    void* result = hkcdVertexGeometry_createFromPlanarGeometry_hkcdVertexGeometry(self, &buffer);

    int32_t count = buffer.count;
    buffer.unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer.data, bytes);
    }
    return result;
}
}   // namespace ns_hkcdVertexGeometry_createFromPlanarGeometry_hkcdPlanarGeometry

// @f4 0x141fe1d80
namespace ns_hkcdVertexGeometry_remapLines {
// hkcdVertexGeometry::remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable)
// src: PC_PDB_2019 0x141fe1d80 (Havok/Geometry/Collide/DataStructures/Planar/Geometry/hkcdVertexGeometry.cpp)
// Each edge stores its line index in component 2; replace it with remapTable[lineIndex].

struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: Havok (SSE2 integer vector)
class hkIntVector
{
public:
    template <int I>
    int getComponent() const
    {
        return _mm_cvtsi128_si32(_mm_shuffle_epi32(m_quad, _MM_SHUFFLE(I, I, I, I)));
    }

    template <int I>
    void setComponent(int x)
    {
        m_quad = _mm_insert_epi16(m_quad, x, 2 * I);
        m_quad = _mm_insert_epi16(m_quad, x >> 16, 2 * I + 1);
    }

    __m128i m_quad;
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

// src: Havok (hkBaseObject / hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;      // 08
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

// src: Havok (hkcdPlanarEntity)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntityDebugger* m_debugger;   // 10
};

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Vertex;
    struct Line;

    // src: PC_PDB_2019 (hkcdVertexGeometry::Edge)
    struct Edge : public hkIntVector
    {
    };

    void remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable);

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;  // 18
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;   // 20
    hkArray<Line, hkContainerHeapAllocator> m_lines;        // 30
    hkArray<Edge, hkContainerHeapAllocator> m_edges;        // 40
};

void hkcdVertexGeometry::remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable)
{
    for (int i = m_edges.m_size - 1; i >= 0; i--)
    {
        Edge& edge = m_edges.m_data[i];
        edge.setComponent<2>(remapTable.m_data[edge.getComponent<2>()]);
    }
}
}   // namespace ns_hkcdVertexGeometry_remapLines

// @f4 0x141fe1f70
namespace ns_hkcdVertexGeometry_getAllPolygonIds {
// Havok: collects the ids of every polygon of a vertex geometry.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    // src: PC_PDB_2019 (hkArray<VPolygonId>::pushBack 0x141fe9010)
    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// A typed integer id.  src: PC_PDB_2019 (class name)
template <class T, T INVALID_VALUE, class Discriminant>
struct hkHandle {
    hkHandle() {}
    explicit hkHandle(T value) : m_value(value) {}

    bool isValid() const { return m_value != INVALID_VALUE; }
    T value() const { return m_value; }

    T m_value;
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

// src: RTTI
class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkcdPlanarEntityDebugger* m_debugger;  // src: reasoned name
};

// src: RTTI
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    // Polygon storage: blocks of 32-bit words, each either a free block or a polygon.  src: RTTI
    class VPolygonCollectionBase : public hkReferencedObject {
    public:
        // src: PC_PDB_2019 (struct name)
        struct VPolygonIdDiscriminant {};

        typedef hkHandle<uint32_t, 0, VPolygonIdDiscriminant> VPolygonId;

        // src: reasoned name
        enum {
            FLAG_FREE_BLOCK = 0x80000000,  // src: reasoned name
            FLAG_END = 0x40000000          // src: reasoned name
        };

        // src: reasoned name
        VPolygonId getNextPolygonId(VPolygonId polyId) const
        {
            int id = polyId.value();
            const int maxId = m_storage.getSize() - 4;
            do {
                const uint32_t* block = &m_storage[id];
                if (!(block[0] & FLAG_FREE_BLOCK)) {
                    while (!(m_storage[id++] & FLAG_END)) {
                    }
                } else {
                    id += block[2];
                }
            } while ((uint32_t)id < (uint32_t)maxId && (m_storage[id] & FLAG_FREE_BLOCK));
            return VPolygonId((uint32_t)id < (uint32_t)maxId ? id : 0);
        }

        // src: reasoned name
        VPolygonId getFirstPolygonId() const { return getNextPolygonId(VPolygonId(0)); }

        hkArray<uint32_t> m_storage;  // src: reasoned name
    };

    // src: RTTI
    class VPolygonCollection : public VPolygonCollectionBase {
    };

    typedef VPolygonCollectionBase::VPolygonId VPolygonId;

    // src: PC_PDB_2019 0x141fe1f70
    void getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut);

    hkcdPlanarGeometryPlanesCollection* m_planes;  // src: reasoned name
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    VPolygonCollection m_polys;  // src: reasoned name
};

// src: PC_PDB_2019 0x141fe1f70
void hkcdVertexGeometry::getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut)
{
    for (VPolygonId polyId = m_polys.getFirstPolygonId(); polyId.isValid(); polyId = m_polys.getNextPolygonId(polyId)) {
        polygonIdsOut.pushBack(polyId);
    }
}
}   // namespace ns_hkcdVertexGeometry_getAllPolygonIds

// @f4 0x141fe71c0
namespace ns_hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor {
// src: placeholder name hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor(hkDerivedStub *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor

// @f4 0x141fe7260
namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor {
// src: placeholder name hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkHeapStub { virtual void v0(); virtual void v1(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkHeapStub *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor(hkDerivedStub *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (static_cast<void *>(self)) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor

// @f4 0x141fe7300
namespace ns_hkcdVertexGeometry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdVertexGeometry_dtor(void* self);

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
    hkcdVertexGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xde0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdVertexGeometry_scalar_deleting_dtor

// @f4 0x141fe7360
namespace ns_hkArrayBase_clearAndDeallocate_hkcdVertexGeometry {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe7360)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkcdVertexGeometry

// @f4 0x141fe73c0
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe73c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_clearAndDeallocate

// @f4 0x141fe7420
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe7420)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_clearAndDeallocate

// @f4 0x141fe7480
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_clearAndDeallocate {
// src: PC_PDB_2019 0x141fe7480

// The planar vertex geometry array and the allocator interface it frees through are not part of
// the shared headers, so the shapes this function needs are declared here.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkcdVertexGeometry
{

// A vertex of the planar vertex geometry; this function only needs its size.
struct Vertex
{
    unsigned char m_data[32];
};

}  // namespace hkcdVertexGeometry

template <typename T>
class hkArrayBase
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkcdVertexGeometry::Vertex>;
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_clearAndDeallocate

// @f4 0x141fe74e0
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_clearAndDeallocate

// @f4 0x141fe7540
namespace ns_hkArrayBase_hkKeyPair_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkKeyPair_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkKeyPair_clearAndDeallocate

// @f4 0x141fe75a0
namespace ns_hkArrayBase_hkcdIntAabb_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe75a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkcdIntAabb_clearAndDeallocate

// @f4 0x141fe7600
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_expandBy {
// src: reasoned hkArrayBase<T>::_expandBy
struct hkResult { int res; hkResult() : res(0) {} hkResult(const hkResult& o) : res(o.res) {} };
class hkMemoryAllocator;
class hkArrayUtil { public: static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int elemSize); };
struct Elem { char b[16]; };
struct hkArr { Elem* m_data; int m_size; int m_capAndFlags; };
Elem* hkArrayBase_hkcdVertexGeometry_Edge_expandBy(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 16);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_expandBy

// @f4 0x141fe7670
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_expandBy {
// src: reasoned hkArrayBase<T>::_expandBy
struct hkResult { int res; hkResult() : res(0) {} hkResult(const hkResult& o) : res(o.res) {} };
class hkMemoryAllocator;
class hkArrayUtil { public: static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int elemSize); };
struct Elem { char b[16]; };
struct hkArr { Elem* m_data; int m_size; int m_capAndFlags; };
Elem* hkArrayBase_hkcdVertexGeometry_Line_expandBy(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 16);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_expandBy

// @f4 0x141fe76e0
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_expandBy {
// src: reasoned hkArrayBase<T>::_expandBy
struct hkResult { int res; hkResult() : res(0) {} hkResult(const hkResult& o) : res(o.res) {} };
class hkMemoryAllocator;
class hkArrayUtil { public: static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int elemSize); };
struct Elem { char b[32]; };
struct hkArr { Elem* m_data; int m_size; int m_capAndFlags; };
Elem* hkArrayBase_hkcdVertexGeometry_Vertex_expandBy(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 32);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_expandBy

// @f4 0x141fe7750
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_expandBy

// @f4 0x141fe77c0
namespace ns_hkArrayBase_pushBack_hkcdVertexGeometry {
// src: PC_PDB_2019 0x141fe77c0
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdVertexGeometry { public: class VPolygonCollectionBase { public: class VPolygonIdDiscriminant; }; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};


template<>
void hkArrayBase<hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator& allocator, const hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(allocator, this, sizeof(hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArrayBase_pushBack_hkcdVertexGeometry

// @f4 0x141fe7810
namespace ns_hkArrayBase_pushBack_hkcdVertexGeometry_2 {
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            p[i] = tcopy;
    }
};

namespace hkcdVertexGeometry
{
    struct EdgeIdDiscriminant;
}

template <typename T, T invalid, typename D>
struct hkHandle
{
    T m_value;
};

template <typename T>
class hkArrayBase
{
public:
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// src: PC_PDB_2019 0x141fe7810
template <>
void hkArrayBase<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant> >::_pushBack(
    hkMemoryAllocator& alloc, const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, this, sizeof(t));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, t);
    ++m_size;
}
}   // namespace ns_hkArrayBase_pushBack_hkcdVertexGeometry_2

// @f4 0x141fe7860
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::_pushBack(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::_pushBack(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_pushBack

// @f4 0x141fe78c0
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::_pushBack(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::_pushBack(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_pushBack

// @f4 0x141fe7920
namespace ns_hkArrayBase_hkcdIntAabb_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase {};
struct hkArrayUtil : hkArrayUtilBase {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hkcdIntAabb_pushBack(EntryArray* array, hkMemoryAllocator& allocator, const Entry* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkcdIntAabb_pushBack

// @f4 0x141fe7980
namespace ns_hkArrayBase_reserve_hkcdVertexGeometry {
struct HashSlot_141fe7980
{
    uint32_t value;
};

struct HashTable_141fe7980
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141fe7980* slot, void* key, HashTable_141fe7980* table, int capacity, int mode);

HashSlot_141fe7980* hkArrayBase_reserve_hkcdVertexGeometry(HashTable_141fe7980* table, HashSlot_141fe7980* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hkcdVertexGeometry

// @f4 0x141fe79d0
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe79d0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_reserve

// @f4 0x141fe7a20
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7a20
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_reserve

// @f4 0x141fe7a70
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_reserve {
struct HashSlot_141fe7980;
struct HashTable_141fe7980;

struct HashSlot_141fe7a70
{
    uint32_t value;
};

struct HashTable_141fe7a70
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141fe7980*,void*,HashTable_141fe7980*,int,int);

HashSlot_141fe7a70* hkArrayBase_hkcdVertexGeometry_Vertex_reserve(HashTable_141fe7a70* table, HashSlot_141fe7a70* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141fe7980*)slot, key, (HashTable_141fe7980*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_reserve

// @f4 0x141fe7ac0
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_reserve {
struct HashSlot_141fe7980;
struct HashTable_141fe7980;

struct HashSlot_141fe7ac0
{
    uint32_t value;
};

struct HashTable_141fe7ac0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141fe7980*,void*,HashTable_141fe7980*,int,int);

HashSlot_141fe7ac0* hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_reserve(HashTable_141fe7ac0* table, HashSlot_141fe7ac0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141fe7980*)slot, key, (HashTable_141fe7980*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_reserve

// @f4 0x141fe7b10
namespace ns_hkArrayBase_setSize_hkcdVertexGeometry {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7b10
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hkcdVertexGeometry

// @f4 0x141fe7b70
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7b70
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_setSize

// @f4 0x141fe7bd0
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_setSize {
class hkMemoryAllocator;

struct hkResult {
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

namespace hkcdVertexGeometry {
struct Line {
    uint64_t m_data[2];
};
} // namespace hkcdVertexGeometry

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7bd0
template <>
void hkArrayBase<hkcdVertexGeometry::Line>::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(hkcdVertexGeometry::Line)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_setSize

// @f4 0x141fe7c30
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7c30
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_setSize

// @f4 0x141fe7c90
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7c90
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_setSize

// @f4 0x141fe7e90
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7e90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry

// @f4 0x141fe7ef0
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7ef0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_2

// @f4 0x141fe7f50
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7f50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_3

// @f4 0x141fe7fb0
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_4 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7fb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_4

// @f4 0x141fe8010
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_5 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe8010)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_5

// @f4 0x141fe8070
namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe8070)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141fe80d0
namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe80d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141fe81b0
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometry {
struct Edge
{
    uint64_t unk00;
    uint64_t unk08;
};
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe81b0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometry::Edge* hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_expandBy

// @f4 0x141fe8220
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometry {
struct Line
{
    uint64_t unk00;
    uint64_t unk08;
};
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe8220
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometry::Line* hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_expandBy

// @f4 0x141fe8290
namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometry {
struct Vertex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe8290
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometry::Vertex* hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_expandBy

// @f4 0x141fe8300
namespace ns_hkArray_expandBy_hkcdVertexGeometry {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometryImpl {
struct VertexLinePair
{
    uint64_t unk00;
};
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe8300
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometryImpl::VertexLinePair* hkArray<hkcdVertexGeometryImpl::VertexLinePair, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_expandBy_hkcdVertexGeometry

// @f4 0x141fe8790
namespace ns_hkcdVertexGeometryImpl_VertexLinePair_less {
struct Entry { unsigned char unknown[4]; unsigned key; };

bool hkcdVertexGeometryImpl_VertexLinePair_less(const Entry* left, const Entry* right)
{
    return left->key < right->key;
}
}   // namespace ns_hkcdVertexGeometryImpl_VertexLinePair_less
