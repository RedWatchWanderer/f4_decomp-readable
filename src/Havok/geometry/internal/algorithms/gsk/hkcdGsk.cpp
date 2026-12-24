// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1415161a0
namespace ns_hkLocalArray_hkcdVertex_ctor {
// src: PC_PDB_2019 0x1415161a0
// hkLocalArray<hkcdVertex>::hkLocalArray(int)

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hkcdVertex
{
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkLifoAllocator
{
public:
    char m_pad0[0x10];
    int m_stackCapacity;       // +0x10
    char m_pad14[4];
    char* m_stackPointer;      // +0x18
    char* m_stackEnd;          // +0x20
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* self, int size);

template <class T>
class hkLocalArray
{
public:
    T* m_data;                  // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c
    T* m_localMemory;           // +0x10
    int m_initialCapacity;      // +0x18

    hkLocalArray(int capacity);
};

template <class T>
hkLocalArray<T>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;

    T* mem = 0;
    if (capacity)
    {
        hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = capacity * sizeof(T);
        int aligned = (bytes + 0x7f) & ~0x7f;
        char* top = alloc->m_stackPointer;
        char* newTop = top + aligned;
        if (aligned <= alloc->m_stackCapacity && newTop <= alloc->m_stackEnd)
        {
            alloc->m_stackPointer = newTop;
        }
        else
        {
            top = (char*)hkLifoAllocator_allocateFromNewSlab(alloc, aligned);
        }
        mem = (T*)top;
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | 0x80000000;
}

template hkLocalArray<hkcdVertex>::hkLocalArray(int);
}   // namespace ns_hkLocalArray_hkcdVertex_ctor

// @f4 0x141516280
namespace ns_hkArray_hkcdVertex_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class Object
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, int bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

// A 16-byte array element.
struct Element
{
    float components[4];
};

// A heap array: its block, the number of elements in use, and the capacity
// with the top bit set when the array does not own the block.
struct Object2
{
    Element* data;
    int size;
    int capacityAndFlags;
};

// Empties the array and returns its block to the heap when the array owns it.
void hkArray_hkcdVertex_hkContainerHeapAllocator_dtor(Object2* array)
{
    int capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        int bytes = (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element);
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkcdVertex_hkContainerHeapAllocator_dtor

// @f4 0x1415162f0
namespace ns_hkLocalArray_hkcdVertex_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_hkcdVertex_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkcdVertex_dtor

// @f4 0x1415163d0
namespace ns_hkcdGskBase_RayCastShapeInterface_hkcdGsk_Vector4Shape_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkcdGskBase_RayCastShapeInterface_hkcdGsk_Vector4Shape_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkcdGskBase_RayCastShapeInterface_hkcdGsk_Vector4Shape_operator_delete

// @f4 0x141516410
namespace ns_hkcdGskBase_ShapeInterface_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdGskBase_ShapeInterface_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkcdGskBase_ShapeInterface_operator_delete

// @f4 0x141516490
namespace ns_hkcdGskBase_RayCastShapeInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdGskBase_ShapeInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGskBase_RayCastShapeInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdGskBase_ShapeInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkcdGskBase_RayCastShapeInterface_scalar_deleting_dtor

// @f4 0x1415164d0
namespace ns_hkcdGskBase_ShapeInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdGskBase_ShapeInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGskBase_ShapeInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdGskBase_ShapeInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdGskBase_ShapeInterface_scalar_deleting_dtor

// @f4 0x141516510
namespace ns_hkcdGsk_Vector4ShapeInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdGskBase_ShapeInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGsk_Vector4ShapeInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdGskBase_ShapeInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdGsk_Vector4ShapeInterface_scalar_deleting_dtor

// @f4 0x141516550
namespace ns_hkArrayBase_hkcdVertex_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141516550)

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
}   // namespace ns_hkArrayBase_hkcdVertex_clearAndDeallocate
