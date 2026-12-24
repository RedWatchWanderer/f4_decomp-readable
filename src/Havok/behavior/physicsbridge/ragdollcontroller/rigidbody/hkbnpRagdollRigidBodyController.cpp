// Functions of Havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpRagdollRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x1419c1230
namespace ns_hkbnpRagdollRigidBodyController_ctor {
typedef uint64_t code_t(...);
typedef void * __restrict LPVOID;

extern int hkMemoryRouter_s_memoryRouter;
extern int64_t PTR_hkbnpRagdollRigidBodyController_vftable;
extern uint64_t PTR_RagdollKeyFrameHierarchyController_vftable;
extern uint64_t PTR_PTR;
extern "C" __declspec(dllimport) uint64_t TlsGetValue(...);
void hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, int, uint32_t) throw();
int64_t hkbnpRagdollInterface_getPhysicsInterface(int64_t a1);
void hknpRagdollKeyFrameHierarchyUtility_initialize(int64_t * __restrict a1, uint64_t) throw();
uint64_t *
hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdoll_hknpWorld_bool(uint64_t * __restrict a1,uint64_t a2,uint64_t a3,uint8_t a4);

uint64_t * hkbnpRagdollRigidBodyController_ctor(uint64_t *a1,int64_t a2)
{
  uint64_t l2;
  uint32_t i4;
  uint64_t u3;
  int i1;
  int i5;
  int64_t l7;
  uint64_t *pu9;
  uint32_t u6;
  LPVOID pv8;
  uint8_t h8 [8];

  *a1 = (uint64_t)(&PTR_hkbnpRagdollRigidBodyController_vftable);
  *(uint32_t *)(1 + a1) = 0xffff0001;
  l2 = *(int64_t *)(0x18 + a2);
  l7 = hkbnpRagdollInterface_getPhysicsInterface(a2);
  u3 = *(uint64_t *)(0x18 + l7);
  pv8 = (LPVOID)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
  pu9 = (uint64_t *) (**(code_t **)(**(int64_t **)(0x58 + (int64_t)pv8) + 8)) (*(uint64_t **)(0x58 + (int64_t)pv8),0xe0u);
  if (!((uint64_t *)0x0 == pu9)) {
    hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdoll_hknpWorld_bool(pu9,l2,u3,0);
    *pu9 = (uint64_t)(&PTR_RagdollKeyFrameHierarchyController_vftable);
  } else {
    pu9 = (uint64_t *)0x0;
  }
  a1[2] = (int64_t)(pu9);
  i1 = *(int *)(*(int64_t *)(l2 + 0x40) + 0x30);
  u6 = *(uint32_t *)(0xcc + (int64_t)pu9) & 0x3fffffff;
  if ((int)u6 < i1) {
    i5 = u6 * 2;
    i4 = i1;
    if (i1 < i5) {
      i4 = i5;
    }
    hkArrayUtil_reserve((uint64_t)(h8),(uint64_t)(&PTR_PTR),(int64_t)(0x18 + pu9),i4,0x40);
  }
  *(int32_t *)(pu9 + 25) = i1;
  auto t1 = *(2 + a1);
  *(uint64_t *)(0xb8 + (t1)) = *(pu9 + 0x18);
  hknpRagdollKeyFrameHierarchyUtility_initialize((int64_t *)(0x50 + a1[2]),pu9[0x18]);
  return a1;
}
}   // namespace ns_hkbnpRagdollRigidBodyController_ctor

// @f4 0x1419c1340
namespace ns_hkbnpRagdollRigidBodyController_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkbnpRagdollRigidBodyController_vftable[];

void* hkbnpRagdollRigidBodyController_dtor(Object* apArg1)
{
    apArg1->m0 = hkbnpRagdollRigidBodyController_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbnpRagdollRigidBodyController_dtor

// @f4 0x1419c17d0
namespace ns_RagdollKeyFrameHierarchyController_ctor {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* RagdollKeyFrameHierarchyController_vftable[];
void hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdoll_hknpWorld_bool(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* RagdollKeyFrameHierarchyController_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdoll_hknpWorld_bool(apThis, auiArg1, auiArg2, 0);
	apThis->pVtable = RagdollKeyFrameHierarchyController_vftable;
	return apThis;
}
}   // namespace ns_RagdollKeyFrameHierarchyController_ctor

// @f4 0x1419c1800
namespace ns_hkArray_dtor_hkbnpRagdollRigidBodyController {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hkbnpRagdollRigidBodyController(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkbnpRagdollRigidBodyController

// @f4 0x1419c1860
namespace ns_hkArray_dtor_hkbnpRagdollRigidBodyController_2 {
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
void hkArray_dtor_hkbnpRagdollRigidBodyController_2(ValueBuffer* buffer)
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
}   // namespace ns_hkArray_dtor_hkbnpRagdollRigidBodyController_2

// @f4 0x1419c18c0
namespace ns_hkArray_dtor_hkbnpRagdollRigidBodyController_3 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hkbnpRagdollRigidBodyController_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hkbnpRagdollRigidBodyController_3

// @f4 0x1419c1960
namespace ns_hknpRagdollKeyFrameHierarchyController_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct ArrayOwner{unsigned char base[0x40];ArrayStorage first;unsigned char middle[0x70];ArrayStorage second,third;void hknpRagdollController_dtor();void hknpRagdollKeyFrameHierarchyController_dtor();};
void ArrayOwner::hknpRagdollKeyFrameHierarchyController_dtor(){third.release(4);second.release(64);first.release(48);hknpRagdollController_dtor();}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_dtor

// @f4 0x1419c1a50
namespace ns_hknpRagdollKeyFrameHierarchyController_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Handler
{
    virtual void Unknown00();
    virtual void Handle(uint32_t value);   // 0x08
};

struct ThreadData
{
    char pad00[0x58];
    Handler* handler;   // 0x58
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Passes the value to the handler held in this thread's data slot.
void hknpRagdollKeyFrameHierarchyController_operator_new(uint64_t value)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->handler->Handle((uint32_t)value);
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_operator_new

// @f4 0x1419c1a80
namespace ns_hkbnpRagdollRigidBodyController_operator_delete {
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
void hkbnpRagdollRigidBodyController_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbnpRagdollRigidBodyController_operator_delete

// @f4 0x1419c1ad0
namespace ns_hknpRagdollKeyFrameHierarchyController_operator_delete {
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
void hknpRagdollKeyFrameHierarchyController_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_operator_delete

// @f4 0x1419c1b30
namespace ns_RagdollKeyFrameHierarchyController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void Free(void* memory, uint32_t size);
};

// Per-thread state; the allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* allocator;  // 0x58
};

// keyframe hierarchy controller whose allocation size is recorded at 0x0a (0xffff means the default 0xe0 bytes).
struct KeyFrameController
{
    void* vtable;
    uint16_t unknown08;
    uint16_t allocSize;  // 0x0a

    KeyFrameController* RagdollKeyFrameHierarchyController_scalar_deleting_dtor(uint32_t flags);
};

void hknpRagdollKeyFrameHierarchyController_dtor(KeyFrameController* controller);

// Deleting destructor: destroys the controller and returns it to the thread's allocator.
KeyFrameController* KeyFrameController::RagdollKeyFrameHierarchyController_scalar_deleting_dtor(uint32_t flags)
{
    hknpRagdollKeyFrameHierarchyController_dtor(this);
    if (flags & 1)
    {
        uint32_t size = allocSize == 0xFFFF ? 0xe0 : allocSize;
        ThreadState* state = static_cast<ThreadState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        state->allocator->Free(this, size);
    }
    return this;
}
}   // namespace ns_RagdollKeyFrameHierarchyController_scalar_deleting_dtor

// @f4 0x1419c1b90
namespace ns_hkbnpRagdollRigidBodyController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpRagdollRigidBodyController_dtor(void* self);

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
    hkbnpRagdollRigidBodyController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollRigidBodyController_scalar_deleting_dtor

// @f4 0x1419c1bf0
namespace ns_hkArrayBase_clearAndDeallocate_hkbnpRagdollRigidBodyController {
// src: PC_PDB_2019 0x1419c1bf0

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkbnpRagdollRigidBodyController

// @f4 0x1419c1c40
namespace ns_hkArrayBase_clearAndDeallocate_hkbnpRagdollRigidBodyController_2 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419c1c40)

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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkbnpRagdollRigidBodyController_2

// @f4 0x1419c1ca0
namespace ns_hkArrayBase_clearAndDeallocate_hkbnpRagdollRigidBodyController_3 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419c1ca0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkbnpRagdollRigidBodyController_3

// @f4 0x1419c1d00
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_expandBy {
class hkMemoryAllocator;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArrayBase
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: reasoned name
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

class hknpRagdollKeyFrameHierarchyUtility
{
public:
    // src: reasoned name
    struct ControlData
    {
        ControlData()
            : m_hierarchyGain(0.17f),
              m_velocityDamping(0.0f),
              m_accelerationGain(1.0f),
              m_velocityGain(0.6f),
              m_positionGain(0.05f),
              m_positionMaxLinearVelocity(1.4f),
              m_positionMaxAngularVelocity(1.8f),
              m_snapGain(0.1f),
              m_snapMaxLinearVelocity(0.3f),
              m_snapMaxAngularVelocity(0.3f),
              m_snapMaxLinearDistance(0.03f),
              m_snapMaxAngularDistance(0.1f)
        {
        }

        float m_hierarchyGain;              // src: reasoned name
        float m_velocityDamping;            // src: reasoned name
        float m_accelerationGain;           // src: reasoned name
        float m_velocityGain;               // src: reasoned name
        float m_positionGain;               // src: reasoned name
        float m_positionMaxLinearVelocity;  // src: reasoned name
        float m_positionMaxAngularVelocity; // src: reasoned name
        float m_snapGain;                   // src: reasoned name
        float m_snapMaxLinearVelocity;      // src: reasoned name
        float m_snapMaxAngularVelocity;     // src: reasoned name
        float m_snapMaxLinearDistance;      // src: reasoned name
        float m_snapMaxAngularDistance;     // src: reasoned name
    };
};
// src: PC_PDB_2019 0x1419c1d00
template <class T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    T* p = m_data + m_size;
    for (int i = 0; i < n; i++)
    {
        new (p + i) T;
    }
    m_size += n;
    return m_data + oldSize;
}
template hknpRagdollKeyFrameHierarchyUtility::ControlData* hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_expandBy

// @f4 0x1419c1df0
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1df0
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
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_reserve

// @f4 0x1419c1e40
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_WorkElem_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1e40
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
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_WorkElem_reserve

// @f4 0x1419c1e90
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_WorkElem_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419c1e90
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
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_WorkElem_setSize

// @f4 0x1419c1f30
namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollRigidBodyController {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419c1f30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollRigidBodyController

// @f4 0x1419c1f90
namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollRigidBodyController_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419c1f90)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollRigidBodyController_2

// @f4 0x1419c1ff0
namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollRigidBodyController_3 {
class hknpRagdollKeyFrameHierarchyUtility
{
public:
	struct WorkElem
	{
		uint8_t raw[0x40];
	};
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	void clearAndDeallocate();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419c1ff0
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator>::clearAndDeallocate()
{
	clear();
	releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollRigidBodyController_3

// @f4 0x1419c2170
namespace ns_hkArray_setSize_hkbnpRagdollRigidBodyController {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1419c2170 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419c2170
template <>
void hkArray<Elem, Alloc_1419c2170>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1419c2170::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkbnpRagdollRigidBodyController
