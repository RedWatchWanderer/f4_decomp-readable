// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkcdPlanarGeometryPolygonCollection.h"

// @f4 0x141f2a7e0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.cpp:16
extern uint8_t hkcdPlanarGeometryPolygonCollection_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_clear(void);

uint64_t * hkcdPlanarGeometryPolygonCollection_ctor(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *(uint32_t *)&((fields::hkcdPlanarGeometryPolygonCollection *)self)->m_storage_m_capacityAndFlags = 0x80000000;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *self = reinterpret_cast<uint64_t>(hkcdPlanarGeometryPolygonCollection_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_clear();
  return self;
}

// @f4 0x141f2a820  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.cpp:25
extern uint8_t hkcdPlanarGeometryPolygonCollection_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_copy(void);

uint64_t * hkcdPlanarGeometryPolygonCollection_ctor_2(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *(uint32_t *)&((fields::hkcdPlanarGeometryPolygonCollection *)self)->m_storage_m_capacityAndFlags = 0x80000000;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *self = reinterpret_cast<uint64_t>(hkcdPlanarGeometryPolygonCollection_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_copy();
  return self;
}

// @f4 0x141f2a860  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.cpp:32
namespace ns_hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag {
struct hkcdPlanarGeometryPolygonCollection;

struct hkcdPlanarGeometryPolygonCollection
{
    void* m0; // +0x0
};

extern unsigned char hkcdPlanarGeometryPolygonCollection_vftable[];

hkcdPlanarGeometryPolygonCollection* hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag(hkcdPlanarGeometryPolygonCollection* apArg1)
{
    apArg1->m0 = hkcdPlanarGeometryPolygonCollection_vftable;
    return apArg1;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f2acd0
namespace ns_hkcdPlanarGeometryPolygonCollection_dtor {
// addr: 0x141f2acd0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkcdPlanarGeometryPolygonCollection {
    const void* const* vtable;
    uint64_t unk08;
    void* m_storage_m_data;
    uint32_t m_storage_m_size;
    int32_t m_storage_m_capacityAndFlags;
};

void hkcdPlanarGeometryPolygonCollection_dtor(hkcdPlanarGeometryPolygonCollection* buffer)
{
    int32_t count = buffer->m_storage_m_capacityAndFlags;
    buffer->m_storage_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_storage_m_data, bytes);
    }
    buffer->m_storage_m_data = 0;
    buffer->m_storage_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_dtor

// @f4 0x141f2ad30  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarGeometryPolygonCollection_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141f2ad80
namespace ns_hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor {
// src: placeholder name hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkMemoryAllocator { virtual void v0(); virtual void blockAlloc(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkMemoryAllocator *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkcdPlanarGeometryPolygonCollection {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_storage_m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor(hkcdPlanarGeometryPolygonCollection *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_storage_m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (self) hkBaseObject();
    self->m_storage_m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor

// @f4 0x141f2ae20  Havok/common/base/container/array/hkarray.inl:351
template int* hkArrayBase<int>::_expandBy(hkMemoryAllocator&, int);

// @f4 0x141f2ae90  Havok/common/base/container/array/hkarray.inl:192
template void hkArrayBase<int>::_optimizeCapacity(hkMemoryAllocator&, int, unsigned int);

// @f4 0x141f2af00  Havok/common/base/container/array/hkarray.h:352
template int* hkArray<int, hkContainerHeapAllocator>::expandBy(int);

// @f4 0x141f2af90  Havok/common/base/container/array/hkarray.h:344
template void hkArray<int, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
