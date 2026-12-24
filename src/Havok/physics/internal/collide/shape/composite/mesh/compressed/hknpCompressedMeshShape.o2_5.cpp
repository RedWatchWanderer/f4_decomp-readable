// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1415d93a0
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_scalar_deleting_dtor_hknpCompressedMeshShape {
extern uint8_t hkcdSimdTree_LeafCollector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct TlsContext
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
    Object* allocator;
};

struct LeafCollector
{
    void* vtable;
};

LeafCollector* hknpCompressedMeshShapeInternals_AabbOverlaps_scalar_deleting_dtor_hknpCompressedMeshShape(LeafCollector* self, uint8_t flag)
{
    self->vtable = hkcdSimdTree_LeafCollector_vftable;
    if (flag & 1)
    {
        TlsContext* tls = (TlsContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object* allocator = tls->allocator;
        allocator->unk10(self, 0xf0);
    }
    return self;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_scalar_deleting_dtor_hknpCompressedMeshShape

// @f4 0x1415d93e0
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_scalar_deleting_dtor_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x1415d93e0

extern "C" void* const hkcdSimdTree_LeafCollector_vftable[];
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char pad[0x58];
    hkMemoryAllocator* m_heap;
};

struct LeafCollectorObj {
    const void* vftable;
};

void* hknpCompressedMeshShapeInternals_AabbOverlaps_scalar_deleting_dtor_hknpCompressedMeshShape_2(LeafCollectorObj* self, unsigned int flags) {
    self->vftable = hkcdSimdTree_LeafCollector_vftable;
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, 0xF0);
    }
    return self;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_scalar_deleting_dtor_hknpCompressedMeshShape_2

// @f4 0x1415d9420
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkcdStaticMeshTree_BuildGeometryProvider_dtor();

struct Reporter {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Reporter* reporter;
};

void* hkcdStaticMeshTree_BuildGeometryProvider_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkcdStaticMeshTree_BuildGeometryProvider_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_scalar_deleting_dtor

// @f4 0x1415d9470
namespace ns_hkArray_scalar_deleting_dtor_hknpCompressedMeshShape {
extern "C" void* imp_TlsGetValue;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls* hkArray_scalar_deleting_dtor_hknpCompressedMeshShape(Cls* self, uint32_t flags)
{
    uint32_t eax = self->unk0c;
    self->unk08 = 0;
    if (static_cast<int32_t>(eax) >= 0) {
        void* rdx = self->unk00;
        uint32_t idx = eax & 0x3fffffffU;
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        uint32_t r8d = (idx + idx * 2) << 2;
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(vtbl[4])(&hkContainerHeapAllocator_s_alloc, rdx, r8d);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
    if (flags & 1) {
        void* tls = reinterpret_cast<void*(*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, Cls*, uint32_t)>(vtbl[2])(rcx, self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hknpCompressedMeshShape

// @f4 0x1415d94f0
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)
extern char hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

void hkMapBase_clearAndDeallocate_hkMap(void* self, void* allocator) throw();

class Base_hkMapBase_dtor_hkMap
{
public:
    ~Base_hkMapBase_dtor_hkMap() throw();
    char data[0x10];
};

class Object : public Base_hkMapBase_dtor_hkMap
{
public:
    ~Object() throw() { hkMapBase_clearAndDeallocate_hkMap(this, &hkContainerHeapAllocator_s_alloc); }

    void operator delete(void* p, size_t nbytes)
    {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }

    void* hkPointerMap_int_int_hkContainerHeapAllocator_scalar_deleting_dtor(uint32_t flags);
};

void* Object::hkPointerMap_int_int_hkContainerHeapAllocator_scalar_deleting_dtor(uint32_t flags)
{
    this->Object::~Object();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x1415d9550
namespace ns_hkcdStaticMeshTree_CustomGeometryConverter_scalar_deleting_dtor {
extern const void* const hkcdStaticMeshTree_CustomGeometryConverter_vftable[];
void operator_delete_void(void* storage);

// src: RTTI HkcdStaticMeshTreeHkcdStaticMeshTreeCommonConfigUnsignedIntUnsignedInt641121HknpCompressedMeshShapeTreeDataRunCustomGeometryConverter; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkcdStaticMeshTreeHkcdStaticMeshTreeCommonConfigUnsignedIntUnsignedInt641121HknpCompressedMeshShapeTreeDataRunCustomGeometryConverter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkcdStaticMeshTree_CustomGeometryConverter_vftable;
    if (flags & 1) {
        operator_delete_void(object);
    }
    return object;
}
}   // namespace ns_hkcdStaticMeshTree_CustomGeometryConverter_scalar_deleting_dtor

// @f4 0x1415d9580
namespace ns_CustomGeometryConverter_scalar_deleting_dtor {
extern const void* const hkcdStaticMeshTree_CustomGeometryConverter_vftable[];
void operator_delete_void(void* storage);

// src: RTTI CustomGeometryConverter; REASONED destroys the object and conditionally releases its storage.
void* DeleteCustomGeometryConverter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkcdStaticMeshTree_CustomGeometryConverter_vftable;
    if (flags & 1) {
        operator_delete_void(object);
    }
    return object;
}
}   // namespace ns_CustomGeometryConverter_scalar_deleting_dtor

// @f4 0x1415d95b0
namespace ns_hkcdStaticMeshTree_DynamicTree_scalar_deleting_dtor {
// A Havok memory allocator.  src: modding community (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* p, int32_t numBytes);
    virtual void* bufAlloc(int32_t& reqNumBytes);
    virtual void bufFree(void* p, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

// The per-thread memory router.  src: modding community (hkMemoryRouter)
struct hkMemoryRouter {
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

extern DWORD hkMemoryRouter_s_memoryRouter;

struct Element64 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// A Havok array of 64-byte elements.  src: modding community (hkArray)
struct Element64Array {
    void clearAndDeallocate() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            ContainerAllocator().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Element64));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    Element64* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ArrayHolder {
    ArrayHolder* hkcdStaticMeshTree_DynamicTree_scalar_deleting_dtor(uint32_t flags);

    Element64Array elements;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// Frees the array and, with flag 1, the holder itself (0x28 bytes on the thread heap).
ArrayHolder* ArrayHolder::hkcdStaticMeshTree_DynamicTree_scalar_deleting_dtor(uint32_t flags) {
    elements.clearAndDeallocate();
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->blockFree(this, sizeof(ArrayHolder));
    }
    return this;
}
}   // namespace ns_hkcdStaticMeshTree_DynamicTree_scalar_deleting_dtor

// @f4 0x1415d9630
namespace ns_hkGeometryUtils_IVertices_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkGeometryUtils_IVertices_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkGeometryUtils_IVertices_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkGeometryUtils_IVertices_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkGeometryUtils_IVertices_scalar_deleting_dtor

// @f4 0x1415d9670
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct KeyMask;
struct Object2;
struct Object3;
struct Object4;

struct KeyMask
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(KeyMask*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x1415d9670 (hknpCompressedMeshShapeInternals::KeyMask scalar deleting destructor)
KeyMask* KeyMask_ScalarDeletingDestructor(KeyMask* self, int flags)
{
    int value = self->m1c;
    self->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(self->m10, (value & 0x3fffffff) * 4);
    }
    self->m10 = 0;
    self->m1c = 0x80000000;
    self->m0 = hkBaseObject_vftable;
    if ((flags & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(self, 0x20);
    }
    return self;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_scalar_deleting_dtor

// @f4 0x1415d9700
namespace ns_hkcdSimdTree_LeafCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdSimdTree_LeafCollector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdSimdTree_LeafCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdSimdTree_LeafCollector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdSimdTree_LeafCollector_scalar_deleting_dtor

// @f4 0x1415d9740
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_PrimitiveCache_scalar_deleting_dtor {
class Object;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ValueBufferOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

struct ThreadContext {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

struct TaskInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(ValueBufferOwner* buffer, uint32_t size);
};

ValueBufferOwner* hknpCompressedMeshShapeInternals_GeometryProvider_PrimitiveCache_scalar_deleting_dtor(ValueBufferOwner* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        TaskInterface* task = static_cast<TaskInterface*>(context->unk58);
        task->unk10(buffer, 0x30);
    }
    return buffer;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_PrimitiveCache_scalar_deleting_dtor

// @f4 0x1415d97d0
namespace ns_hkcdStaticMeshTreeBase_Section_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x60);
    }
    return self;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Section_scalar_deleting_dtor

// @f4 0x1415d9850
namespace ns_hkcdSimdTree_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdSimdTree_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkcdSimdTree_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkcdSimdTree_vftable;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) * 0x70);
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTree_scalar_deleting_dtor

// @f4 0x1415d98f0
namespace ns_hknpCompressedMeshShapeData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompressedMeshShapeData_dtor(void* self);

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
    hknpCompressedMeshShapeData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCompressedMeshShapeData_scalar_deleting_dtor

// @f4 0x1415d9a40
namespace ns_hkArrayBase_short_clearAndDeallocate {
// src: PC_PDB_2019 0x1415d9a40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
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

// src: PC_PDB_2019 0x1415d9a40
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<short>;
}   // namespace ns_hkArrayBase_short_clearAndDeallocate

// @f4 0x1415d9aa0
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape {
// addr: 0x1415d9aa0
// src: reasoned (array buffer release through an allocator)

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

void hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape

// @f4 0x1415d9b00
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_2 {
// addr: 0x1415d9b00
// src: reasoned - array buffer release through allocator virtual (slot 4), capacity high bit marks unowned storage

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

void hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_2(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_2

// @f4 0x1415d9b60
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_3 {
// src: PC_PDB_2019 0x1415d9b60

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 96u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_3

// @f4 0x1415d9bb0
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_4 {
// src: PC_PDB_2019 0x1415d9bb0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_4

// @f4 0x1415d9c00
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1415d9c00)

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
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_clearAndDeallocate

// @f4 0x1415d9c60
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_clearAndDeallocate {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hkcdStaticTree_Codec3Axis5_clearAndDeallocate(Object2* buffer, Object* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    *countSlot = static_cast<int32_t>(0x80000000u);
    buffer->data = 0;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_clearAndDeallocate

// @f4 0x1415d9cb0
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_5 {
// src: PC_PDB_2019 0x1415d9cb0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_5

// @f4 0x1415d9d00
namespace ns_hkArrayBase_InternalEdgeSortingStruct_clearAndDeallocate {
// addr: 0x1415d9d00
// src: reasoned buffer release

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

void hkArrayBase_InternalEdgeSortingStruct_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_InternalEdgeSortingStruct_clearAndDeallocate

// @f4 0x1415d9d60
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Links_clearAndDeallocate {
// src: PC_PDB_2019 0x1415d9d60

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Links_clearAndDeallocate

// @f4 0x1415d9db0
namespace ns_hkArrayBase_hkcdSimdTree_Node_clearAndDeallocate {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkcdSimdTree_Node_clearAndDeallocate(Object2* buffer, Object* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_clearAndDeallocate

// @f4 0x1415d9e10
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_6 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdDynamicTree { struct DynamicStoragePtr {}; template <class S> struct Tree { struct NodeContext { uint64_t a, b, c, d, e, f; }; }; }
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext DynNodeCtx;

// src: PC_PDB_2019 0x1415d9e10
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_6

// @f4 0x1415d9e60
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1415d9e60)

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
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_clearAndDeallocate

// @f4 0x1415d9ec0
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_7 {
// src: PC_PDB_2019 0x1415d9ec0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_7

// @f4 0x1415d9f10
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_8 {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_3(Object2* buffer, Object* allocator)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x830;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_8

// @f4 0x1415d9f70
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1415d9f70
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // A 4-byte compressed tree node.
    struct Codec3Axis4
    {
        unsigned char m_xyz[3];
        unsigned char m_data;
    };
}

class hkcdStaticMeshTreeBase
{
public:
    struct Section
    {
        hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator> m_nodes;
        hkAabb                                                         m_domain;
        uint64_t                                                       unk30;
        uint64_t                                                       unk38;
        uint64_t                                                       unk40;
        uint64_t                                                       unk48;
        uint64_t                                                       unk50;
        uint64_t                                                       unk58;
    };
};

template void hkArrayBase<hkcdStaticMeshTreeBase::Section>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_clearAndDeallocate
