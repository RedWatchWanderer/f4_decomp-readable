// Functions of Havok/common/visualize/serialize/hkDisplaySerializeIStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x141a94e40
namespace ns_hkDisplaySerializeIStream_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkDisplaySerializeIStream_vftable[];
void hkIArchive_ctor_hkStreamReader(void*, void*, int);

void* hkDisplaySerializeIStream_ctor(Object* apArg1, void* apArg2)
{
    hkIArchive_ctor_hkStreamReader(apArg1, apArg2, 0);
    apArg1->m0 = hkDisplaySerializeIStream_vftable;
    return apArg1;
}
}   // namespace ns_hkDisplaySerializeIStream_ctor

// @f4 0x141a94e70
namespace ns_hkDisplaySerializeIStream_readQuadVector4 {
// hkDisplaySerializeIStream::readQuadVector4: reads x, y, z of a vector and clears w.
// src: symbol map (?readQuadVector4@hkDisplaySerializeIStream@@QEAAXAEAVhkVector4f@@@Z)

class hkVector4f
{
public:
    float m_quad[4];
};

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
};

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4f& v);
};

void hkDisplaySerializeIStream::readQuadVector4(hkVector4f& v)
{
    readArrayGeneric(&v, 4, 3);
    v.m_quad[3] = 0.0f;
}
}   // namespace ns_hkDisplaySerializeIStream_readQuadVector4

// @f4 0x141a94ea0
namespace ns_hkDisplaySerializeIStream_readTransform {
// src: PC_PDB_2019 0x141a94ea0
extern const float real_3f800000;
class hkVector4f { public: __m128 q; };
class hkQuaternionf { public: __declspec(align(16)) float v[4]; };
class hkRotationf {
public:
  __declspec(align(16)) float m[12];
  void set(const hkQuaternionf& q);
};
class hkTransformf {
public:
  hkRotationf m_rotation;
  hkVector4f m_translation;
};
class hkIArchive {
public:
  void readArrayGeneric(void* p, int size, int count);
};
class hkDisplaySerializeIStream : public hkIArchive {
public:
  void readTransform(hkTransformf& t);
};
void hkDisplaySerializeIStream::readTransform(hkTransformf& t)
{
  hkVector4f trans;
  readArrayGeneric(&trans, 4, 3);
  ((float*)&trans)[3] = real_3f800000;
  hkQuaternionf q;
  readArrayGeneric(&q, 4, 4);
  _mm_store_ps((float*)&t.m_translation, _mm_load_ps((float*)&trans));
  t.m_rotation.set(q);
}
}   // namespace ns_hkDisplaySerializeIStream_readTransform

// @f4 0x141a94f10
namespace ns_hkDisplaySerializeIStream_readTriangle {
struct IntTriple
{
    int x;
    int y;
    int z;
};
void hkIArchive_readArrayGeneric(void*,void**,int,int);

void hkDisplaySerializeIStream_readTriangle(void* stream, IntTriple* out)
{
    int value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->x = value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->y = value;

    hkIArchive_readArrayGeneric(stream, (void**)&value, 4, 1);
    out->z = value;
}
}   // namespace ns_hkDisplaySerializeIStream_readTriangle

// @f4 0x141a94f90
namespace ns_hkDisplaySerializeIStream_readGeometry {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;  // 10
    hkArray<Triangle> m_triangles;   // 20
};

class hkIArchive {
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);

    hkInt32 read32()
    {
        hkInt32 i;
        readArrayGeneric(&i, 4, 1);
        return i;
    }

    char pad00[0x20];
};

class hkDisplaySerializeIStream : public hkIArchive {
public:
    void readGeometry(hkGeometry& g);
    void readTriangle(hkGeometry::Triangle& t);
    void readVectorArray(hkArray<hkVector4f>& v);
};

// src: PC_PDB_2019 0x141a94f90
void hkDisplaySerializeIStream::readGeometry(hkGeometry& g)
{
    readVectorArray(g.m_vertices);
    int numTriangles = read32();
    for (int i = 0; i < numTriangles; i++) {
        readTriangle(*g.m_triangles.expandBy(1));
    }
}
}   // namespace ns_hkDisplaySerializeIStream_readGeometry

// @f4 0x141a95060
namespace ns_hkDisplaySerializeIStream_readVectorArray {
// src: PC_PDB_2019 0x141a95060 (Havok/Common/Visualize/Serialize/hkDisplaySerializeIStream.cpp)
// hkDisplaySerializeIStream::readVectorArray: reads an element count, then appends that many vectors read with
// readQuadVector4.

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
struct hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    struct Allocator
    {
        hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
    };
};

// src: Havok (hkArrayBase<T>, the parts used here)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return 0;
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        const int oldSize = m_size;
        _reserve(alloc, oldSize + n);
        m_size += n;
        return m_data + oldSize;
    }

    T* m_data;                // 00
    int m_size;               // 08
    int m_capacityAndFlags;   // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(typename Allocator::Allocator().get(this), n); }
};

// src: PC_PDB_2019 (hkIArchive)
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);

    int read32()
    {
        int i;
        readArrayGeneric(&i, 4, 1);
        return i;
    }
};

// src: PC_PDB_2019 (hkDisplaySerializeIStream)
class hkDisplaySerializeIStream : public hkIArchive
{
public:
    void readQuadVector4(hkVector4f& v);
    void readVectorArray(hkArray<hkVector4f, hkContainerHeapAllocator>& v);
};

// src: PC_PDB_2019 0x141a95060
void hkDisplaySerializeIStream::readVectorArray(hkArray<hkVector4f, hkContainerHeapAllocator>& v)
{
    int numElems = read32();
    for (int i = 0; i < numElems; ++i)
    {
        readQuadVector4(*v.expandBy(1));
    }
}
}   // namespace ns_hkDisplaySerializeIStream_readVectorArray

// @f4 0x141a959f0
namespace ns_hkDisplaySerializeIStream_readHash {
void hkIArchive_readArrayGeneric(void* self, void** out, int count, int flags);

void hkDisplaySerializeIStream_readHash(void* self, void* dest)
{
    void* result;
    hkIArchive_readArrayGeneric(self, &result, 8, 1);
    *(void**)dest = result;
}
}   // namespace ns_hkDisplaySerializeIStream_readHash

// @f4 0x141a95a30
namespace ns_hkDisplaySerializeIStream_readAabb {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkDisplaySerializeIStream_readQuadVector4(void*, void*);

void hkDisplaySerializeIStream_readAabb(void* apArg1, Object* apArg2)
{
    hkDisplaySerializeIStream_readQuadVector4(apArg1, apArg2);
    hkDisplaySerializeIStream_readQuadVector4(apArg1, &apArg2->m10);
}
}   // namespace ns_hkDisplaySerializeIStream_readAabb

// @f4 0x141a95a60
namespace ns_hkResource_getContents_hkMemoryMeshBody {
struct GlobalVtbl
{
    uint8_t unk00[0x20];
    void* (*get)(void* self);
};

struct Global
{
    GlobalVtbl* vtbl;
};

struct TargetVtbl
{
    uint8_t unk00[0x38];
    void* (*invoke)(void* self, void* a, void* b);
};

struct Target
{
    TargetVtbl* vtbl;
};

extern Global* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void* hkMemoryMeshBody_staticClass();
void* hkClass_getName(void* arg);

void* hkResource_getContents_hkMemoryMeshBody(Target* self)
{
    void* global = hkSingleton_hkBuiltinTypeRegistry_s_instance->vtbl->get(hkSingleton_hkBuiltinTypeRegistry_s_instance);
    TargetVtbl* vtbl = self->vtbl;
    void* a = hkClass_getName(hkMemoryMeshBody_staticClass());
    return vtbl->invoke(self, a, global);
}
}   // namespace ns_hkResource_getContents_hkMemoryMeshBody

// @f4 0x141a95ac0
namespace ns_hkDisplayAABB_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayAABB_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplayAABB_operator_new

// @f4 0x141a95af0
namespace ns_hkDisplayBox_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayBox_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplayBox_operator_new

// @f4 0x141a95b20
namespace ns_hkDisplayCone_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayCone_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplayCone_operator_new

// @f4 0x141a95b50
namespace ns_hkDisplayCylinder_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayCylinder_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplayCylinder_operator_new

// @f4 0x141a95b80
namespace ns_hkDisplayMesh_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayMesh_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplayMesh_operator_new

// @f4 0x141a95bb0
namespace ns_hkDisplayPlane_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayPlane_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplayPlane_operator_new

// @f4 0x141a95be0
namespace ns_hkDisplaySemiCircle_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplaySemiCircle_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplaySemiCircle_operator_new

// @f4 0x141a95c10
namespace ns_hkDisplayTaperedCapsule_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayTaperedCapsule_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkDisplayTaperedCapsule_operator_new

// @f4 0x141a95c40
namespace ns_hkDisplaySerializeIStream_operator_delete {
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

void hkDisplaySerializeIStream_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDisplaySerializeIStream_operator_delete

// @f4 0x141a95c90
namespace ns_hkDisplaySerializeIStream_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a95c90
// hkDisplaySerializeIStream::`scalar deleting destructor' (slot 0 of the
// class's vtable): destroy the archive, then release it back to the thread
// heap when the delete flag is set.

extern unsigned long hkMemoryRouter_s_memoryRouter;   // thread-local memory manager index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The heap an archive block is released back to.
class hkMemoryHeap
{
public:
    virtual void* Allocate(unsigned int size);              // 0x00
    virtual void* Reallocate(void* p, unsigned int size);   // 0x08
    virtual void  Free(void* p, unsigned int size);         // 0x10
};

class hkThreadMemory
{
public:
    uint8_t      Reserved[0x58];    // 0x00
    hkMemoryHeap* pThreadHeap;      // 0x58

    static hkMemoryHeap* GetThreadHeap()
    {
        hkThreadMemory* pThread =
            (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        return pThread->pThreadHeap;
    }
};

class hkIArchive
{
public:
    virtual ~hkIArchive();          // 0x00

    uint16_t f08;                   // 0x08
    uint16_t m_sizeHint;            // 0x0a allocation size kept by the owner
    uint32_t f0c;                   // 0x0c
    uint64_t f10;                   // 0x10
    uint64_t f18;                   // 0x18
};

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    virtual ~hkDisplaySerializeIStream();
};

void* hkDisplaySerializeIStream_scalar_deleting_dtor(hkDisplaySerializeIStream* self, unsigned int flags)
{
    self->hkIArchive::~hkIArchive();
    if (flags & 1)
    {
        unsigned int size = (self->m_sizeHint == 0xffff)
            ? (unsigned int)sizeof(hkDisplaySerializeIStream)
            : (unsigned int)self->m_sizeHint;
        hkThreadMemory::GetThreadHeap()->Free(self, size);
    }
    return self;
}
}   // namespace ns_hkDisplaySerializeIStream_scalar_deleting_dtor

// @f4 0x141a95cf0
namespace ns_hkIArchive_read8 {
void hkIArchive_readArrayGeneric(void*, void*, int, int);

int hkIArchive_read8(void* apArg1)
{
    unsigned char tmp;
    hkIArchive_readArrayGeneric(apArg1, &tmp, 1, 1);
    return tmp;
}
}   // namespace ns_hkIArchive_read8
